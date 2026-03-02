// @(h) BmpDraw.cpp

// @(s) 
//		ビットマップ表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットマップ表示部品に関する描画関数群を集めたものである。
//

// 作成     1999.02.11 (清水剛)

/*KIMURA 2000/10/16 他の部品の上に描画してしまう*/

#include "partscommoninclude.h"
#include "StructBmp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// 関数型宣言
#if PANEL_VER3
void GenifaDrawBmp( LPVOID pHandle,LPVOID pGenifa, _rect *pRect, LPTSTR pBmpFile );
#else
void GenifaDrawBmp( LPVOID pGenifa, _rect *pRect, LPTSTR pBmpFile );
#endif

#ifdef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* BMP_IPPIOnRefreshの説明\n
*   ビットマップ部品の描画処理\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
* @todo 1. [NSV820x] 2009/05/21 フリッカ間接指定＆先描き描画時、BMP描画がされないままフリッカする件修正。
*/
#ifdef _LINUX
BOOL BMP_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int   wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;
	RECT rInside;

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
				AGSWINDOW_SYS		*agsGS;
				PPANEL_BMP_RUN		pData;
				short				nBlink=0;
				RECT				rBounds, rFrame;

				pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

				//  NSV5:制御フラグＢ接対応
				if ( IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
					break;
				}

				/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
				if( IPSSGetFlickerType( pHandle, pData->nBlink ) != FLICKER_REVERSECOLOR ){
					return TRUE;
				}
				// フリッカータイミング指定の場合のチェック
				IPSSIsNumrData( &pData->numrBlink, (LPVOID)&nBlink );
				if ( nBlink == 0 ) break;

				/// todo 1. まだ描画していない状態でフリッカ開始された場合、いったん描画させる
				if( pData->bDisp == FALSE ) {
					pData->bReDraw=1;
					if ( wParam == IPPI_REFRESH_FLICKER_ON )	pData->bBlinkOn = TRUE;
					else										pData->bBlinkOn = FALSE;
					bFlag = DrawChange( pHandle, wParam, lParam, pResult );
					// フリッカON/OFF中フラグ設定
					break;
				}
				
				int iRet = 1;
				if(pData->szLibName[0]){
					IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
					iRet = IPSSCallUserDllFunc(pHandle,
						(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
						(TCHAR *)pData->szLibName,0);
				}
				if( iRet != 1 ) break; 

				// フリッカ処理
				IPSSGenifaGetAgs( pHandle, &agsGS );
				IPSSGetMyFrame( pHandle, &rFrame );
				IPSSGetMyRect ( pHandle, &rBounds );
				IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, &rBounds, &rInside, IPSS_RECT1,
							 -1, -1, pData->nLineSize, -1, -1, pData->bLineOut-1 );
				IPSSDispFlicker( pHandle, agsGS, &rBounds, &rInside, &rFrame, 0, pData->nBlink );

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
// 分類		:	ラン（ビットマップ表示：描画）
//
// 機能		:	描画データチェック
//
// 返り値	:	表示   : FALSE
//				非表示 : TRUE
//
// 機能説明	:	描画用アドレスの有効／無効をチェックする
//
static BOOL DrawCheck(
	PPANEL_BMP_RUN	pData )		//(i)部品情報
{
	// IPSSIsNumrValid･･･戻り値０ならデータ値無効で非表示

/*KIMURA 2000/10/23 表示できない start*/
/* フリッカ設定無しならチェックしない */
	if(pData->nBlink > 0){		
		if ( IPSSIsNumrValid(&pData->numrBlink) == 0 )	return TRUE;
	}
/*KIMURA 2000/10/23 表示できない end*/
	if ( IPSSIsNumrValid(&pData->numrLine) == 0 )	return TRUE;

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   ビットマップ部品の描画処理\n
*   NSV6:表示更新時のちらつきを改善するためOFFｽｸﾘｰﾝ処理を行うように変更\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_BMP_RUN	pData		I:ビットマップ部品情報
*
* @return	BOOL	TRUE :OFFｽｸﾘｰﾝ中
*					FALSE:OFFｽｸﾘｰﾝ未使用
*
* @see 		DrawNomal(),	DrawChange(), DrawOverlap() 
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
static BOOL DrawParts(
	void*			pHandle,	//(i)部品ハンドル
	int				wParam,
	void*			lParam,	//(i)メッセージのパラメータ格納エリア
	PPANEL_BMP_RUN pData)	//(o)結果格納エリア
{
	AGSWINDOW_SYS		*agsGS;
	PIPPI_DRAW_PARTS	pIppDraw; 
	HWND				hWnd;
	RECT				r;
	_rect				gr;
	short				nOnOff;

	// IPSS関数用
	RECT	ri;
	short	nLT,nRB,nLine;
	short	nClip=0;
	rect	rClip;
	BOOL	bLocked = FALSE;	// NSV6:OFFｽｸﾘｰﾝﾌﾗｸﾞ

	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );

	int iRet = 1;
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(TCHAR *)pData->szLibName,wParam);
	}
	// デフォルトの処理
	if( iRet == 1 ){
		RECT rFrame;

		// Genifa 描画情報取得、一時保存
		IPSSGenifaGetAgs( pHandle, &agsGS );

		//	描画領域をクリップ
		IPSSGetMyFrame( pHandle, &rFrame );
		if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){
			rect rTemp;
			get_clip_rect( agsGS, &rClip );
			nClip = IPSSStartClip( pHandle, agsGS, &rFrame, &rTemp );
		}

		// 描画設定（枠）
		if (pData->bOnOff && IPSSIsNumrSet(&pData->numrOnOff))	// 2000.2.18
			IPSSIsNumrData( &pData->numrOnOff, (LPVOID)&nOnOff );
		else
			nOnOff = 0;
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
		if ( pData->nLineSize == 0 )    nLT = nRB = NOLINE;
		if ( pData->bLineOut == FALSE ) nLine = NOLINE;

		/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
		if ( wParam ==IPPI_REFRESH_CHANGED && pData->nDrawInside && pData->bDisp ){		// 内側のみ
#ifdef _LINUX
			IPSSDrawBox( pHandle, hWnd, NULL, &r, &ri, IPSS_RECT1,
					 -1, -1, pData->nLineSize, nLT, nRB, nLine );
			/* NSV6:変更の描画の場合はOFFｽｸﾘｰﾝ処理する */
			GsLockDctx( agsGS, 1, ri.left, ri.top, ri.right-ri.left, ri.bottom-ri.top );
			bLocked = TRUE;
#endif
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY),
					 -1, -1, pData->nLineSize, nLT, nRB, nLine );
		} else {
#ifdef _LINUX
			/* NSV5:周辺枠・縁取り無しの時は直接描画する */
			if( (pData->nLineSize<=0) && (nLine<0) ){
				GsLockDctx( agsGS, 0, r.left, r.top, r.right-r.left, r.bottom-r.top );
			}else{
				// OFFスクリーン設定 2000.12.07
				GsLockDctx( agsGS, 1, r.left, r.top, r.right-r.left, r.bottom-r.top );
			}
			bLocked = TRUE;
#endif
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, IPSS_RECT1,
					 -1, -1, pData->nLineSize, nLT, nRB, nLine );
		}
		/* 周辺枠有りの場合の内側矩形サイズを補正 2000.12.01 */
		//[NSV3 Porting]
		//removed coorection of inner rectangle size when there are peripheral frames
		//Because it seems that it is not required in linux, it is added to resolve
		//defect of improper Bitmap rectangle draw
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifdef _LINUX
		if(pData->nLineSize==0 && pData->bLineOut == FALSE)
			set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right, (short)ri.bottom );
		else
			set_rect( &gr, (short)ri.left+1, (short)ri.top+1, (short)ri.right-1, (short)ri.bottom-1 );
#else
		set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right, (short)ri.bottom );				//[NSV3 Porting]
#endif/*_LINUX*/

		//	描画実行
		//	T.Sota	ﾌﾙﾊﾟｽﾌｧｲﾙ指定
		TCHAR szFullPath[_MAX_PATH+1] = {0};
		TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1) * 2] = {0};  //  ビットマップ名
#ifndef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szBmpName,
								-1, szBmpName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
#else
		_tcscpy(szBmpName, pData->szBmpName);
#endif
		if( pData->nIndirectFile ){
			if( pData->pszDispFile ){
#ifdef _LINUX
				char	cFilName[BUTTON_LIBNAME_LENGTH+1] = {0};
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pData->pszDispFile,
										-1, cFilName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
				_stprintf(szFullPath,("%s"), FromPathCheck( cFilName, -1 ) );

#else /*_LINUX*/
				_tcscpy( szFullPath,pData->pszDispFile );
#endif /*_LINUX*/
			}else{
				memset(szFullPath,0,sizeof(szFullPath));
			}
		}else
#ifdef _LINUX
		{
			char	cFilName[BUTTON_LIBNAME_LENGTH+1] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBmpName,
									-1, cFilName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
			_stprintf(szFullPath,("%s"), FromPathCheck( cFilName, -1 ) );

		}
#else /*_LINUX*/
			_stprintf(szFullPath,TEXT("%s\\%s"),IPSSGetProjectPath( pHandle ), szBmpName );
#endif /*_LINUX*/
		GenifaDrawBmp( pHandle, agsGS, &gr, szFullPath );// << Y.Tsuji 95対応
#ifndef _LINUX /* V200-82 ビットマップファイル名表示無し 2001.10.11 T.Shimizu↓ */
 		if(IPSSGetCaptionMode(pHandle)){
			TCHAR szString[SZ_ADD_STRING];
#ifdef _LINUX
 			char cBmpName[BUTTON_LIBNAME_LENGTH+1] = {0};
#endif /*_LINUX*/
 			IPSS_CAPTION pCaption = {0};
			pCaption.nCaptionAttrH = 1;
			pCaption.nCaptionOfstH = 0;
			pCaption.nCaptionAttrV = 0;
			pCaption.nCaptionOfstV = 0;
#ifdef _LINUX
			strcpy((char *)pCaption.font.szFontName,"Standard");
#else /*_LINUX*/
			_tcscpy(pCaption.font.szFontName,TEXT("ＭＳ ゴシック"));
#endif /*_LINUX*/
			pCaption.font.nFontPoint = 16;
			pCaption.font.wFontStyle = 0;
			pCaption.font.bFontColor = 0;
// Y.Tsuji 95対応 >>
			TCHAR szBmpName[(BUTTON_LIBNAME_LENGTH+1) * 2];  //  ビットマップ名 
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szBmpName,
									-1, szBmpName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
#else
			_tcscpy(szBmpName, pData->szBmpName);
#endif
#ifdef _LINUX
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szBmpName,
									-1, cBmpName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
			_stprintf(szString,"%s(F)",cBmpName);
#else /*_LINUX*/
			_stprintf(szString,TEXT("%s(F)"),szBmpName);
#endif /* _LINUX */
// << Y.Tsuji 95対応
 			// todo 1. 背景色がないので、透過用にー1を渡す。
			IPSSDrawCaptionEx( pHandle, pIppDraw->hWnd, agsGS,
										&ri, &pCaption, szString, &pData->nFontNum[IPSSGetCurrentLanguage(pHandle)], -1 );
		}
#endif /* V200-82↑ */
#ifdef _LINUX
		/* NSV6:変更描画以外でLockしていたらUnlockする */
		if( bLocked && (wParam!=IPPI_REFRESH_CHANGED) ){
			GsUnlockDctx( agsGS );
		}
		/* クリップを戻す */
		if ( nClip ){
			clip_rect(agsGS,&rClip);
		}
#endif
	}

	if( iRet == 1 ){
		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pData->nBlink > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pIppDraw->r) == 1){
			pData->bReDraw = 1;
		}
#endif
		if ( pData->bBlinkOn && pData->nBlink > 0 ){
			RECT	rFrame;
			IPSSGetMyRect( pHandle, &r );
			IPSSGetMyFrame( pHandle, &rFrame );
			IPSSDrawBox( pHandle, hWnd, NULL, &r, &ri, IPSS_RECT1,
						 -1, -1, pData->nLineSize, -1, -1, pData->bLineOut-1 );
			IPSSDispFlicker( pHandle, agsGS, &r, &ri, &rFrame, 0, pData->nBlink );
		}
	}
	// 描画情報を戻す
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.12.05 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pData->bDisp = TRUE;
	}

	return( bLocked );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawNormalの説明\n
*   ビットマップ部品の全描画を行なう\n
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
* @see	BMP_IPPIOnRefresh
*/
static BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BMP_RUN		pData;
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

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

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawChangeの説明\n
*   ビットマップ部品の変化時描画を行なう\n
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
* @see	BMP_IPPIOnRefresh
*/
static BOOL DrawChange(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BMP_RUN		pData;
	RECT				rBounds, rectFrame;
	short				nChanged;
	AGSWINDOW_SYS		*agsGS;
	BOOL				bLocked  = FALSE;	// NSV6:OFFｽｸﾘｰﾝﾌﾗｸﾞ
	BOOL				bLockedT = FALSE;	// NSV6:OFFｽｸﾘｰﾝﾌﾗｸﾞ(背景透明)
/*KIMURA 2000/10/16 他の部品の上に描画してしまう start*/
	PIPPI_DRAW_PARTS pidpDraw; 
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
/*KIMURA 2000/10/16 他の部品の上に描画してしまう end*/

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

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
			pData->bOverlap = 1;
			IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
			pData->bOverlap = 0;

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
	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

	/* NSV5:周辺枠と縁取りが無い時は背景から書き直し */
	if( (pData->nLineSize<=0) && (pData->bLineOut==0) ){
#ifdef _LINUX
		/* NSV6:背景から描画時のちらつき防止のためここでOFFｽｸﾘｰﾝ処理する(描画ﾛｯｸする) */
		GsLockDctx( agsGS, 1, pidpDraw->r.left, pidpDraw->r.top,
					pidpDraw->r.right -pidpDraw->r.left,
					pidpDraw->r.bottom-pidpDraw->r.top );
		bLockedT = TRUE;
#endif
		//	背景画を描画
		IPSSDispBack( pHandle, &rBounds, &rectFrame);
		/// todo . 2009/11/06 補正はしない！！！
//		rBounds.right++;
//		rBounds.bottom++;
		//	重なっている部分を再描画
		pData->bOverlap = 2;
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame,0);
		pData->bOverlap = 0;
	}

	// 再描画処理
	bLocked = DrawParts( pHandle, wParam, lParam, pData );

	/* 自部品と重なっている部分を再描画 */
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData->bOverlap = 1;
	IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, pidpDraw->lDispIndex);
	pData->bOverlap = 0;

#ifdef _LINUX
	/* NSV6:描画ﾛｯｸを解除する */
	if( bLocked ){
		GsUnlockDctx( agsGS );
	}
	if( bLockedT ){
		GsUnlockDctx( agsGS );
	}
#endif

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawOverlapの説明\n
*   ビットマップ部品の重なり時描画を行なう\n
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
* @see	BMP_IPPIOnRefresh
*/
static BOOL DrawOverlap(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BMP_RUN		pData;
	long				*plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pData->bOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	if ( pData->bOverlap == 1 ){ return( TRUE ); }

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
