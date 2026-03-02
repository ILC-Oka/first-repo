// @(h) LDrawDraw.cpp

// @(s) 
//		連続線部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		連続線描画部品に関する描画関数群を集めたものである。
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
// 関数型宣言
#ifdef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* LDR_IPPIOnRefresh(連続線描画部品の描画処理)\n
* 全描画、変更描画、重なり描画の各描画コマンドを実行する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 描画処理実施\n
* @return	FALSE : 描画処理未実施\n
*
* @see	PNLDisp(Disp.cpp)
*/
#ifdef _LINUX
BOOL LDR_IPPIOnRefresh(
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

	case IPPI_REFRESH_FLICKER_ON:		/* 連続線描画部品はフリッカしない */
	case IPPI_REFRESH_FLICKER_OFF:
		break;

	default :
		break;
	}

	return bFlag;
}


//////////////////////////////////////////////////////////////////////////////
/**
* DrawParts(連続線描画部品)\n
*   連続線部品の描画設定とモニタ結果に従い線の描画を行う\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_LINE_DRAW_RUN	*pData		I:連続線描画部品情報
*
* @return	TRUE  : 描画処理実施\n
*			FALSE : 描画処理未実施\n
*
*/
static BOOL DrawParts(
	void*					pHandle,	//(i)部品ハンドル
	int						wParam,		//(i)メッセージ
	void*					lParam,		//(i)メッセージのパラメータ格納エリア
	PPANEL_LINE_DRAW_RUN	pData)		//(i)連続線描画部品情報
{
	AGSWINDOW_SYS		*agsGS;
	RECT				rBounds;
	RECT				rFrame;
	RECT				rDraw;
	rect				rClip;
	BOOL				bClip;
	WORD				wColor;
	poly				PolyLine;
	point				pts[MAX_LINE_DRAW];

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) || (pData==NULL) ){
		return( FALSE );
	}

	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rFrame );
#ifdef _LINUX
	IPSSOffsetRect( &rBounds, &rDraw, &rFrame );
#else
	memcpy( &rDraw, &rBounds, sizeof(RECT) );
	OffsetRect( &rDraw, rFrame.left, rFrame.top );
#endif

	/* 線色を取得する。間接指定でBCD異常なら描画を行わない */
	IPSSIsNumrData( &pData->numrLineColor, &wColor );
	if( pData->addrLineColor.nType >= TYPE_LOCAL ){
		if( IPSSCnvIndirectBcdBin(pHandle, TYPE_LINEDRAW, CNVTYPE_BCD2BIN, &wColor)==0 ){
			return( FALSE );
		}
		if( wColor >= 253 ){ wColor = 15; }	/* 範囲外ならNo15の色(白)にする */
	}

	/* Genifa描画情報取得と線の属性設定 */
	IPSSGenifaGetAgs( pHandle, &agsGS );

	/* ｸﾘｯﾌﾟ領域を取得し、部品サイズでｸﾘｯﾌﾟする */
	rDraw.right  -= 1;
	rDraw.bottom -= 1;
	/* IPPI_REFRESH_DRAWの時ﾌﾚｰﾑ範囲のｸﾘｯﾌﾟが正常で無い件の対策（補正） */
	if( (rFrame.right>0) && (rFrame.bottom>0) ){
		if( rDraw.right  > rFrame.right  ){ rDraw.right  = rFrame.right;  }
		if( rDraw.bottom > rFrame.bottom ){ rDraw.bottom = rFrame.bottom; }
	}
	bClip = IPSSStartClip( pHandle, agsGS, &rDraw, &rClip );
	if( bClip == FALSE ){ return FALSE; }

	/* 連続線の描画実行 */
	pen_dash_win( agsGS, pData->ucLineType );
	pen_size( agsGS, pData->ucLineWidth, pData->ucLineWidth );
#ifdef _LINUX
	if( IPSSIsTestMode( pHandle ) ){
#else
	if( 0 ){
#endif
		if( pData->addrLineColor.nType >= TYPE_LOCAL ){
			wColor = 7;					/* 画面データ確認で間接指定時は灰色 */
		}
		PolyLine.num_pts = 4;
		PolyLine.pts     = pts;
		pts[0].X = 0;
		pts[0].Y = (short)(rBounds.bottom - rBounds.top);
		pts[1].X = (short)(rBounds.right  - rBounds.left) / 2;
		pts[1].Y = (short)(rBounds.bottom - rBounds.top)  / 3;
		pts[2].X = (short)(rBounds.right  - rBounds.left) / 2;
		pts[2].Y = (short)(rBounds.bottom - rBounds.top)  * 2 / 3;
		pts[3].X = (short)(rBounds.right  - rBounds.left);
		pts[3].Y = 0;
	}else{
		PolyLine.num_pts = pData->wDrawCnt;
		PolyLine.pts     = pts;
		memcpy( &pts, pData->pwDrawData, sizeof(point)*pData->wDrawCnt );
	}
	pen_color( agsGS, wColor );
	offset_poly( &PolyLine, rBounds.left+rFrame.left, rBounds.top+rFrame.top );
	if( pData->ucShapeType == LDRAW_TYPE_POINT ){	/* 頂点指定 */
#ifdef _LINUX
		drw_gdc_sync( agsGS->drwctx() );
		draw_polyline( agsGS, &PolyLine, (wColor+256), agsREP );
#else
		int i;
		move_to( agsGS, pts[0].X, pts[0].Y );
		for( i=1 ; i<PolyLine.num_pts ; i++ ){
			line_to( agsGS, pts[i].X, pts[i].Y );
			if( pData->ucLineWidth>1 ){
				if( (i+1) < PolyLine.num_pts ){
					draw_Boldpoly( agsGS, &pts[i-1] );
				}
			}
		}
#endif
	}

	/* ペンの設定を戻す */
	pen_dash_win( agsGS, 0 );
	pen_size( agsGS, 0, 0 );

	/* アドレス表示 */
 	if(IPSSGetCaptionMode(pHandle)){
 		TCHAR szAddr[SZ_ADD_STRING];									//アドレス文字列格納用
 		TCHAR szCnt[16];									//座標点数用
 		IPSSChangeDeviceString( pHandle, &pData->addrFirstPoint, szAddr, sizeof(szAddr)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
		_stprintf( (TCHAR*)szCnt, ("(P%d)"), pData->nCnt );	
		_tcscat( szAddr, szCnt );
#ifdef _LINUX
		IPSSDrawAddress( ((IPPI_DRAW_PARTS*)lParam)->hWnd,
#else
		IPSSDrawAddress( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
#endif
						 agsGS,								//	GENIFA描画ハンドル
				 		 &((PIPPI_DRAW_PARTS)lParam)->r,	//	描画矩形
				 		 szAddr);							//	アドレス文字列
	}

	/* ｸﾘｯﾌﾟを戻す */
	if( bClip ){ clip_rect( agsGS, &rClip ); }

	return( TRUE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawNormal(部品表示：全描画)\n
*   部品全体の描画を行う\n
*   表示更新では無いので部品の重ね合わせ描画の考慮は不要\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_LINE_DRAW		*pResult	I:部品情報
*
* @return	TRUE  : 描画処理実施\n
* @return	FALSE : 描画処理未実施\n
*
*/
static BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PIPPI_DRAW_PARTS		pidpDraw; 
	PPANEL_LINE_DRAW_RUN	pData;

	/* パラメータチェック */
	if( (pHandle==NULL) || (lParam==NULL) ){
		return( FALSE );
	}

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData( pHandle );
	if( pData==NULL ){ return( FALSE ); }

	/* 再描画フラグクリア */
	if( IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1 ){
		pData->bReDraw = FALSE;
	}

	/* 再描画処理 */
	DrawParts( pHandle, wParam, lParam, pData );

	return( TRUE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawChange(部品表示：変更描画)\n
*   部品状態変更により描画を行う\n
*   表示更新なので背景から再描画を行う必要がある\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_LINE_DRAW		*pResult	I:部品情報
*
* @return	TRUE  : 描画処理実施\n
* @return	FALSE : 描画処理未実施\n
*
*/
static BOOL DrawChange(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PIPPI_DRAW_PARTS 		pidpDraw;
	PPANEL_LINE_DRAW_RUN	pData;
	AGSWINDOW_SYS			*agsGS;
	RECT					rBounds;
	RECT					rFrame;

	/* パラメータチェック */
	if( pHandle==NULL ){ return( FALSE ); }
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData( pHandle );
	if( pData==NULL ){ return( FALSE ); }

	/* 変化が無ければ再描画しない */
	if( pData->bReDraw == FALSE ){ return( TRUE ); }
	/* 再描画フラグクリア */
	pData->bReDraw = FALSE;

	/* 描画用情報取得 */
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rFrame );

	/* 部品の背景は無いので画面の背景から書き直す */
#ifdef _LINUX
	GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
				((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left+1,
				((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top+1 );
#endif
	IPSSDispBack( pHandle, &rBounds, &rFrame);
	pData->nOverlap = 2;	/* 自分より下側のみ再描画する */
#ifdef _LINUX
	/// todo . 2009/11/06 補正はしない！！！
//	rBounds.right++;		/* 背景描画時に右下１ﾄﾞｯﾄ大きく描くので補正 */
//	rBounds.bottom++;
#endif
	IPSSDispAllPageRect(pHandle, &rBounds, &rFrame, 0);
	pData->nOverlap = 0;
	if(rFrame.left || rFrame.right || rFrame.top || rFrame.bottom){
		IPSSDispClip(pHandle,agsGS,&rFrame);		/*Frame内では再度クリップ */
	}

	/* 再描画処理 */
	DrawParts( pHandle, wParam, lParam, pData );

	/* 自部品と重なっている部分を再描画 */
	pData->nOverlap = 1;
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	if( pidpDraw ){
		IPSSDispAllPageRect(pHandle, &rBounds, &rFrame, pidpDraw->lDispIndex);
	}
	pData->nOverlap = 0;

#ifdef _LINUX
	GsUnlockDctx( agsGS );
#endif

	return( TRUE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawChange(部品表示：重なり描画)\n
*   他部品の表示更新により影響がある場合に呼び出される\n
*   再描画が必要な矩形範囲がクリップされている状態なので再描画のみ行う\n
*
* @param void					*pHandle	I:部品ハンドル
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void					*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_LINE_DRAW		*pResult	I:部品情報
*
* @return	TRUE  : 描画処理実施\n
* @return	FALSE : 描画処理未実施\n
*
*/
static BOOL DrawOverlap(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_LINE_DRAW_RUN	pData;
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	/* パラメータチェック */
	if( (pHandle==NULL) || (pResult==NULL) ){
		return( FALSE );
	}

	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData( pHandle );
	if( pData==NULL ){ return( FALSE ); }

	/* 重ね合わせの描画時は自分は描画しない */
	if ( wParam == IPPI_REFRESH_OVERLAP && pData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	if ( pData->nOverlap == 1 ){ return( FALSE ); }

	/* 再描画処理 */
	DrawParts( pHandle, wParam, lParam, pData );

	return( TRUE );
}
