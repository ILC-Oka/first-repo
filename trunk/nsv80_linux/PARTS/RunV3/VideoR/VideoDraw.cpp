// @(h) VideoDraw.cpp

// @(s) 
//		ビデオ表示部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		ビデオ表示部品に関する描画関数群を集めたものである。
//

// 作成     2001.07.18 (清水剛)

// 修正履歴
// 2001.07.18 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructVideo.h"
#include "Video_API_l.h"		/* VIDEO用定義 */

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;		/* OS-9共通領域 */


//////////////////////////////////////////////////////////////////////////////
// 関数型宣言
#ifdef _LINUX
BOOL DrawVideo( void *, HWND, AGSWINDOW_SYS, RECT, short,
                       short *, short, short, short, short );
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_VIDEO_OM_RUN pData);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* VDO_IPPIOnRefresh(ビデオ部品描画処理)\n
* ユーザ画面\n
*   RGB無しビデオボードの場合は表示処理無し\n
*   RGB付きビデオボードの場合は表示処理有り\n
* 画面データ確認\n
*   常に表示処理有り\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 処理実施\n
*			FALSE : 処理未実施\n
*
* @note NSV51でRGB付きビデオボードの描画有無チェック追加
*/
#ifdef _LINUX
BOOL VDO_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int   wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;

#ifdef _LINUX
	// テストモードの場合のみ描画処理実施
	// NSV51:2ch(RGB付き)ボードの場合も描画を行う
	if ( !IPSSIsTestMode(pHandle) && (wincmn->getnVideoBoard()!=VIDEO_TYPE_2CH) ){
		return( TRUE );
	}
#endif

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

	case IPPI_REFRESH_FLICKER_ON:		/* ビデオ部品はフリッカしない */
	case IPPI_REFRESH_FLICKER_OFF:
		break;

	default :
		break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawVideo(ビデオ設定状態の文字列表示)\n
* 選択中のCHとビデオ入力形式を表示する
*
* @param void			*pHandle,	I: 部品ハンドル
* @param HWND			hWnd,		I: ウィンドウハンドル
* @param AGSWINDOW_SYS	*agsGS,		I: GENIFA描画ハンドル
* @param RECT			*r,			I: 描画矩形領域
* @param short			nEdgeColor,	I: 縁描画色 (-1:描画なし)
* @param short			*pnFontNum,	I: フォント番号
* @param short			nSize,		I: 表示サイズ
* @param short			nPos,		I: 表示位置
* @param short			nCh,		I: 表示ch
* @param short			nType		I: 入力タイプ
*
* @return	TRUE  : 処理実施\n
*			FALSE : 処理未実施\n
*
* @note NSV51でRGB表示処理追加
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
static BOOL DrawVideo(
			void *pHandle,			// 部品ハンドル
			HWND hWnd,				// ウィンドウハンドル
			AGSWINDOW_SYS *agsGS,	// GENIFA描画ハンドル
			RECT *r,				// 描画矩形領域
			short nEdgeColor,		// 縁描画色 (-1:描画なし)
			short *pnFontNum,		// フォント番号
			short nSize,			// 表示サイズ
			short nPos,				// 表示位置
			short nCh,				// 表示ch
			short nType )			// 入力タイプ
{
	RECT				ri;
	RECT				rDraw;
	TCHAR				szVideoDisp[32];
	IPSS_CAPTION		Caption;

#ifdef _LINUX
	ASSERT(r != NULL);
	/* NSV51:テストモードで無い場合はビデオ表示色で塗りつぶしを行う */
	if( !IPSSIsTestMode(pHandle) ){
		/* RGBの時は描画不要 */
		if( (IPSSGetVideoBoard(pHandle)==VIDEO_TYPE_2CH) && (nCh==VIDEO_RGB) ){
			return( TRUE );
		}
		GsLockDctx( agsGS, 1, r->left, r->top,
		            r->right-r->left+1, r->bottom-r->top+1 );
		IPSSDrawBox( pHandle, hWnd, agsGS, r, &ri, IPSS_RECT1,
					 IPSSGetVideoColor(pHandle,0), -1, 0, -1, -1, -1 );
		GsUnlockDctx( agsGS );
		return( TRUE );
	}
#endif

	// 描画矩形サイズ設定
	memcpy(  &rDraw, r, sizeof(RECT) );
	if ( nSize == SIZE_QVGA ){	// QVGA(640X480)の場合
		switch( nPos ){
		case POS_LU:		// 左上
			rDraw.right  = r->left + 320;
			rDraw.bottom = r->top  + 240;
			break;
		case POS_LD:		// 左下
			rDraw.right  = r->left + 320;
			rDraw.top    = r->top  + 240;
			break;
		case POS_RU:		// 右上
			rDraw.left   = r->left + 320;
			rDraw.bottom = r->top  + 240;
			break;
		case POS_RD:		// 右下
			rDraw.left   = r->left + 320;
			rDraw.top    = r->top  + 240;
			break;
		default:
			return (FALSE);
			break;
		}
	} else if ( (nSize == SIZE_VGA) || (nSize >= SIZE_SVGA) ){
		;		// 処理無し
	} else {
		return( FALSE );
	}

	// 描画文字列設定
	/* NSV51:2ch(RGB付き)ボードの場合は入力CHをチェックする */
	if( IPSSGetVideoBoard(pHandle)==VIDEO_TYPE_2CH ){
		if( nCh == VIDEO_RGB ){
			_stprintf( szVideoDisp, (const char*)DEMO_RGB_STR );
		} else {
			if(nCh == VIDEO_VIDEO1)	{ nCh = 1; }
			else					{ nCh = 2; }
			if ( nType == VIDEO_INPUT_NTSC ){
				_stprintf( szVideoDisp, (const char*)DEMO_VIDEO_STR, nCh, DEMO_NTSC_STR );
			} else if ( nType == VIDEO_INPUT_PAL ){
				_stprintf( szVideoDisp, (const char*)DEMO_VIDEO_STR, nCh, DEMO_PAL_STR );
			} else {
				return( FALSE );
			}
		}
	}else{
		if ( nType == VIDEO_INPUT_NTSC ){
			_stprintf( szVideoDisp, (const char*)DEMO_VIDEO_STR, nCh, DEMO_NTSC_STR );
		} else if ( nType == VIDEO_INPUT_PAL ){
			_stprintf( szVideoDisp, (const char*)DEMO_VIDEO_STR, nCh, DEMO_PAL_STR );
		} else {
			return( FALSE );
		}
	}

	// 背景描画
	// OFFスクリーン設定 2000.12.07
	GsLockDctx( agsGS, 0, rDraw.left, rDraw.top,
	            rDraw.right-rDraw.left, rDraw.bottom-rDraw.top );
	/* APT20-284 ビデオイメージ変更 2002.03.06 T.Shimizu(S) */
	/* NSV51:2ch(RGB付き)ボードの場合はビデオ表示色を描画する */
	if( IPSSGetVideoBoard(pHandle)==VIDEO_TYPE_2CH ){
		IPSSDrawBox( pHandle, hWnd, agsGS, &rDraw, &ri, IPSS_RECT1,
					 IPSSGetVideoColor(pHandle,0), -1, 0, -1, -1, nEdgeColor );
	}else{
		if( (nSize==SIZE_QVGA) && (	nPos==POS_LD || nPos==POS_RU ) ){
			IPSSDrawBox( pHandle, hWnd, agsGS, &rDraw, &ri, IPSS_RECT1,
						 DEMO_BACK_COLOR+1, -1, 0, 0, 0, nEdgeColor );
		} else {
			IPSSDrawBox( pHandle, hWnd, agsGS, &rDraw, &ri, IPSS_RECT1,
						 DEMO_BACK_COLOR, -1, 0, 0, 0, nEdgeColor );
		}
	}
	if( nEdgeColor != -1 ){
		pen_dash( agsGS, 0 );
		pen_size( agsGS, 1, 1 );
		pen_color(agsGS, nEdgeColor );
		move_to( agsGS, (short)rDraw.left+1,  (short)rDraw.top    );
		line_to( agsGS, (short)rDraw.left+1,  (short)rDraw.bottom );
		move_to( agsGS, (short)rDraw.right-2, (short)rDraw.top    );
		line_to( agsGS, (short)rDraw.right-2, (short)rDraw.bottom );
	}
	/* APT20-284 ビデオイメージ変更 2002.03.06 T.Shimizu(E) */

	// 文字列描画
	Caption.nCaptionAttrH = 0;
	Caption.nCaptionOfstH = 0;
	Caption.nCaptionAttrV = 0;
	Caption.nCaptionOfstV = 0;
#ifdef _OS9000
	_stprintf( Caption.font.szFontName, ("%s"), VIDEO_FONT_NAME );
#else
	_tcscpy(Caption.font.szFontName,(WCHAR *)VIDEO_FONT_NAME);
#endif
	Caption.font.nFontPoint = 0x8101;
	Caption.font.wFontStyle = 0;
	/* NSV51:2ch(RGB付き)ﾎﾞｰﾄﾞの場合はビデオ表示色と反転色で表示する（灰色除く）*/
	if( (IPSSGetVideoBoard(pHandle)==VIDEO_TYPE_2CH) && 
		(IPSSGetVideoColor(pHandle,0)!=7) && (IPSSGetVideoColor(pHandle,0)!=8) ){
		Caption.font.bFontColor = 15;
#ifdef _LINUX
//		TODO:: To be ported
//		agsGS->str_blt_mix = agsXOR;
		IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, &rDraw, &Caption, szVideoDisp, pnFontNum, 0 );
//		agsGS->str_blt_mix = agsREP;
#else
		drawing_mode( agsGS, agsXOR );
		Caption.font.bFontColor = (BYTE)IPSSGetVideoColor( pHandle, 0 );
		IPSSDrawCaptionEx2( pHandle, hWnd, agsGS, &rDraw, &Caption, szVideoDisp, pnFontNum, 0 );
		drawing_mode( agsGS, agsREP );
#endif /*_LINUX*/
	} else {
		Caption.font.bFontColor = 0;
		// todo 1.
		IPSSDrawCaptionEx( pHandle, hWnd, agsGS, &rDraw, &Caption, szVideoDisp, pnFontNum, DEMO_BACK_COLOR );
	}

#ifdef _LINUX
	GsUnlockDctx( agsGS );
#endif /*_LINUX*/

	return( TRUE );
}


//////////////////////////////////////////////////////////////////////////////
/**
* DrawParts(ビデオ部品描画)\n
* ユーザ画面\n
*   RGB無しビデオボードの場合は何も表示しない\n
*   RGB付きビデオボードの場合はビデオ表示色で塗りつぶす\n
* 画面データ確認\n
*   設定CHとビデオ入力種別を文字列表示する\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_VIDEO_OM_RUN	*pResult	I:ビデオ設定情報
*
* @return	TRUE  : 処理実施\n
*			FALSE : 処理未実施\n
*
* @note NSV51でRGB付きビデオボードの描画処理追加
* @todo 1.	2008.09.08 [NSV810] NS15　XGA対応
*/
static BOOL DrawParts(
	void*				pHandle,	//(i)部品ハンドル
	int					wParam,		//(i)メッセージ
	void*				lParam,		//(i)メッセージのパラメータ格納エリア
	PPANEL_VIDEO_OM_RUN pData)		//(i)ビデオ設定情報
{
	AGSWINDOW_SYS		*agsGS;
	PIPPI_DRAW_PARTS	pIppDraw; 
	HWND				hWnd;
	RECT				r;
	short				nLine;
	short				nCurLang;

#ifdef _LINUX
	ASSERT(lParam != NULL);
#endif

	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );

	// Genifa 描画情報取得、一時保存
	IPSSGenifaGetAgs( pHandle, &agsGS );

	// 描画設定（縁）
	if ( pData->nLineOut == FALSE ){
		nLine = NOLINE;
	} else {
		nLine = pData->nLineOutCol;
	}

	// ビデオ部品イメージ描画
	nCurLang = IPSSGetCurrentLanguage(pHandle);
	// todo 1. VGA、SVGA、XGA[NSV810]の場合
	if ( (pData->nDispSize==SIZE_VGA) || (pData->nDispSize==SIZE_SVGA) || (pData->nDispSize==SIZE_XGA) ){
		DrawVideo( pHandle, hWnd, agsGS, &r, nLine, &pData->nFontNum[nCurLang],
		           pData->nDispSize, 0, pData->chA, pData->nInputType );
	}
	// QVGAの場合
	else if ( pData->nDispSize==SIZE_QVGA ){
		/* XXX */
		if ( pData->chA ){	// 左上
			DrawVideo( pHandle, hWnd, agsGS, &r, nLine, &pData->nFontNum[nCurLang],
			           pData->nDispSize, 0, pData->chA, pData->nInputType );
		}
		if ( pData->chB ){	// 左下
			DrawVideo( pHandle, hWnd, agsGS, &r, nLine, &pData->nFontNum[nCurLang],
			           pData->nDispSize, 1, pData->chB, pData->nInputType );
		}
		if ( pData->chC ){	// 右上
			DrawVideo( pHandle, hWnd, agsGS, &r, nLine, &pData->nFontNum[nCurLang],
			           pData->nDispSize, 2, pData->chC, pData->nInputType );
		}
		if ( pData->chD ){	// 右下
			DrawVideo( pHandle, hWnd, agsGS, &r, nLine, &pData->nFontNum[nCurLang],
			           pData->nDispSize, 3, pData->chD, pData->nInputType );
		}
	} else {
		/* XXX */
		;	// 処理無し
	}

	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pData->bDisp = TRUE;
	}

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビデオ部品表示：描画）
//
// 機能		:	IPPI_REFRESH_DRAW処理
//
// 返り値	:	表示   : FALSE
//				非表示 : TRUE
//
// 機能説明	:	通常の再描画処理を行う
//
static BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_VIDEO_OM_RUN	pData;

	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	pData->bReDraw = FALSE;

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
static BOOL DrawChange(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_VIDEO_OM_RUN	pData;
	RECT				rBounds, rectFrame;
	short				nChanged;
	AGSWINDOW_SYS		*agsGS;
	PIPPI_DRAW_PARTS 	pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	nChanged = pData->bReDraw;
	pData->bReDraw = FALSE;

	// 変化が無ければ再描画しない
	if ( nChanged == FALSE ) return( TRUE );

#ifdef _LINUX
	ASSERT(lParam != NULL);
#endif
	// クリップする
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );
	IPSSGetMyRect ( pHandle, &rBounds );

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	/// todo . 2009/11/06 補正はしない！！！
//	rBounds.left--;
//	rBounds.top--;
//	rBounds.right++;
//	rBounds.bottom++;

	/* 自部品と重なっている部分を再描画 */
	pData->bOverlap = TRUE;
	IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, pidpDraw->lDispIndex);
	pData->bOverlap = FALSE;

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
static BOOL DrawOverlap(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_VIDEO_OM_RUN	pData;

	pData = (PPANEL_VIDEO_OM_RUN)IPSSGetMyData( pHandle );

	// 重ね合わせの描画時は自分は描画しない
	if ( pData->bOverlap == TRUE ) return( TRUE );

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
}
