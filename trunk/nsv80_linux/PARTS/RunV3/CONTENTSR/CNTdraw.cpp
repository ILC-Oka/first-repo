// @(h) MBLdraw.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		ランからの要求(描画要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static BOOL CNTDrawScroll(void* pHandle,int wParam,void* lParam,void* pResult,RECT* r);
static void DrawArrowBox(void* pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp);
static void DrawHArrowBox(void* pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp);

BOOL CNTDrawCheckBack( void* pHandle, PPANEL_MULTICONTENTS_PARTS_RUN pData );
void CNTRect2GenRect( RECT *r2, rect *r1 );


/**
* CNTDrawNormalの説明 \n
* 部品全体の描画を行う\n
* 表示更新では無いので部品の重ね合わせ描画の考慮は不要 \n
*
* @param void*					pHandle		I:部品ハンドル \n
* @param int					wParam		I:メッセージ番号 \n
* @param void*					lParam		I:メッセージのパラメータ \n
* @param void*					pResult		I:部品情報 \n
*
* @return	TRUE  : 描画処理実施 \n
* @return	FALSE : 描画処理未実施 \n
*
*/
BOOL CNTDrawNormal( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTICONTENTS_PARTS_RUN   pData = NULL;
	PIPPI_DRAW_PARTS				 pidpDraw = NULL; 
	AGSWINDOW_SYS					*agsGS = NULL;
	
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );
	
	// 部品領域がクリップ領域と交差しているか確認
	if(IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1){
		// クリップエリアに全部含まれるので更新フラグをリセット
		pData->nChanged = FALSE;
	}
	
	// 表示/非表示の値が確認
	if( IPSSIsNumrValid( &pData->numrCtrlDisp ) == 0 ||
		IPSSIsCtrlFlag( &pData->numrCtrlDisp, pData->nIndirectDisp ) == 0 ){
		return FALSE;
	}
	
	IPSSGenifaGetAgs( pHandle, &agsGS );
	GsLockDctx( agsGS, 0, (short)((IPPI_DRAW_PARTS*)lParam)->r.left, (short)((IPPI_DRAW_PARTS*)lParam)->r.top,
		(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left),
		(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );	
	
	// 再描画処理
	CNTDrawParts( pHandle,  wParam, lParam, pData );
	
	GsUnlockDctx( agsGS );	
	
	return( TRUE );	
	
}

/**
* CNTDrawChangeの説明 \n
* 部品状態変更により描画を行う\n
* 表示更新なので背景から再描画を行う必要がある \n
*
* @param void*					pHandle	I:部品ハンドル \n
* @param int					wParam		I:メッセージ番号 \n
* @param void*					lParam		I:メッセージのパラメータ \n
* @param void*					pResult	I:部品情報 \n
*
* @return	TRUE  : 描画処理実施 \n
* @return	FALSE : 描画処理未実施 \n
*
* @todo1. 2007.04.30 [NSV700] コンテンツ機能不具合No.026
*								①マルチコンテンツの奥に、矩形を配置した。
*								②これをNSで表示すると、矩形が、マルチコンテンツの手前に表示される。
* @todo 2. 2008.02.13 [NSV7003]APT07-064不具合修正に関して横展開（同種の不具合となるため修正）
*/
BOOL CNTDrawChange( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTICONTENTS_PARTS_RUN  pData = NULL;
	PIPPI_DRAW_PARTS				pidpDraw = NULL;
	RECT							rBounds = {0};
	RECT							rectFrame = {0};
	short							nChanged = 0;
	AGSWINDOW_SYS					*agsGS = NULL;
	BOOL						bBack		= FALSE;
	rect						rLock		= { 0 };	
	
	pData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );
	pidpDraw = (PIPPI_DRAW_PARTS)lParam;
	
	// 再描画フラグクリア
	nChanged = pData->nChanged;
	
	// 更新フラグをリセット
	pData->nChanged = FALSE;
	
	if ( nChanged == FALSE ) return( TRUE );
	
	IPSSGenifaGetAgs( pHandle, &agsGS );
	
	/* 矩形情報取得 */
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	
	/* 部品領域でクリップをかける */
	IPSSDispClip( pHandle, agsGS, &rectFrame );
	
	/* ロック */
	CNTRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
	GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );							

	// 表示/非表示の値が確認
	if( IPSSIsNumrValid( &pData->numrCtrlDisp ) == 0 ||
		IPSSIsCtrlFlag( &pData->numrCtrlDisp, pData->nIndirectDisp ) == 0 ){

		/// todo 2. APT07-064不具合修正の横展開として修正
		IPSSDispBack( pHandle, &rBounds, &rectFrame);
		
		/// todo . 2009/11/06 補正はしない！！！
//		rBounds.left--;
//		rBounds.top--;
//		rBounds.right++;
//		rBounds.bottom++;
		
		/* 重なっている部分を再描画(自部品以外すべて再描画)  */
		pData->nOverlap = 1;
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
		pData->nOverlap = 0;
		
		/* アンロック */
		GsUnlockDctx( agsGS );
		
		return FALSE;
	}
	
	/* 透過領域が設定されている場合、背景から描画 */
	bBack = CNTDrawCheckBack( pHandle, pData );
	if( bBack ){
		IPSSDispBack( pHandle, &rBounds, &rectFrame);
		
		/// todo . 2009/11/06 補正はしない！！！
//		rBounds.left--;
//		rBounds.top--;
//		rBounds.right++;
//		rBounds.bottom++;
		
		/* 重なっている部分を再描画（自部品で再描画やめる） */
		pData->nOverlap = 2;
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
		pData->nOverlap = 0;
		
	}
	
	// 部品描画
	CNTDrawParts(pHandle, wParam, lParam, pResult);
	
	/* 重なっている部分を再描画(自部品以外すべて再描画) */
	// @todo1. 2007.04.30 [NSV700] コンテンツ機能不具合No.026
	pData->nOverlap = 1;
	IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, pidpDraw->lDispIndex);
	pData->nOverlap = 0;
	
	GsUnlockDctx( agsGS );	
	
	return TRUE;
}

/**
* CNTDrawOverlapの説明 \n
* 他部品の表示更新により影響がある場合に呼び出される\n
* 再描画が必要な矩形範囲がクリップされている状態なので再描画のみ行う \n
*
* @param void*					pHandle		I:部品ハンドル \n
* @param int					wParam		I:メッセージ番号 \n
* @param void*					lParam		I:メッセージのパラメータ \n
* @param void*					pResult		I:部品情報 \n
*
* @return	TRUE  : 描画処理実施 \n
* @return	FALSE : 描画処理未実施 \n
*
*/
BOOL CNTDrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTICONTENTS_PARTS_RUN  pData = NULL;
	long							*plRet = (long *)pResult;
	
	pData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );
	
	if ( wParam == IPPI_REFRESH_OVERLAP && pData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	
	if ( pData->nOverlap == 1 ){ 
		return TRUE;
	}
	
	// 表示/非表示の値を確認
	if( IPSSIsNumrValid( &pData->numrCtrlDisp ) == 0 ||
		IPSSIsCtrlFlag( &pData->numrCtrlDisp, pData->nIndirectDisp ) == 0 ){
		return FALSE;
	}
	
	// 部品描画
	CNTDrawParts(pHandle, wParam, lParam, pResult);
	return TRUE;
}

/**
* CNTDrawParts \n
* 描画設定とモニタ結果に従い描画を行う\n
*
* @param void*					pHandle		I:部品ハンドル \n
* @param void*					lParam		I:メッセージのパラメータ \n
* @param void*					*pResult	O:メッセージのパラメータ \n
*
* @return	TRUE  : 描画処理実施 \n
*			FALSE : 描画処理未実施 \n
* @todo 1. 2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
BOOL CNTDrawParts( void* pHandle, int wParam, void* lParam, void* pResult )
{
	AGSWINDOW_SYS					*agsGS = NULL;
	PPANEL_MULTICONTENTS_PARTS_RUN	pData = NULL;
	PIPPI_DRAW_PARTS				pIppDraw = NULL; 
	HWND							hWnd;
	RECT							r;
	short							nOnOff = 0;
	PANEL_FONT_INDEX                font = {0};
	RECT							rBounds	= {0};
	RECT							rectFrame = {0};
	// IPSS関数用
	RECT	ri;
	short	nLT,nRB,nLine;
	short	wBack = 7;
	
	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );
//=========================================================
// [NSV3 Porting] <common changes regarding border issues>
//=========================================================
#ifndef _LINUX
	r.bottom += 1;
	r.right += 1;
#endif/*_LINUX*/
	int iRet = 1;
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pData->szLibName,wParam);
	}
	
	// Genifa 描画情報取得、一時保存
	IPSSGenifaGetAgs( pHandle, &agsGS );
	
	// 描画設定（背景色)
	for (int i = 0; i < pData->wBackColorNum; i++) {
		if (pData->wContents == pData->ppnlBackColor[i].wContents) {
			if (pData->ppnlBackColor[i].nFill) {
				wBack = pData->ppnlBackColor[i].wBackColor;
			} else {
				wBack = -1;
			}
			break;
		}
	}
	
	// 描画設定（枠）
	if(pData->nFrameOnOff)		// 2000.2.21
		IPSSIsNumrData( &pData->numrFrame, (LPVOID)&nOnOff );
	else
		nOnOff = 0;
	if ( nOnOff ){
		nLT   = pData->wOutlineCol[1];
		nRB   = pData->wOutlineCol[0];
	}
	else{
		nLT   = pData->wOutlineCol[0];
		nRB   = pData->wOutlineCol[1];
	}
	// 描画設定（縁）
	nLine = pData->wOutlineCol[2];
	
	if ( pData->nOutlineSize == 0 )    nLT = nRB = NOLINE;
	if ( pData->nOutline == 0 ) nLine = NOLINE;
	
	if( pData->wFlickerIndex > 0 ){
		if (pData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION && 
			pData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			if (pData->bFlickerIn == FLICKER_PARTS_HIDE) {
				return TRUE;
			}
		} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
			// 背景色を指定色にする
			wBack = IPSSGetFlickerColor(pHandle, pData->wFlickerIndex);
		}
	}
	
	IPSSGetMyFrame( pHandle, &rectFrame );
	
#if 0	/// 2007/05/01:以下処理すると、ﾏﾙﾁｺﾝﾃﾝﾂの後から描画する部品が表示されなくなる※要確認
	//@todo 6. 2007.04.30 [NSV700] コンテンツ機能不具合No.030　↓
	IPSSGetMyRect( pHandle, &rBounds );
	//@todo 6. 2007.04.30 [NSV700] コンテンツ機能不具合No.030　↑
	//	背景画を描画
	IPSSDispBack( pHandle, &rBounds, &rectFrame);
#endif
	// 背景、縁取り線、周辺枠描画
	IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, IPSS_RECT1,
		wBack, -1, pData->nOutlineSize, nLT, nRB, nLine );
	
	if ( pData->wDispType ) {
		// 画像描画
		if (pData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION && 
			pData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			TCHAR szFullPath[_MAX_PATH+1] = {0};
			if ( pData->pContents ) {
#ifdef _LINUX
				char cFullPath[MAX_PATH*2+1] = {0};
				/* 間接指定用ファイル名が登録されている。ｻｲｽﾞが0以外でﾌｧｲﾙ名が入ってる場合のみ実施 */
				/* /fr1パスつきのファイル名を作成する。MULTIBYTEファイル名で作成 */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->pContents,
					-1, cFullPath, sizeof(cFullPath), NULL, NULL);
				_stprintf( szFullPath, ("%s"),MakeFromPath1(cFullPath, 0) );
#else
				_stprintf(szFullPath, _T("%s\\%s"), IPSSGetProjectPath(pHandle), pData->pContents);
#endif
				RECT rContentsArea = pData->rContentsArea;
				rContentsArea.left -= pData->wHPos;
				rContentsArea.top -= pData->wVPos;
				
				// rContentsArea フレーム計算
				rContentsArea.left	+= rectFrame.left;
				rContentsArea.top	+= rectFrame.top;
				rContentsArea.right	+= rectFrame.left;
				rContentsArea.bottom += rectFrame.top;
				
				rect rClip = {0};
				RECT rClipArea = pData->rContentsArea;
				rClipArea.left += rectFrame.left;
				rClipArea.top += rectFrame.top;
				rClipArea.right += rectFrame.left;
				rClipArea.bottom += rectFrame.top;
				WORD wOption = pData->nFitImg ? 0 : IMG_DRAW_REALSIZE;
				
				BOOL bClip = IPSSStartClip( pHandle, agsGS, &rClipArea, &rClip );
				IPSSDispImageFile( pHandle, agsGS, szFullPath, &rContentsArea, wOption, 0, 0 );
				if( bClip ){ clip_rect( agsGS, &rClip ); }
			}
		}
	} else {
		if (pData->bFlickerIn != FLICKER_LABEL_HIDE) {
			PPANEL_CONTENTS_SPLIT    pPos;
			PANEL_CONTENTS_CAPTION	 Caption;
			RECT					 rCap;
			int                      j = 0;
			int						 nCurLang = 0;
			//フォントの初期値をセットする。
			memset(&Caption, 0, sizeof(PANEL_CONTENTS_CAPTION));
			Caption.nCaptionAttrH	= 1;			// 横位置 左
			Caption.nCaptionOfstH	= 0;			// 横オフセット無し
			Caption.nCaptionAttrV	= 0;			// 縦位置 中央
			Caption.nCaptionOfstV	= 0;			// 縦オフセット無し
			Caption.font.wIndex		= 1;			// Standard
			Caption.font.nFontPoint = (short)0x8101;// １×１
			Caption.font.wFontStyle = 0;			// 太字、斜体無し
			Caption.font.bFontColor = 0;			// フォント色 黒
			
			nCurLang = IPSSGetCurrentLanguage(pHandle);
			
			//フォント情報からコンテンツ番号に該当するフォント情報を取得する
			for (int i = 0; i < pData->wFontNum; i++) {			
				if (pData->ppnlCaption[i].wLang == pData->wContentsLang && 
					pData->ppnlCaption[i].wContents == pData->wContents) {
					Caption = pData->ppnlCaption[i];
					// nFontIndexがポップアップを表示させると変化する
					pData->nFontIndex = Caption.font.wIndex;
					break;
				}
			}
			if ( pData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
				pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
				Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pData->wFlickerIndex);
			}
			
			if (pData->pContents) {
				rCap = pData->rContentsArea;
				WORD wCapHeight = (WORD)((pData->rContentsArea.bottom - pData->rContentsArea.top) / pData->wStrLine);
				// POS移動
				switch(Caption.nCaptionAttrV) {		// 縦位置判断
				case 0:	//縦位置中央
					if (pData->wStrLineMax > pData->wStrLine) {
						WORD wHeight = (pData->rContentsSize.bottom-pData->rContentsArea.bottom)/2;
						if ( pData->nInitCap ) {
							// 初回のみ2行目が表示されてしまう。
							if( pData->wStrLineMax - pData->wStrLine == 1 ){
								pData->wVPos = 0;
							}else{
								pData->wVPos = (pData->wStrLineMax - pData->wStrLine)%2 ? 
									(pData->wStrLineMax - pData->wStrLine)/2+1 :
								(pData->wStrLineMax - pData->wStrLine)/2;
							}
							// pPos移動
							for (int k=0; k<pData->wVPos; k++) {
								pData->pStrPos = pData->pStrPos->pNext;	
							}
						}
					} else {
						WORD wHeight = (WORD)((pData->rContentsArea.bottom - pData->rContentsArea.top - pData->wStrLineMax*wCapHeight) / 2);
						rCap.top = pData->rContentsArea.top + wHeight;
					}
					break;
				case 1:	//縦位置上
					break;
				case 2:	//縦位置下
					if (pData->wStrLineMax > pData->wStrLine) {
						if ( pData->nInitCap ) {
							pData->wVPos = pData->wStrLineMax - pData->wStrLine;
							// pPos移動
							for (int k=0; k<pData->wVPos; k++) {
								pData->pStrPos = pData->pStrPos->pNext;	
							}
						}
					} else {
						rCap.top = pData->rContentsArea.bottom - pData->wStrLineMax*wCapHeight;
					}
					break;
				default:
					break;
				}
				
				switch(Caption.nCaptionAttrH) {	// 横位置判断
				case 0:		// 横位置中央
					if (pData->rContentsSize.right > pData->rContentsArea.right) {
						if (pData->nInitCap) {
							pData->wHPos = (WORD)((pData->rContentsSize.right - pData->rContentsArea.right)/2);
						}
					} else {
						pData->rContentsSize.right = pData->rContentsArea.right;
					}
					break;
				case 1:		// 横位置左
					break;
				case 2:		// 横位置右
					if (pData->rContentsSize.right > pData->rContentsArea.right) {
						if (pData->nInitCap) {
							pData->wHPos = (WORD)(pData->rContentsSize.right - pData->rContentsArea.right);
						}
					} else {
						pData->rContentsSize.right = pData->rContentsArea.right; 
					}
					break;
				default:
					break;
				}
				
				IPSS_CAPTION ipssCaption = {0};
				ipssCaption.font.bFontColor = Caption.font.bFontColor;
				ipssCaption.font.nFontPoint = Caption.font.nFontPoint;
				
				if( pData->nFontIndex >= sizeof( font_index ) / sizeof( font_index[0] ) ) {
					_stprintf(ipssCaption.font.szFontName, ("Standard"));
				} else {
					_stprintf(ipssCaption.font.szFontName, font_index[pData->nFontIndex].szFontName );
				}
				ipssCaption.font.wFontStyle = Caption.font.wFontStyle;
				ipssCaption.nCaptionAttrH = Caption.nCaptionAttrH;
				ipssCaption.nCaptionAttrV = Caption.nCaptionAttrV;
				ipssCaption.nCaptionOfstH = Caption.nCaptionOfstH;
				ipssCaption.nCaptionOfstV = Caption.nCaptionOfstV;
				
				LONG lTop = rCap.top;
				
				// 文字列描画
				for (pPos = pData->pStrPos,j = 0; pPos != NULL && j < pData->wStrLine; pPos = pPos->pNext, j++) {
					rCap.top = lTop + j * wCapHeight;
					rCap.bottom = rCap.top + wCapHeight;
					rCap.left = pData->rContentsArea.left - pData->wHPos;
					rCap.right = pData->rContentsArea.right;
					
					// フレーム計算
					rCap.left	+= rectFrame.left;
					rCap.top	+= rectFrame.top;
					rCap.right	+= rectFrame.left + 2;
					rCap.bottom	+= rectFrame.top;
#ifdef _LINUX
					rCap.bottom += 1;
#endif
					
					rect rClip = {0};
					RECT rClipCnt = pData->rContentsArea;
					rClipCnt.left	+= rectFrame.left;
					rClipCnt.top	+= rectFrame.top;
					rClipCnt.right	+= rectFrame.left;
					rClipCnt.bottom	+= rectFrame.top;
					BOOL bClip = IPSSStartClip( pHandle, agsGS, &rClipCnt, &rClip );
					//printf("CNTDraw 1.rClip(%d,%d)-(%d,%d) IPSSDrawCaptionEx rCap(%d,%d)-(%d,%d),nFontIndex=%d\n",rClip.Xmin,rClip.Ymin,rClip.Xmax,rClip.Ymax
					//,rCap.left,rCap.top,rCap.right,rCap.bottom,pData->nFontIndex);					
					// 文字列表示
					TCHAR szDisp[1024+1] = {0};
					short nFontIndex = pData->nFontIndex;			//  フォントインデックス
					_tcsncpy(szDisp, pPos->pPos, pPos->pEnd-pPos->pPos+1);
					// todo 1. 
					IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &rCap,
						(IPSS_CAPTION*)&ipssCaption,		// 文字属性
						szDisp, // 文字列
						&pData->nFontIndex, wBack );
					if( bClip ){ 
						clip_rect( agsGS, &rClip );
					}
				}
				pData->nInitCap = 0;
			}
		}
	}
//=========================================================
// [NSV3 Porting] <common changes regarding border issues>
//=========================================================
#ifndef _LINUX
	ri.bottom -= 1;
	ri.right -= 1;
#endif/*_LINUX*/
	// スクロールボタン、スクロールバー描画
	CNTDrawScroll( pHandle, wParam, lParam, pResult, &ri );
	
	//	フリッカ中ならフリッカ描画
	if ( (pData->bFlickerIn == FLICKER_NORMAL) && (pData->nBlink == 1) ) {	//  1:フリッカON
		CNTDrawFlicker( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);
	}
	
	return TRUE;
}


/**
* CNTDrawFlickerの説明\n
*   フリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
BOOL CNTDrawFlicker(
					void* pHandle,	//(i)部品ハンドル
					int wParam,		//(i)メッセージ番号
					void* lParam,	//(i)メッセージのパラメータ格納エリア
					void* pResult)	//(o)結果格納エリア
{
	AGSWINDOW_SYS					*agsGS = NULL;
	PPANEL_MULTICONTENTS_PARTS_RUN	pData = NULL;
	short							nBlink=0;
	RECT							rBounds, rFrame, rInside;
	int								nType = 0;
	int nFlickerType = 0;

	
	pData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );
	
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsNumrValid( &pData->numrCtrlDisp ) == 0 ||
		IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		return FALSE;
	}
	// フリッカータイミング指定の場合のチェック
	IPSSIsNumrData( &pData->numrFlicker, (LPVOID)&nBlink );
	if ( nBlink == 0 ){
		pData->nBlink = 0;
		pData->nChanged = 1;
		return FALSE;
	}
	
	int iRet = 1;
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			(LPTSTR)pData->szLibName,0);
	}
	if( iRet != 1 )	return FALSE;
	
	// フリッカ処理
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rFrame );
	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, &rBounds, &rInside, IPSS_RECT1,
		-1, -1, pData->nOutlineSize, -1, -1, pData->nOutline-1 );
	
	pData->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON) ? 1 : 0;
	nFlickerType = IPSSGetFlickerType( pHandle, pData->wFlickerIndex );

	switch( nFlickerType ) {
	case FLICKER_REVERSECOLOR:    //色を反転して表示
		FlickerReverseColor(pHandle,agsGS,&rBounds, &rInside, &rFrame, nType);
		break;
	case FLICKER_DISPLAYPARTS:		//表示/非表示でフリッカ
		FlickerDisplayParts(pHandle, lParam, pResult, agsGS, &rBounds, &rInside, &rFrame, nType);
		break;
	case FLICKER_SPECIFYCOLOR:    // 指定色でフリッカ
		FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rFrame );
		break;
	default:
		break;
	}
	// todo 1 
	if( ( nFlickerType != FLICKER_REVERSECOLOR &&
	( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
			pData->nOverlap = 1;
			PIPPI_DRAW_PARTS pidpDraw = ( IPPI_DRAW_PARTS* )lParam;
			IPSSDispAllPageRect( pHandle,  &rBounds, &rFrame, pidpDraw->lDispIndex );
			pData->nOverlap = 0;
	}
	pData->nChanged = 1;
	
	return TRUE;
}

/**
* CNTDrawScrollの説明\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @todo 1. 2007.04.26 [NSV700] コンテンツ機能不具合No.10
*								横スクロールバーが表示される。
*
*/

#define		BORDER_COLOR		7			// 外形枠の色（全般）
#define		BASE_COLOR			15			// 基本色（白色）
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		BLANK_PATTERN		-1			// 塗込みパーターン（全般）
#define		ARROW_COLOR			0			// 矢印の表示色
#define		FRAME_COLOR			2			// 枠縁の色(緑)
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
#define UpLeftCol		15
#define DownRightCol	0
#define BackCol1		254
#define BackCol2		7
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

BOOL CNTDrawScroll(
				   void* pHandle,	//(i)部品ハンドル
				   int wParam,		//(i)メッセージ番号
				   void* lParam,	//(i)メッセージのパラメータ格納エリア
				   void* pResult,	//(o)結果格納エリア
				   RECT* r)
{
	PPANEL_MULTICONTENTS_PARTS_RUN pMem = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS *agsGS = NULL;
	rect	rBar;							// スライドバーの外形
	rect	up, down;						// 上下矢印の外形
	RECT	rUp,rDown;
	RECT	rBounds;
	rect    rScroll;
	HWND	hWnd = NULL;
	PIPPI_DRAW_PARTS	pIppDraw;
	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	
	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	
	int nBorderColor = 0;				//境界線の色
	
	/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
	int nULColor   = UpLeftCol;
	int nLRColor   = DownRightCol;
	int nMainColor = BackCol2;
	int nEdgeColor = BackCol2;
	/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
	
	IPSSGetMyRect( pHandle, &rBounds );
	
	//１行スクロールボタンを描く
	if ( pMem->nVScroll ) {
		//@todo 1. 2007.04.26 [NSV700] コンテンツ機能不具合No.10↓
		if (pMem->wVScrollWidth > rBounds.right-rBounds.left) {
			pMem->wVScrollWidth = (WORD)(rBounds.right-rBounds.left);
		}
		//@todo 1. 2007.04.26 [NSV700] コンテンツ機能不具合No.10↑
		//枠を描く（誰かがクリップを開放してない！）
		set_rect(&rBar, (short)(r->right-pMem->wVScrollWidth), (short)r->top, (short)r->right, (short)r->bottom);
		
		draw_rect(agsGS, &rBar, -1, -1, -1, NOFILL, agsREP);
		memcpy(&rScroll,&rBar,sizeof(rect));
		
		if( pMem->nVScrollSingle ) {
			GetButtonRect(pHandle, up, rBar, UPARROW, 0);
			SetRect(&rUp, up.Xmin, up.Ymin, up.Xmax, up.Ymax);
			DrawArrowBox(pHandle, hWnd, agsGS, &rUp, UPARROW);
			GetButtonRect(pHandle, down, rBar, DOWNARROW, 0);
			SetRect(&rDown, down.Xmin, down.Ymin, down.Xmax, down.Ymax);
			DrawArrowBox(pHandle, hWnd, agsGS, &rDown, DOWNARROW);
			rScroll.Ymin = (short)rUp.bottom;
			rScroll.Ymax = (short)down.Ymin;
		}
		
		//指定行スクロールボタンを描く
		if( pMem->nVScrollMulti ) {
			GetButtonRect(pHandle, up, rBar, DOUBLEUPARROW, 0);
			SetRect(&rUp, up.Xmin, up.Ymin, up.Xmax, up.Ymax);
			DrawArrowBox(pHandle, hWnd, agsGS, &rUp, DOUBLEUPARROW);
			GetButtonRect(pHandle, down, rBar, DOUBLEDOWNARROW, 0);
			SetRect(&rDown, down.Xmin, down.Ymin, down.Xmax, down.Ymax);
			DrawArrowBox(pHandle, hWnd, agsGS, &rDown, DOUBLEDOWNARROW);
			rScroll.Ymin = up.Ymax;
			rScroll.Ymax = down.Ymin;
		}
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
		RECT rOut,rIn;
		rOut.left   = (short)rScroll.Xmin;
		rOut.top    = (short)rScroll.Ymin;
		rOut.right  = (short)rScroll.Xmax;
		rOut.bottom = (short)rScroll.Ymax;
		IPSSDrawBox(pHandle, hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, BackCol1, -1, 1, nLRColor, nULColor, -1);
		rScroll.Xmin += 1;
		rScroll.Xmax -= 1;
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
		int nLen = (short)(rScroll.Ymax -rScroll.Ymin);
		if(nLen >= 5  ) {
			memcpy(&rBar,&rScroll,sizeof(rect));
			int nScrollLen;
			if (pMem->wDispType) {
				if (pMem->nFitImg == 0) {
					if (pMem->pContents) {
						int nMaxImgLen = 0;
						nMaxImgLen = pMem->rContentsSize.bottom-pMem->rContentsSize.top;
						if (nMaxImgLen > pMem->rContentsArea.bottom-pMem->rContentsArea.top) {
							nScrollLen = (rScroll.Ymax-rScroll.Ymin)*(pMem->rContentsArea.bottom-pMem->rContentsArea.top)  / nMaxImgLen; 
							rBar.Ymin = rScroll.Ymin + (WORD)(nScrollLen * pMem->wVPos/(pMem->rContentsArea.bottom-pMem->rContentsArea.top));
							rBar.Ymax =rBar.Ymin + nScrollLen;
						}
					}
					
				}
			} else {	// 文字列
				if (pMem->wStrLineMax > pMem->wStrLine) {
					nScrollLen = ( rScroll.Ymax - rScroll.Ymin ) * ( pMem->wStrLine / pMem->wStrLineMax ); 
					rBar.Ymin = rScroll.Ymin + (WORD)nScrollLen*pMem->wVPos/pMem->wStrLine;
					rBar.Ymax =rBar.Ymin + nScrollLen;
				}
			}
			rOut.left = (short)rBar.Xmin;
			rOut.top = (short)rBar.Ymin+1;
			rOut.right = (short)rBar.Xmax;
			rOut.bottom = (short)rBar.Ymax;
			/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
			IPSSDrawBox(pHandle, hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, nMainColor, -1, 1, nULColor, nLRColor, -1);
			/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/	
		}
	}
	
	//枠を描く
	if (pMem->nHScroll) {
		//@todo 1. 2007.04.26 [NSV700] コンテンツ機能不具合No.10↓
		if (pMem->wHScrollHeight > rBounds.bottom-rBounds.top) {
			pMem->wHScrollHeight = (WORD)(rBounds.bottom - rBounds.top);
		}
		//@todo 1. 2007.04.26 [NSV700] コンテンツ機能不具合No.10↑
		
		if (pMem->nVScroll) {
			set_rect(&rBar, (short)r->left, (short)(r->bottom - pMem->wHScrollHeight), (short)(r->right - pMem->wVScrollWidth), (short)r->bottom);
		} else {
			set_rect(&rBar, (short)r->left, (short)(r->bottom - pMem->wHScrollHeight), (short)r->right, (short)r->bottom);			
		}
		draw_rect(agsGS, &rBar, -1, -1, -1, NOFILL, agsREP);
		memcpy(&rScroll,&rBar,sizeof(rect));
		
		if( pMem->nHScrollSingle ) {
			GetButtonRect(pHandle, up, rBar, UPARROW, 1);
			SetRect(&rUp, up.Xmin, up.Ymin, up.Xmax, up.Ymax);
			DrawHArrowBox(pHandle, hWnd, agsGS, &rUp, UPARROW);
			GetButtonRect(pHandle, down, rBar, DOWNARROW, 1);
			SetRect(&rDown, down.Xmin, down.Ymin, down.Xmax, down.Ymax);
			DrawHArrowBox(pHandle, hWnd, agsGS, &rDown, DOWNARROW);
			rScroll.Xmin = up.Xmax;
			rScroll.Xmax = down.Xmin;
		}
		
		//指定行スクロールボタンを描く
		if( pMem->nHScrollMulti ) {
			GetButtonRect(pHandle, up, rBar, DOUBLEUPARROW, 1);
			SetRect(&rUp, up.Xmin, up.Ymin, up.Xmax, up.Ymax);
			DrawHArrowBox(pHandle, hWnd, agsGS, &rUp, DOUBLEUPARROW);
			GetButtonRect(pHandle, down, rBar, DOUBLEDOWNARROW, 1);
			SetRect(&rDown, down.Xmin, down.Ymin, down.Xmax, down.Ymax);
			DrawHArrowBox(pHandle, hWnd, agsGS, &rDown, DOUBLEDOWNARROW);
			rScroll.Xmin = up.Xmax;
			rScroll.Xmax = down.Xmin;
		}
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
		RECT rOut,rIn;
		rOut.left   = (short)rScroll.Xmin;
		rOut.top    = (short)rScroll.Ymin;
		rOut.right  = (short)rScroll.Xmax;
		rOut.bottom = (short)rScroll.Ymax;
		IPSSDrawBox(pHandle, hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, BackCol1, -1, 1, nLRColor, nULColor, -1);
		rScroll.Ymin += 2;
		rScroll.Ymax -= 1;
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
		int nLen = (short)(rScroll.Xmax -rScroll.Xmin);
		if(nLen < 5  ) return FALSE;		// too small area
		memcpy(&rBar,&rScroll,sizeof(rect));
		int nScrollLen = 0;
		if (pMem->wDispType) {
			if (pMem->nFitImg == 0) {
				if (pMem->pContents) {
					int nMaxImgLen = 0;
					int nScrollLen = 0;
					nMaxImgLen = pMem->rContentsSize.right - pMem->rContentsSize.left;
					if (nMaxImgLen > pMem->rContentsArea.right - pMem->rContentsArea.left) {
						nScrollLen=(rScroll.Xmax-rScroll.Xmin)*(pMem->rContentsArea.right - pMem->rContentsArea.left)/nMaxImgLen;
						rBar.Xmin = rScroll.Xmin + (WORD)(nScrollLen*pMem->wHPos/(pMem->rContentsArea.right - pMem->rContentsArea.left));
						rBar.Xmax = rBar.Xmin + nScrollLen;
					}
				}
			}
		} else {
			if (pMem->nTurn == 0) {		// 折り返し表示無
				int nMaxStrLen = 0;
				if (pMem->pContents) {
					nMaxStrLen = pMem->rContentsSize.right - pMem->rContentsSize.left;
					if (nMaxStrLen > pMem->rContentsArea.right - pMem->rContentsArea.left) {
						nScrollLen=(rScroll.Xmax-rScroll.Xmin)*(pMem->rContentsArea.right - pMem->rContentsArea.left)/nMaxStrLen;
						rBar.Xmin = rScroll.Xmin + (WORD)(nScrollLen*pMem->wHPos/(pMem->rContentsArea.right - pMem->rContentsArea.left));
						rBar.Xmax = rBar.Xmin + nScrollLen;
					}
				}
			}
		}
		rOut.left = (short)rBar.Xmin+1;
		rOut.top = (short)rBar.Ymin;
		rOut.right = (short)rBar.Xmax;
		rOut.bottom = (short)rBar.Ymax;
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
		IPSSDrawBox(pHandle, hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, nMainColor, -1, 1, nULColor, nLRColor, -1);
		/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////////
/**
* 部品の反転色フリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
void FlickerReverseColor(
						 void* pHandle,	//(i)部品ハンドル	
						 AGSWINDOW_SYS *agsGS,
						 RECT* rBounds,
						 RECT* rIn,
						 RECT* rectFrame,
						 int nType)
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;
	nMsgTypeOrg = IPSSGetFlickerMessageType( pHandle );   
	nMsgType = nMsgTypeOrg | 0x80000000;
	//メッセージタイプの設定
	IPSSSetFlickerMessageType( pHandle, nMsgType );
	
	// 指定したタイプの標準のフリッカ
	IPSSDispFlicker(pHandle,agsGS,rBounds, rIn, rectFrame,nType,partsData->wFlickerIndex);
	
	//メッセージタイプの設定
	IPSSSetFlickerMessageType( pHandle, nMsgTypeOrg );
}


///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を指定の色でフリッカする処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
void FlickerSpecifyColor(
						 void* pHandle,	//(i)部品ハンドル
						 void* lParam,	//(i)メッセージのパラメータ格納エリア
						 void* pResult,
						 AGSWINDOW_SYS *agsGS,
						 RECT* rectFrame)
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	
	if ( partsData->nBlink == 1 ) {
		if ( IPSSGetBackColorPartsFlag(pHandle, partsData->wFlickerIndex) &&
			IPSSGetLabelColorPartsFlag( pHandle, partsData->wFlickerIndex )) {
			partsData->bFlickerIn = FLICKER_BOTHCOLOR_SPECIFICATION;
		} else if ( IPSSGetBackColorPartsFlag(pHandle, partsData->wFlickerIndex ) ) {
			partsData->bFlickerIn = FLICKER_PARTSCOLOR_SPECIFICATION;
		} else if ( IPSSGetLabelColorPartsFlag( pHandle, partsData->wFlickerIndex ) ) {
			partsData->bFlickerIn = FLICKER_LABELCOLOR_SPECIFICATION;
		} else {
			return;
		}
		
		push_graphics(agsGS);
		IPSSDispClip(pHandle,agsGS,rectFrame);
		CNTDrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
		partsData->bFlickerIn = FLICKER_NORMAL;
		pop_graphics( agsGS );
		return;
	}	
	partsData->nChanged = 1;
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	CNTDrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
	pop_graphics( agsGS );
}

///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を表示/非表示させるフリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   void* lParam \n
*                      I : メッセージのパラメータ格納エリア \n
* @param   void* pResult \n
*                      I :  \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return	なし \n
* @note.	2007.01.24 [NSV700] 新規作成 \n
* @todo1.	2007.12.03 [NSV700E] 表示・非表示フリッカを重ねて配置した部品に設定するとロックしたように見える。\n
*/
void FlickerDisplayParts(
						 void* pHandle,	//(i)部品ハンドル
						 void* lParam,	//(i)メッセージのパラメータ格納エリア
						 void* pResult,
						 AGSWINDOW_SYS *agsGS,
						 RECT* rBounds,
						 RECT* rIn,
						 RECT* rectFrame,
						 int nType)
{
	PPANEL_MULTICONTENTS_PARTS_RUN partsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);
	
	if ( partsData->nBlink == 1 ) {		
		if ( IPSSGetDispType(pHandle, partsData->wFlickerIndex) == 0) {//部品非表示
			IPSSGetMyRect( pHandle, rBounds );
			IPSSGetMyFrame( pHandle, rectFrame );
			push_graphics(agsGS);
			IPSSDispBack( pHandle, rBounds, rectFrame);
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  rBounds, rectFrame, 0);
			partsData->nOverlap = 0;
			pop_graphics( agsGS );
			
			// todo 1. フリッカ描画は完了しているのでここでパラメータをリセットしておかないと、
			// 再帰呼び出しで無限ループに陥る。
			// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
			// partsData->nBlink = 0;
			
		} else {	//銘板非表示
			push_graphics(agsGS);
			partsData->bFlickerIn = FLICKER_LABEL_HIDE;
			partsData->nChanged = 1;
			CNTDrawChange( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
			partsData->bFlickerIn = FLICKER_NORMAL;
			pop_graphics( agsGS );
		}
		
		return;
	}
	
	partsData->nChanged = 1;
	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	CNTDrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
	pop_graphics( agsGS );
}

//スクロールバー中のボタン描画(Ver1より流用)
static void DrawArrowBox(void* pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ
	RECT rDummy;
	
	box.Xmin = (short)rBox->left;
	box.Ymin = (short)rBox->top;
	box.Xmax = (short)rBox->right;
	box.Ymax = (short)rBox->bottom;
	
	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅
	
	IPSSDrawBox(pHandle, hWnd, agsGS, rBox, &rDummy, IPSS_RECT1, BackCol2, -1, 1, 
		UpLeftCol, DownRightCol, BackCol2);
	
	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	xyArrow.bounds	= box;								// 矢印の輪郭
	switch(isUp){
	case UPARROW:
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymin + wHeight / 3-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymax - wHeight / 3-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymax - wHeight / 3-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymin + wHeight / 3-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOWNARROW:
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymax - wHeight / 3-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymin + wHeight / 3-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymin + wHeight / 3-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymax - wHeight / 3-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEUPARROW:
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymin + wHeight / 4-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymin + wHeight / 2-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymin + wHeight / 2-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymin + wHeight / 4-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymin + wHeight / 2-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymax - wHeight / 4-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymax - wHeight / 4-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymin + wHeight / 2-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEDOWNARROW:
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymax - wHeight / 4-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymin + wHeight / 2-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymin + wHeight / 2-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymax - wHeight / 4-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		
		xyPoints[0].X = box.Xmin + wWidth / 2;
		xyPoints[0].Y = box.Ymin + wHeight / 2-1;
		xyPoints[1].X = box.Xmin + wWidth / 4;
		xyPoints[1].Y = box.Ymin + wHeight / 4-1;
		xyPoints[2].X = box.Xmax - wWidth / 4 - 1;
		xyPoints[2].Y = box.Ymin + wHeight / 4-1;
		xyPoints[3].X = box.Xmin + wWidth / 2;
		xyPoints[3].Y = box.Ymin + wHeight / 2-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	}
	return;
}
//スクロールバー中のボタン描画(Ver1より流用)
static void DrawHArrowBox(void* pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *rBox, BYTE isUp)
{
	rect box;
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ
	RECT rDummy;
	
	box.Xmin = (short)rBox->left;
	box.Ymin = (short)rBox->top;
	box.Xmax = (short)rBox->right;
	box.Ymax = (short)rBox->bottom;
	
	WORD wHeight = box.Ymax - box.Ymin;	//矩形の高さ
	WORD wWidth = box.Xmax - box.Xmin;	//矩形の幅
	IPSSDrawBox(pHandle, hWnd, agsGS, rBox, &rDummy, IPSS_RECT1, BackCol2, -1, 1, 
		UpLeftCol, DownRightCol, BackCol2);
	
	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	xyArrow.bounds	= box;								// 矢印の輪郭
	switch(isUp){
	case UPARROW:
		xyPoints[0].X = box.Xmin + wWidth / 3-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmax - wWidth / 3-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmax - wWidth / 3-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmin + wWidth / 3-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOWNARROW:
		xyPoints[0].X = box.Xmax - wWidth / 3-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmin + wWidth / 3-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmin + wWidth / 3-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmax - wWidth / 3-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEUPARROW:
		xyPoints[0].X = box.Xmin + wWidth / 4-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmin + wWidth / 2-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmin + wWidth / 2-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmin + wWidth / 4-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box.Xmin + wWidth / 2-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmax - wWidth / 4-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmax - wWidth / 4-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmin + wWidth / 2-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEDOWNARROW:
		xyPoints[0].X = box.Xmax - wWidth / 4-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmin + wWidth / 2-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmin + wWidth / 2-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmax - wWidth / 4-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		
		xyPoints[0].X = box.Xmin + wWidth / 2-1;
		xyPoints[0].Y = box.Ymin + wHeight / 2;
		xyPoints[1].X = box.Xmin + wWidth / 4-1;
		xyPoints[1].Y = box.Ymin + wHeight / 4;
		xyPoints[2].X = box.Xmin + wWidth / 4-1;
		xyPoints[2].Y = box.Ymax - wHeight / 4 - 1;
		xyPoints[3].X = box.Xmin + wWidth / 2-1;
		xyPoints[3].Y = box.Ymin + wHeight / 2;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	}
	return;
}

/**
* CNTDrawCheckBack \n
* 背景透過か確認する \n
*
* @param void*							pHandle \n
*											I : 部品ハンドル \n
* @param PPANEL_MULTICONTENTS_PARTS_RUN	pData \n
*											I : 部品情報 \n
*
* @return	TRUE  : 有り \n
*			FALSE : 無し \n
*
* @see	CNTDrawChange \n
*/
BOOL CNTDrawCheckBack( void* pHandle, PPANEL_MULTICONTENTS_PARTS_RUN pData )
{	
	BOOL bRet=FALSE;
	// 描画設定（背景色)
	for (int i = 0; i < pData->wBackColorNum; i++) {
		if (pData->wContents == pData->ppnlBackColor[i].wContents) {
			if (!pData->ppnlBackColor[i].nFill) {
				bRet = TRUE;
			}
			break;
		}
	}
	return bRet;
}

/**
* CNTRect2GenRectの説明 \n
* Genifa用矩形構造体をWindows用矩形構造体に変換する \n
* @param RECT*	r2 \n
*			I : Windows用矩形構造体 \n  
* @param rect*	r1 \n
*			O : Genifa用矩形構造体 \n
* @return NONE \n
*/
void CNTRect2GenRect( RECT *r2, rect *r1 )
{
	r1->Xmin	= ( short )r2->left;
	r1->Xmax	= ( short )r2->right;
	r1->Ymin	= ( short )r2->top;
	r1->Ymax	= ( short )r2->bottom;
}
