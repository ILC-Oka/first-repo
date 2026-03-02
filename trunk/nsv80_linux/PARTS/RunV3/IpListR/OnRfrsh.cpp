// @(h) OnRefresh.cpp

/*KIMURA 2000/10/12 行がくっついてしまう*/

#include "partscommoninclude.h"
#include "ListStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL DrawParts(void*,int,void*,void*);
static BOOL FlickerParts(void*,int,void*,void*);
static void DispParts( void*,int,void*,void* );

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
#define UpLeftCol		15
#define DownRightCol	0
#define BackCol1		254
#define BackCol2		7
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

#ifdef _LINUX
BOOL LST_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void*	pHandle,	//(i)部品ハンドル
	int		wParam,		//(i)メッセージ番号
	void*	lParam,		//(i)メッセージのパラメータ格納エリア
	void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
		case IPPI_REFRESH_CHANGED:
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawParts( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
			break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   リスト部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see LST_IPPIOnRefresh()
*
*/
static BOOL DrawParts(
	void*	pHandle,	//(i)部品ハンドル
	int		wParam,		//(i)メッセージ番号
	void*	lParam,		//(i)メッセージのパラメータ格納エリア
	void*	pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	BOOL bFlag = 0;
	short nChanged;
	RECT rBounds,rectFrame;
	rect rClip;
	BOOL bClipChanged = FALSE;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 
	
#ifdef _LINUX
	BOOL bLocked = FALSE;
#endif
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	nChanged = pMem->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}
	
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return 0;

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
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
			//	重なっている部分を再描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pMem->nDispAll = 1;						//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	int iRet1 = 1;
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		iRet1 = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pMem->szLibName,wParam);// Y.Tsuji 95対応
	}

	if( iRet1 == 1 ){
		// 00.10.13 K.Konomi ここで塗りつぶし無しの処理をする
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSGetMyFrame ( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 2000.2.12 Bugfix
			if ( pMem->nDraw == 0 ){
#ifdef _LINUX		// 00.10.13 K.Konomi 背景無しの時はここでロックする
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
				bLocked = TRUE;
#endif
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				pMem->nOverlap = 2;
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
				pMem->nOverlap = 0;
				if(rectFrame.left || rectFrame.right || rectFrame.top || rectFrame.bottom){
					IPSSDispClip(pHandle,agsGS,&rectFrame);		// 00.10.28 K.Konomi Frame内では再度クリップ
				}
			}
		} else {
			rClip = agsGS->agsUser.cliprect;
		}
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		// OFFスクリーン設定 2000.07.09
		// 00.10.13 K.Konomi 背景塗りつぶし無しも考慮してロック
		if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside &&
			 pMem->nDispAll==0 ){
			/* 内側のみロックする */
			RECT rInside;
			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					NULL, &((IPPI_DRAW_PARTS*)lParam)->r,
				    &rInside, IPSS_RECT1, 0,	0,
					pMem->nFrameSize, 0, 0, 0);

			GsLockDctx( agsGS, 1, rInside.left, rInside.top,
					rInside.right-rInside.left,
					rInside.bottom-rInside.top );
			bLocked = TRUE;
		} else {
			/* 全体をロックする */
			if ( pMem->nDraw || (pMem->nDraw==0 && wParam==IPPI_REFRESH_OVERLAP) ){
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
				bLocked = TRUE;
			}
		}
#endif
		DispParts( pHandle, wParam, lParam, pResult );
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(bLocked)
			GsUnlockDctx( agsGS );
#endif

		//2001/07/27 t.baba 追加 (アドレス表示改善) start
 		if(IPSSGetCaptionMode(pHandle)){			//アドレス表示モードの判定

			TCHAR szWork[SZ_ADD_STRING];				//文字列取得用
 			_TCHAR szString[(STRING_MAX_CHAR+1)*2];		//アドレス表示用
			short lang;									//銘板番号
	  
	  		lang = IPSSGetCurrentLanguage(pHandle);		//現在の銘板番号を取得
			if( IPSSIsWordAddressNum( (ADDRESS_NUM*)&pMem->pCaption[lang].addressList ) ){	//リストをローカルに持つ場合
				*szString = _T('\0');												//szStringの初期化
				IPSSChangeDeviceString(pHandle,(ADDRESS_NUM*)&pMem->pCaption[lang].addressList,szWork,sizeof(szWork));		//アドレスをszWorkに格納
																												 //アドレス文字列のサイズ情報引数を追加 2008.01.28
				_tcscat(szString,szWork);							//szStringとszWorkを連結
				_stprintf(szWork,("(A)"));						//szWorkに"(A)"を上書き
				_tcscat(szString,szWork);							//szStringとszWorkを連結
			}else if( pMem->pCaption[lang].addressList.nType == TYPE_FILE ){	//リストをファイルに持つ場合
				*szString = _T('\0');								//szStringの初期化
				_tcscpy(szString,pMem->pCaption[lang].addressList.data.szFile);
				_stprintf(szWork,("(F)"));						//szWorkに"(F)"を上書き
				_tcscat(szString,szWork);							//szStringとszWorkを連結
			}

			#ifdef _LINUX
				GsUnlockDctx( agsGS );				/*アドレス表示のため描画制限をはずす*/
			#endif

 				IPSSDrawAddress( ((IPPI_DRAW_PARTS*)lParam)->hWnd,	//	ウィンドウハンドル
 								 agsGS,								//	GENIFA描画ハンドル
					 			&rBounds,							//	描画矩形
					 			szString);							//	アドレス文字列
		}
		//2001/07/27 t.baba 追加end

		if( wParam == IPPI_REFRESH_CHANGED ){
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
			pMem->nOverlap = 0;
		}
		if(pMem->nBlink ){
			FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
		}
		if(bClipChanged){
			clip_rect(agsGS,&rClip);// 2000.2.16 Bugfix
		}
	}
	pMem->nDisp = 0;				//	表示中

	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pMem->nDispAll = 0;
	}
#ifdef _LINUX
	// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
	if(pMem->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
		pMem->nChanged = 1;
		pMem->nDispAll = 1;
	}
#endif
	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   リスト部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	LST_IPPIOnRefresh
*/
static BOOL FlickerParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;
	PRUNPARTSSTRUCT pMem;
	RECT rBounds, rectFrame, rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;

	pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		return TRUE;
	}

	/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
	if( IPSSGetFlickerType( pHandle, pMem->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
		return TRUE;
	}

	int iRet = 1;
	if(pMem->szLibName[0]){
// Y.Tsuji 95対応 >>
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			(LPTSTR)pMem->szLibName,0);
// << Y.Tsuji 95対応
	}
	if( iRet != 1 )return TRUE; 

	ASSERT(lParam != NULL);

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							pMem->nFrameSize, -1, -1, pMem->nEdge-1);

	if( pMem->nBlink == 0 && wParam == IPPI_REFRESH_FLICKER_ON ){
		pMem->nBlink = 1;
		IPSSDispFlicker(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType,pMem->wFlickerIndex); // フリッカタイプ
	}
	else if( pMem->nBlink == 1 && wParam == IPPI_REFRESH_FLICKER_OFF ){
		pMem->nBlink = 0;
		IPSSDispFlicker(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType,pMem->wFlickerIndex); // フリッカタイプ
	}
	return TRUE;
}


#define		BORDER_COLOR		7			// 外形枠の色（全般）
#define		BASE_COLOR			15			// 基本色（白色）
#define		FILL_PATTERN		0			// 塗込みパーターン（全般）
#define		BLANK_PATTERN		-1			// 塗込みパーターン（全般）
#define		ARROW_COLOR			0			// 矢印の表示色
#define		FRAME_COLOR			2			// 枠縁の色(緑)
static void DrawArrowBox(void *pHandle, HWND hWnd, rect *box, BYTE isUp, short nMainColor, short nULColor, short nLRColor, short nEdgeColor);

//スクロールバーを描画する
static void DrawScrollBar(void *pHandle, HWND hWnd, RECT *r, short nMainColor, short nULColor, short nLRColor, short nEdgeColor,short nTop)
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS *agsGS = NULL;
	rect	rBar;							// スライドバーの外形
	rect	up, down;						// 上下矢印の外形
	rect    rScroll;

	IPSSGenifaGetAgs( pHandle, &agsGS ); 

	short nBorderColor = BORDER_COLOR;		//境界線の色
	if(nMainColor == BORDER_COLOR)
		nBorderColor = 0;					//黒

/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
	nULColor   = UpLeftCol;
	nLRColor   = DownRightCol;
	nMainColor = BackCol2;
	nEdgeColor = BackCol2;
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/

	//枠を描く（誰かがクリップを開放してない！）
	set_rect(&rBar, (short)r->left, (short)r->top, (short)r->right, (short)r->bottom);
	draw_rect(agsGS, &rBar, -1, -1, -1, NOFILL, agsREP);

	memcpy(&rScroll,&rBar,sizeof(rect));
	//１行スクロールボタンを描く
	if( pMem->nOneLineScroll ) {
		GetButtonRect(pHandle, up, rBar, UPARROW);
		DrawArrowBox(pHandle, hWnd, &up, UPARROW, nMainColor, nULColor, nLRColor,nEdgeColor);
		GetButtonRect(pHandle, down, rBar, DOWNARROW);
		DrawArrowBox(pHandle, hWnd, &down, DOWNARROW, nMainColor, nULColor, nLRColor,nEdgeColor);
		rScroll.Ymin = up.Ymax;
		rScroll.Ymax = down.Ymin;
	}

	//指定行スクロールボタンを描く
	if( pMem->nMultiLineScroll ) {
		GetButtonRect(pHandle, up, rBar, DOUBLEUPARROW);
		DrawArrowBox(pHandle, hWnd, &up, DOUBLEUPARROW, nMainColor, nULColor, nLRColor,nEdgeColor);
		GetButtonRect(pHandle, down, rBar, DOUBLEDOWNARROW);
		DrawArrowBox(pHandle, hWnd, &down, DOUBLEDOWNARROW, nMainColor, nULColor, nLRColor,nEdgeColor);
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
	rScroll.Xmin += 2;
	rScroll.Xmax -= 1;
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
	int nLen = (short)(rScroll.Ymax -rScroll.Ymin);
	if(nLen < 5 || pMem->wMaxLines==0  || nTop < 0 || nTop >=pMem->wMaxLines ) return;		// too small area or no data or illegal top
	memcpy(&rBar,&rScroll,sizeof(rect));
	if(pMem->wMaxLines <= pMem->nListDispLines){
		;
	} else {
		rBar.Ymin += (short)((long)(nLen*nTop)/(long)pMem->wMaxLines);
		if(nTop+pMem->nListDispLines < pMem->wMaxLines){
			rBar.Ymax -= (short)((long)(nLen*(pMem->wMaxLines-nTop-pMem->nListDispLines))/(long)pMem->wMaxLines);
		}
	}
	rOut.left = (short)rBar.Xmin;
	rOut.top = (short)rBar.Ymin;
	rOut.right = (short)rBar.Xmax;
	rOut.bottom = (short)rBar.Ymax;
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↓*/
	IPSSDrawBox(pHandle, hWnd, agsGS, &rOut, &rIn, IPSS_RECT1, nMainColor, -1, 1, nULColor, nLRColor, -1);
/* スクロールバーの表示色を各部品で統一する 2000.12.15 ↑*/
}	

//ボタンの矩形座標をセット
void GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind )
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	//縦サイズを計算
	WORD wHeight = pMem->nButtonHeight;
	if( pMem->nOneLineScroll && pMem->nMultiLineScroll ) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nButtonHeight * 4)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 4;
	} else if(pMem->nOneLineScroll || pMem->nMultiLineScroll) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nButtonHeight * 2)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 2;
	}

	switch(nKind) {
	case DOUBLEUPARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymin + wHeight, rBar.Xmax, rBar.Ymin + wHeight * 2 - 1);
			break;
		}
		//Control through
	case UPARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmax, rBar.Ymin + wHeight - 1);
		break;
	case DOUBLEDOWNARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight * 2 + 1, rBar.Xmax, rBar.Ymax - wHeight);
			break;
		}
		//Control through
	case DOWNARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight + 1, rBar.Xmax, rBar.Ymax);
		break;
	}
}

//スクロールバー中のボタン描画(Ver1より流用)
static void DrawArrowBox(void *pHandle, HWND hWnd, rect *box, BYTE isUp,  short nMainColor, short nULColor, short nLRColor, short nEdgeColor)
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS *agsGS = NULL;

	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ
	WORD wHeight = box->Ymax - box->Ymin + 1;	//矩形の高さ
	WORD wWidth = box->Xmax - box->Xmin + 1;	//矩形の幅
	short nBorderColor = BORDER_COLOR;			//境界線の色

	if( nMainColor == BORDER_COLOR )
		nBorderColor = 0;						//黒

	//矩形は部品とほぼ同じ
	RECT rBox;
	RECT rDummy;
	SetRect(&rBox, box->Xmin, box->Ymin, box->Xmax, box->Ymax);
	short nFillColor = -1;
	short nLTColor = -1;
	short nRBColor = -1;
	short nOutlineColor = -1;
/* NS_V11-115 背景透明の時にスクロールボタンの背景も表示されない 2001.06.11 T.Shimizu */
/*            設定に影響なく周辺枠、縁どりの表示も行う 2001.06.12 */
#ifdef _LINUX
	nFillColor = nMainColor;
	nLTColor = nULColor;
	nRBColor = nLRColor;
	nOutlineColor = nEdgeColor;
#else
	if(pMem->nDraw) {
		nFillColor = nMainColor;
	}
	if(pMem->nFrameSize > 0) {
		nLTColor = nULColor;
		nRBColor = nLRColor;
	}
	if(pMem->nEdge ) {
		nOutlineColor = nEdgeColor;
	}
#endif /* OS9000 */
/* NS_V11-115 背景透明の時にスクロールボタンの背景も表示されない 2001.06.11 T.Shimizu */
	IPSSDrawBox(pHandle, hWnd, agsGS, &rBox, &rDummy, IPSS_RECT1, nFillColor, -1, 1, nLTColor, nRBColor, nOutlineColor);

	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	xyArrow.bounds	= *box;								// 矢印の輪郭
	switch(isUp){
		case UPARROW:
			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymin + wHeight / 3-1;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymax - wHeight / 3;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymax - wHeight / 3;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymin + wHeight / 3-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOWNARROW:
			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymax - wHeight / 3;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymin + wHeight / 3-1;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymin + wHeight / 3-1;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymax - wHeight / 3;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEUPARROW:
			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymin + wHeight / 4-1;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymin + wHeight / 2-1;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymin + wHeight / 2-1;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymin + wHeight / 4-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymin + wHeight / 2-1;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymax - wHeight / 4;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymax - wHeight / 4;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		case DOUBLEDOWNARROW:
			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymax - wHeight / 4;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymin + wHeight / 2-1;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymin + wHeight / 2-1;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymax - wHeight / 4;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

			xyPoints[0].X = box->Xmin + wWidth / 2;
			xyPoints[0].Y = box->Ymin + wHeight / 2-1;
			xyPoints[1].X = box->Xmin + wWidth / 4;
			xyPoints[1].Y = box->Ymin + wHeight / 4-1;
			xyPoints[2].X = box->Xmax - wWidth / 4;
			xyPoints[2].Y = box->Ymin + wHeight / 4-1;
			xyPoints[3].X = box->Xmin + wWidth / 2;
			xyPoints[3].Y = box->Ymin + wHeight / 2-1;
			draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
			break;
		
	}
	return;
}

/**
* 部品の表示を行う関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	int		wParam \n
*			I:メッセージ番号 \n
* @param	void*	lParam \n
*			I:メッセージのパラメータ格納エリア \n
* @param	void*	pResult \n
*			O:結果格納エリア \n
* @return	NONE \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
static void DispParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS *agsGS = NULL;

	IPSSGenifaGetAgs( pHandle, &agsGS );
	short nMainColor, nULColor, nLRColor;
	RECT rInside,rLine,rDummy;
	IPSS_CAPTION pCaption;
	/*todo 2. 20090602 >>*/
	_TCHAR szString[(STRING_MAX_CHAR+1)*UNIT_SIZE_OF_UTF8] = {0};	// UTF8の場合、1文字3byteの場合があるので、単位を3とする。
	/*todo 2. 20090602 <<*/
	short lang;
	short nLineHeight,nLines,i,nTop,nSelect,nEdgeColor;

	if( pMem->nDraw == 0 ){
		nMainColor = -1;
	} else {
		if( pMem->nIndirectColor )
			nMainColor = (WORD)(IPSSIsNumrDouble( &pMem->numrBkColor));
		else
			nMainColor = pMem->bBkColor;
	}

	if( pMem->nState == 1 ){
		nULColor = pMem->bLowerRightColor;
		nLRColor = pMem->bUpperLeftColor;
	}else if( pMem->nState == 0 ){
		nULColor = pMem->bUpperLeftColor;
		nLRColor = pMem->bLowerRightColor;
	}

	if( !pMem->nEdge )
		nEdgeColor = -1;
	else
		nEdgeColor = pMem->bEdgeColor;

	ASSERT(lParam != NULL);

	/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside &&
		pMem->nDispAll == 0){		 // 00.12.5 K.Konomi 条件追加
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
					&rInside, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY), nMainColor,	-1,
					pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
	} else {
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
					&rInside, IPSS_RECT1, nMainColor,	-1,
					pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
	}
	RECT rBar;
	rBar.left = rInside.right - pMem->nBarWidth;
	rBar.right = rInside.right;
	rBar.top = rInside.top;
	rBar.bottom = rInside.bottom;

	lang = IPSSGetCurrentLanguage( pHandle );

	pCaption.nCaptionAttrH = pMem->pCaption[lang].nCaptionAttrH;
	pCaption.nCaptionOfstH = pMem->pCaption[lang].nCaptionOfstH;
	pCaption.nCaptionAttrV = pMem->pCaption[lang].nCaptionAttrV;
	pCaption.nCaptionOfstV = pMem->pCaption[lang].nCaptionOfstV;
	memcpy( &pCaption.font, &pMem->pCaption[lang].font, sizeof(IPSS_FONT));

	IPSSIsNumrData( &pMem->numrTop, (void*)&nTop );	

// 2004-04-27	$SWのBCD／バイナリ対応
	short sRet;
	sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &nTop);
	if(sRet == 0){
		return;
	}

	IPSSIsNumrData( &pMem->numrSel, (void*)&nSelect );

// 2004-04-27	$SWのBCD／バイナリ対応
	sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &nSelect);
	if(sRet == 0){
		return;
	}
	/*todo 2. 20090602 >>*/
	/*文字の高さを取得するため、文字を設定して関数に渡す*/
	/*高さは変化しないが、横幅の大きい文字を渡す*/
	szString[0] = '3';
	/*todo 2. 20090602 <<*/
	// todo 1.
	nLineHeight = (short)(IPSSGetFontHeight( pHandle, &pCaption, szString )*1.2);
	TRACE1(("Font Height = %d (lang=%d)\n", nLineHeight, lang));
	pMem->nListDispLines = nLines = (short)((rInside.bottom - rInside.top)/nLineHeight);

	if( pMem->nDispScroll )
		DrawScrollBar( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, &rBar, nMainColor, nULColor, nLRColor, pMem->bEdgeColor,nTop);

	if( nTop < 0 )
		return;

	int	nUnicode=PARTS_GET_CHARCODE_TYPE(pMem);
	for( i = 0; i < nLines; i++ ){
		if( nTop + i >= pMem->wMaxLines )
			break;
			
		rLine.left = rInside.left;
		rLine.right = rInside.right - pMem->nBarWidth*pMem->nDispScroll;
		rLine.top = rInside.top + i * nLineHeight;
		rLine.bottom = rInside.top + (i + 1) * nLineHeight - 1;
		if( (nTop + i == nSelect) && pMem->nDispBar )
			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rLine,
							&rDummy, IPSS_RECT1, pMem->bColor,	-1,
							0, nULColor, nLRColor, -1);
			
		memset(szString, 0x00, sizeof(szString));
		if(IPSSGetCaptionMode(pHandle)){
#ifdef _LINUX /* V200-83 アドレス表示変更により不要 2001.10.11 T.Shimizu↓ */
			;	/* 処理無し */
#else
			TCHAR szWork[SZ_ADD_STRING];							//文字列取得用
			if( pMem->pCaption[lang].addressList.nType == TYPE_CW ){
#ifdef _LINUX
				*szString = '\0';
				IPSSChangeDeviceString(pHandle,(ADDRESS_NUM*)&pMem->pCaption[lang].addressList,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
				_tcscat(szString,szWork);
				_stprintf(szWork,"(A)");
				_tcscat(szString,szWork);		  			   
			}else if( pMem->pCaption[lang].addressList.nType == TYPE_FILE ){
				_stprintf(szString,"%s(F)",pMem->pCaption[lang].addressList.data.szFile);
#else
				_tcscpy(szString,_T(""));
				IPSSChangeDeviceString(pHandle,(ADDRESS_NUM*)&pMem->pCaption[lang].addressList,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
				_tcscat(szString,szWork);
				_tcscat(szString,_T("(A)"));
			}else if( pMem->pCaption[lang].addressList.nType == TYPE_FILE ){
				_stprintf(szString,_T("%s(F)"),pMem->pCaption[lang].addressList.data.szFile);
#endif
			}
			pCaption.nCaptionAttrH = 1;		//  銘板の位置 左端 
#endif /* V200-83 アドレス表示変更により不要 2001.10.11 T.Shimizu↑ */
		}
// Y.Tsuji 95対応 >>
#ifdef _UNICODE
		else if( PARTS_CHARCODE_MULTIBYTE == nUnicode )
/*KIMURA 2000/10/12 行がくっついてしまう start*/
/*			MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , (char*)&pMem->pbListBuf[pMem->wMaxLen*(nTop+i)], pMem->wMaxLen, (WCHAR *)szString, STRING_MAX_CHAR+1 );*/
		{	// マルチバイト
			/* 終端にNULLを付けてから変換する */
			char szTmp[STRING_MAX_CHAR+1] = {0x00};
			memcpy( szTmp, (char*)&pMem->pbListBuf[pMem->wMaxLen*(nTop+i)], pMem->wMaxLen );
			szTmp[pMem->wMaxLen] = 0;
			MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , szTmp, pMem->wMaxLen, (WCHAR *)szString, STRING_MAX_CHAR );	// ごみデータがある場合等、部品に設定されている文字数以上を表示しないように、ここでの変換は文字数で限定する。
		}
/*KIMURA 2000/10/12 行がくっついてしまう end*/
		else if( PARTS_CHARCODE_UTF8 == nUnicode )
		{	// UTF8
			char szTmp[(STRING_MAX_CHAR+1)*UNIT_SIZE_OF_UTF8];
			memcpy( szTmp, (char*)&pMem->pbListBuf[pMem->wMaxLen*(nTop+i)*UNIT_SIZE_OF_UTF8], pMem->wMaxLen*UNIT_SIZE_OF_UTF8 );	//UTF8の場合、1文字3byteの場合があるので、単位を3とする。
			MultiByteToWideChar( CP_UTF8 , 0 , szTmp, -1 , (WCHAR *)szString, STRING_MAX_CHAR+1 );
			// ごみデータがある場合等、部品に設定されている文字数以上を表示しないように、ここでの変換は文字数で限定する。
			szString[pMem->wMaxLen]=0;
			
		}
		else	// PARTS_CHARCODE_UTF16:
		{	// UTF16
			memcpy( szString, &pMem->pbListBuf[pMem->wMaxLen*(nTop+i)*sizeof(_TCHAR)], pMem->wMaxLen*sizeof(_TCHAR) );
		}
#else
		else if( PARTS_CHARCODE_MULTIBYTE == nUnicode )
		{	// マルチバイト
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR *)&pMem->pbListBuf[pMem->wMaxLen*sizeof(WCHAR)*(nTop+i)],pMem->wMaxLen, szString, STRING_MAX_CHAR+1, NULL, NULL);
		}
		else if( PARTS_CHARCODE_UTF8 == nUnicode )
		{	// UTF8
			WideCharToMultiByte(CP_UTF8, 0, (WCHAR *)&pMem->pbListBuf[pMem->wMaxLen*(nTop+i)*UNIT_SIZE_OF_UTF8],pMem->wMaxLen, szString, STRING_MAX_CHAR+1, NULL, NULL);
		}
		else	// PARTS_CHARCODE_UTF16:
		{
			memcpy( szString, &pMem->pbListBuf[pMem->wMaxLen*(nTop+i)*sizeof(_TCHAR)], pMem->wMaxLen*sizeof(_TCHAR) );
		}
#endif
// << Y.Tsuji 95対応

#if DEBUGMASK & DEBUG2
    {
        char	cTemp[STRING_MAX_CHAR];
        WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szString,
        					-1, cTemp, STRING_MAX_CHAR+1, NULL, NULL);
        printf( "(Pos=%03d,%03d,%03d,%03d) %s\n", rLine.left,rLine.top,rLine.right,rLine.bottom, cTemp );
    }
#endif /* DEBUGMASK & DEBUG2 */

	//2001/07/27 t.baba 追加 (アドレス表示改善) start
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,	agsGS,
									&rLine, &pCaption, szString, &pMem->nFontNum[lang], nMainColor );
	//2001/07/27 t.baba 追加 (アドレス表示改善) end

	}
	
}
