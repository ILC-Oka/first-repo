// @(h) TempInDraw.cpp

// @(s) 
//		テンポラリ入力部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		テンポラリ入力表示部品に関する描画関数群を集めたものである。
//

// 修正履歴
// 2004.04.06 T.Shimizu	新規作成
//#define _FUNCSTATIC

#include "partscommoninclude.h"
#include "StructTempIn.h"
#include "COLOR.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// 関数型宣言
#ifdef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX

//////////////////////////////////////////////////////////////////////////////
/**
* TMP_IPPIOnRefresh(部品描画要求処理)\n
* 変化、全体、重なりの各種別毎の描画処理を実行する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*
* @note NSV60で新規作成
*/
#ifdef _LINUX
BOOL TMP_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int   wParam,	//(i)メッセージ番号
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
	case IPPI_REFRESH_FLICKER_ON:		/* テンポラリ入力部品はフリッカしない */
	case IPPI_REFRESH_FLICKER_OFF:
		break;
	default :
		break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawParts(テンポラリ入力部品描画)\n
* 入力中以外は立体枠付き矩形のみ描画する\n
* 入力開始状態で入力していない場合は入力前の値（文字）を表示する\n
* 入力中は入力バッファの文字を表示する\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_TEMPIN_OM_RUN	*Mem		I:テンポラリ入力部品情報
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*
* @note NSV60で新規作成
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 2.	2013.04.16 [APT07-071] 入力中文字色が白の場合、7セグの文字が表示されない。
*/
static BOOL DrawParts(
	void*					pHandle,	//(i)部品ハンドル
	int						wParam,		//(i)メッセージ
	void*					lParam,		//(i)メッセージのパラメータ格納エリア
	PPANEL_TEMPIN_OM_RUN	pMem)		//(i)ビデオ設定情報
{
	AGSWINDOW_SYS		*agsGS;			/* Genifaハンドル      */
	PIPPI_DRAW_PARTS	pIppDraw; 		/* 描画情報            */
	IPSS_CAPTION		ipssCaption;	/* フォント構造体      */
	HWND				hWnd;			/* ウィンドウハンドル  */
	RECT				r;				/* 部品サイズ          */
	RECT				rDummy;			/* 内側矩形ｻｲｽﾞ受け用  */
	RECT				rInput;			/* 文字表示領域        */
	rect				rInp;			/* 文字表示領域計算用  */
	short				nEdgeCol;		/* 縁線の色(-1=非表示) */
	short				nCurLang;		/* 銘板番号            */
	short				nEchoBack;		/* ｴｺｰﾊﾞｯｸ有無         */
	WORD				wCursor;		/* ｶｰｿﾙ位置            */
	TCHAR				szText[1024];	/* 表示する文字列      */

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (pMem==NULL) ){ return TRUE; }

	/* データ設定 */
	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );

	/* Genifa 描画情報取得 */
	IPSSGenifaGetAgs( pHandle, &agsGS );

	/* 描画設定（縁）*/
	if ( pMem->wOption & SET_PARTS_EDGE ){
		nEdgeCol = (short)pMem->ucEdgeColor;
	} else {
		nEdgeCol = NOLINE;
	}

	/* 部品の枠を描画する */
	IPSSDrawBox( pHandle,
				 ((IPPI_DRAW_PARTS*)lParam)->hWnd,
				agsGS,
				&((IPPI_DRAW_PARTS*)lParam)->r,
				&rInput,
				IPSS_RECT1,
				(short)pMem->ucBackColor,
				-1,
				(short)pMem->nFrameSize,
				(short)pMem->ucLineLTColor,
				(short)pMem->ucLineRBColor,
				(short)nEdgeCol);

	/* テンポラリ入力中で無ければ文字表示無し */
	if( IPSSGetTempInput(pHandle,pMem->nDispType) == 0 ){
		return TRUE;
	}
    /* 自部品がテンポラリ表示しない場合は文字表示無し */
	if( pMem->nTempMode == TEMP_MODE_NOSTR ){
		return TRUE;
	}

	/* 表示文字列用フォント情報設定 */
	nCurLang = IPSSGetCurrentLanguage(pHandle);
	ipssCaption.nCaptionAttrH = pMem->pCaption[nCurLang].nCaptionAttrH;
	ipssCaption.nCaptionOfstH = pMem->pCaption[nCurLang].nCaptionOfstH;
	ipssCaption.nCaptionAttrV = pMem->pCaption[nCurLang].nCaptionAttrV;
	ipssCaption.nCaptionOfstV = pMem->pCaption[nCurLang].nCaptionOfstV;
	memcpy( &ipssCaption.font, &pMem->pCaption[nCurLang].font, sizeof(IPSS_FONT));

	if( pMem->nTempMode==TEMP_MODE_INPUT ){
		/* 入力中の場合は指定の背景色と文字色に設定する */
		// todo 1.
		int nHeight = IPSSGetFontHeight( pHandle, &ipssCaption, szText );
		rInp.Xmin = (short)rInput.left;
		rInp.Ymin = (short)(rInput.top+(rInput.bottom-rInput.top)/2 - nHeight/2-1);
		if(rInp.Ymin < 0){ rInp.Ymin = 0; }
		if(rInp.Ymin < rInput.top ){ rInp.Ymin=(short)rInput.top; }
		rInp.Xmax = (short)rInput.right;
		rInp.Ymax = (short)(rInput.top+(rInput.bottom-rInput.top)/2 + nHeight/2+1);
		if(rInp.Ymax > rInput.bottom){ rInp.Ymax = (short)rInput.bottom+1; }
		rInput.left   = rInp.Xmin+1;
		rInput.top    = rInp.Ymin;
		rInput.right  = rInp.Xmax;
		rInput.bottom = rInp.Ymax;
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1,
						IPSSGetInputBackColor(pHandle),	// 指定背景色を取得
						LWHITE,
						0, 
						-1,
						-1,
						-1);
		ipssCaption.nCaptionAttrH = 1;			//  銘板の位置 横(左寄せ) 
		ipssCaption.nCaptionAttrV = 0;			//  銘板の位置 縦(中央) 
		ipssCaption.font.bFontColor = (BYTE)IPSSGetInputStringColor(pHandle);	// 指定文字色を取得 
		/* 文字列を取得する */
		IPSSGetTempStr(pHandle,4,szText,&wCursor,&nEchoBack);
	}else{
		/* 文字列を取得する */
		IPSSGetTempStr(pHandle,pMem->nDispType,szText,&wCursor,&nEchoBack);
	}

	/* '*'ｴｺｰﾊﾞｯｸありの場合は'*'で置き換える */
	if ( nEchoBack && (pMem->nDispType==TMPTYPE_INPUT)) {
		IPSSStrToEchoAsta(pHandle,szText,szText,0);
	}
	/* 文字列描画 */
	// todo 1. 7セグ背景色対応
	// todo 2.  2013.04.16 [APT07-071] 数値部品のフォントに７セグメント数字使用時、数値入力中の数値が表示されない件対策
	short nMainColor;												// メインカラー
	// 入力中の場合は、入力中背景色指定する
	if( pMem->nTempMode == TEMP_MODE_INPUT ){
		nMainColor=IPSSGetInputBackColor(pHandle) ;
	// 入力中でない場合は、背景色指定する
	}else{
		nMainColor= pMem->ucBackColor ;
	}	
	IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
						&rInput, &ipssCaption, szText, &pMem->nFontNum[nCurLang], nMainColor );
	/* カーソル描画 */
	if( pMem->nTempMode==TEMP_MODE_INPUT ){
		IPSSSetTempCursor( pHandle, wCursor );
		IPSSDrawCursor( pHandle, agsGS, szText, &ipssCaption, rInput, nEchoBack );
	}

	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pMem->bDisp = TRUE;
	}

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPPI_REFRESH_DRAW－DRAW_ALLの部品描画要求処理\n
* 部品全体を描画する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*/
static BOOL DrawNormal(
	void*	pHandle,	//(i)部品ハンドル
	int		wParam,		//(i)メッセージ番号
	void*	lParam,		//(i)メッセージのパラメータ格納エリア
	void*	pResult)	//(o)結果格納エリア
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );

	/* 再描画フラグクリア */
	pMem->bChanged = FALSE;

	/* 再描画処理 */
	DrawParts( pHandle, wParam, lParam, pMem );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPPI_REFRESH_DRAW－DRAW_CHANGEDの部品描画要求処理\n
* 部品に変化があった場合の描画を行う\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*/
static BOOL DrawChange(
	void*	pHandle,	//(i)部品ハンドル
	int		wParam,		//(i)メッセージ番号
	void*	lParam,		//(i)メッセージのパラメータ格納エリア
	void*	pResult)	//(o)結果格納エリア
{
	RECT					rBounds, rectFrame;
	AGSWINDOW_SYS			*agsGS;
	PIPPI_DRAW_PARTS 		pidpDraw; 
	PPANEL_TEMPIN_OM_RUN	pMem;

	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return 0; }

	/* 変化が無ければ再描画しない */
	if ( pMem->bChanged == FALSE ){ return( TRUE ); }

	/* DB6005:テンポラリ部品の文字列表示開始時はフレーム内かのチェックを行う */
	if ( IPSSGetTempInput( pHandle, pMem->nDispType ) == TMPIN_PARTS ){
		/* フレーム指定無しかフレームが一致した時のみ描画する */
		if( IPSSCheckTempFrame(pHandle) ){
			return( TRUE );
		}
	}
	pMem->bChanged = FALSE;

	/* クリップする */
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

	/* 変更描画処理 */
	DrawParts( pHandle, wParam, lParam, pMem );

	/* 自部品と重なっている部分を再描画 */
	IPSSGetMyRect ( pHandle, &rBounds );
	/// todo . 2009/11/06 補正はしない！！！
//	rBounds.left--;
//	rBounds.top--;
//	rBounds.right++;
//	rBounds.bottom++;
	pMem->bOverlap = TRUE;
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	if( pidpDraw ){
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, pidpDraw->lDispIndex);
	}
	pMem->bOverlap = FALSE;

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPPI_REFRESH_DRAW－DRAW_OVERLAPの部品描画要求処理\n
* 自部品に重なっている部品の描画があった場合の描画を行う\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*/
static BOOL DrawOverlap(
	void*	pHandle,	//(i)部品ハンドル
	int		wParam,		//(i)メッセージ番号
	void*	lParam,		//(i)メッセージのパラメータ格納エリア
	void*	pResult)	//(o)結果格納エリア
{
	PPANEL_TEMPIN_OM_RUN	pMem;

	pMem = (PPANEL_TEMPIN_OM_RUN)IPSSGetMyData( pHandle );
	if( pMem == NULL ){ return 0; }

	/* 重ね合わせの描画時は自分は描画しない */
	if ( pMem->bOverlap == TRUE ) return( TRUE );

	/* 重なり自の描画処理 */
	DrawParts( pHandle, wParam, lParam, pMem );

	return( FALSE );
}
