// ============================================================================
// @(h) DISP.cpp	SAKAUE_2000_09_10 関数PNLDispShapeFuncを修正 図形をフリッカさせるためにモードを15→255に変更
// @(h) DISP.cpp

//
//	画面描画
//
/* 修正履歴: KIMURA 2000/10/14 タイトルバーにはみだす*/
/* 修正履歴: KIMURA 2000/10/17 フレームからはみ出す*/
/* 修正履歴: 2001.04.19 S.Nakata 背景画ファイルでFR2の検索確認をしない不具合修正 */


#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// prottype define

long WINAPI PNLDispRect(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						PPANEL_RUN_GLOBAL pprgGlobal, int nType,
						rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY ,int iIndex,rect *rClip);
short GsUnlockDctxBack(AGSWINDOW_SYS *agsGS);
int  Chk1CycleFlags(void);	/* 性能改善：通信１サイクル終了確認 */

/////////////////////////////////////////////////////////////////////////////////
// private static定義

extern int w_line;//= ppnlAct->para.bPenWidth;
static BOOL nStopPeekMessage=FALSE;									//  [APT13-007]PeekMessageで処理抜けたかどうかを保持するフラグ
/**
* PeekMessageで処理を抜けたかどうかセットする関数です。\n
* @param BOOL nStopFlag TRUE:処理途中で抜けた、FALSE：処理途中で抜けてない。\n
* @return void
* @see PNLDispTable(),PNLDisp()
* @note 2013.07.03 [APT13-007]画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策用に作成
*/
static inline void WINAPI SetStopPeekMessage(BOOL nStopFlag)
{
	nStopPeekMessage = nStopFlag;
}
/**
* PeekMessageで処理を抜けたかどうか返す関数です。\n
* @param なし
* @return BOOL FALSE:処理途中で抜けていない/TRUE:処理途中で抜けた
* @see PNLDispTable(),PNLDisp()
* @note 2013.07.03 [APT13-007]画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策用に作成
*/
static inline BOOL WINAPI GetStopPeekMessage(void)
{
	return nStopPeekMessage;
}


/**
* フレームがあるかどうか確認し、あればフレーム描画を行う関数です。\n
* @param AGSWINDOW_SYS *agsGS \n
*         I: Genifaハンドル  \n
* @param PPANEL_FRAME_RUN ppnlAct \n
*         I: フレーム動画データ構造体のポインタ
* @param rect *rBounds \n
*         I: フレームの矩形座標  \n
* @return int 0:背景色描画なし/1:背景色描画\n
* @see PNLDispBak(),PNLDisp(),PNLDispRect()
* @note 2003.07.17 V5.0ﾀﾌﾞ無しﾌﾚｰﾑでの背景付け対応
*/
static int WINAPI DispFrameWithNoTab(AGSWINDOW_SYS *agsGS,PPANEL_FRAME_RUN ppnlAct,rect *rBounds)
{
	if( ppnlAct==NULL || rBounds==NULL ) {
		return 0;
	}

	// 背景色をつけるかどうか確認（ﾀﾌﾞの表示位置を共有している)
	if( ppnlAct->nWithTab || ppnlAct->nDirection == 0 ) {
		// 背景色透明
		return 0;
	}
	
	rect	rTab;
	short nCol = ppnlAct->nColor;

	rTab.Xmin = rBounds->Xmin+1;
	rTab.Xmax = rBounds->Xmax-2;
	rTab.Ymin = rBounds->Ymin+1;
	rTab.Ymax = rBounds->Ymax-2;
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	GsLockDctx( agsGS, 0, rBounds->Xmin, rBounds->Ymin, rBounds->Xmax-rBounds->Xmin, rBounds->Ymax-rBounds->Ymin );
#endif
	draw_rect(agsGS, &rTab, 15, nCol, nCol, 0, agsREP);		// 白で枠線を描く
	pen_color(agsGS,0);
	move_to(agsGS,rTab.Xmin+1,rTab.Ymax+1);		// 黒で影をつける
	line_to(agsGS,rTab.Xmax+1,rTab.Ymax+1);
	line_to(agsGS,rTab.Xmax+1,rTab.Ymin+1);
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	GsUnlockDctx( agsGS );
#endif
	return 1;
	
}

//
// Tab付きフレームの背景を描画
// 2000.2.7
static void WINAPI DispFrameWithTab(AGSWINDOW_SYS *agsGS,PPANEL_FRAME_RUN ppnlAct,rect *rBounds,WORD wPage)
{
	rect	rTab;
	/* XXX */
	short nCol = ppnlAct->nColor;
	int i,nMaxPage,nWidth,nHeight,nDir;

	ASSERT(rBounds != NULL);

	rTab.Xmin = rBounds->Xmin+1;
	rTab.Xmax = rBounds->Xmax-2;
	rTab.Ymin = rBounds->Ymin+1;
	rTab.Ymax = rBounds->Ymax-2;
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	GsLockDctx( agsGS, 0, rBounds->Xmin, rBounds->Ymin, rBounds->Xmax-rBounds->Xmin, rBounds->Ymax-rBounds->Ymin );
#endif
	draw_rect(agsGS, &rTab, 15, nCol, nCol, 0, agsREP);		// 白で枠線を描く
	pen_color(agsGS,0);
	move_to(agsGS,rTab.Xmin+1,rTab.Ymax+1);		// 黒で影をつける
	line_to(agsGS,rTab.Xmax+1,rTab.Ymax+1);
	line_to(agsGS,rTab.Xmax+1,rTab.Ymin+1);
	nMaxPage = ppnlAct->wPageMax;
	nHeight = (ppnlAct->nTabHeight+1)*18;
	nDir = ppnlAct->nDirection;
	if(nMaxPage > 1){
		if(nDir < 2)		// top,down
			nWidth = (rTab.Xmax - rTab.Xmin)/nMaxPage;
		else				// left,right
			nWidth = (rTab.Ymax - rTab.Ymin)/nMaxPage;
		for(i=1;i<nMaxPage;i++){
			if(nCol == 15)		// 00.11.5 K.Konomi 背景が白の時は黒にする
				pen_color(agsGS,0);
			else if(nCol == 0)		// 00.11.5 K.Konomi 背景が黒の時は白にする
				pen_color(agsGS,15);
			else
				pen_color(agsGS,(i==wPage)? 15:0);
			switch(nDir){
			case 0:		// top
				move_to(agsGS,rTab.Xmin+nWidth*i,rTab.Ymin+1);
				line_to(agsGS,rTab.Xmin+nWidth*i,rTab.Ymin+nHeight);
				break;
			case 1:		// down
				move_to(agsGS,rTab.Xmin+nWidth*i,rTab.Ymax-1);
				line_to(agsGS,rTab.Xmin+nWidth*i,rTab.Ymax-nHeight);
				break;
			case 2:		// left
				move_to(agsGS,rTab.Xmin+1,rTab.Ymin+nWidth*i);
				line_to(agsGS,rTab.Xmin+nHeight,rTab.Ymin+nWidth*i);
				break;
			case 3:		// right
				move_to(agsGS,rTab.Xmax-1,rTab.Ymin+nWidth*i);
				line_to(agsGS,rTab.Xmax-nHeight,rTab.Ymin+nWidth*i);
				break;
			}
		}
		if(wPage > 0){
			if(nCol == 15)		// 00.11.5 K.Konomi 背景が白の時は黒にする
				pen_color(agsGS,0);
			else
				pen_color(agsGS,15);
			switch(nDir){
			case 0:		// top
				move_to(agsGS,rTab.Xmin,rTab.Ymin+nHeight);
				line_to(agsGS,rTab.Xmin+nWidth*wPage,rTab.Ymin+nHeight);
				break;
			case 1:		// down
				move_to(agsGS,rTab.Xmin,rTab.Ymax-nHeight);
				line_to(agsGS,rTab.Xmin+nWidth*wPage,rTab.Ymax-nHeight);
				break;
			case 2:		// left
				move_to(agsGS,rTab.Xmin+nHeight,rTab.Ymin);
				line_to(agsGS,rTab.Xmin+nHeight,rTab.Ymin+nWidth*wPage);
				break;
			case 3:		// right
				move_to(agsGS,rTab.Xmax-nHeight,rTab.Ymin);
				line_to(agsGS,rTab.Xmax-nHeight,rTab.Ymin+nWidth*wPage);
				break;
			}
		}
		if(wPage < nMaxPage-1){
			if(nCol == 15)		// 00.11.5 K.Konomi 背景が白の時は黒にする
				pen_color(agsGS,0);
			else
				pen_color(agsGS,15);
			switch(nDir){
			case 0:		// top
				move_to(agsGS,rTab.Xmin+nWidth*(wPage+1),rTab.Ymin+nHeight);
				line_to(agsGS,rTab.Xmax,rTab.Ymin+nHeight);
				break;
			case 1:		// down
				move_to(agsGS,rTab.Xmin+nWidth*(wPage+1),rTab.Ymax-nHeight);
				line_to(agsGS,rTab.Xmax,rTab.Ymax-nHeight);
				break;
			case 2:		// left
				move_to(agsGS,rTab.Xmin+nHeight,rTab.Ymin+nWidth*(wPage+1));
				line_to(agsGS,rTab.Xmin+nHeight,rTab.Ymax);
				break;
			case 3:		// right
				move_to(agsGS,rTab.Xmax-nHeight,rTab.Ymin+nWidth*(wPage+1));
				line_to(agsGS,rTab.Xmax-nHeight,rTab.Ymax);
				break;
			}
		}
	}
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	GsUnlockDctx( agsGS );
#endif
}
/**
* フレームがあるかどうか確認し、あればフレーム描画を行う関数です。\n
* @param AGSWINDOW_SYS *agsGS \n
*         I: Genifaハンドル  \n
* @param PPANEL_RUN_WINDOW pprwGlobal \n
*         I:   ウィンドウ毎Ｇｌｏｂａｌ構造体のポインタ
* @param rect *prectFrame \n
*         I: フレームの矩形座標(ﾌﾚｰﾑでない場合NULL指定)  \n
* @param rect *rectR \n
*         I: クリップ矩形座標(未使用)  \n
* @return int 1:フレーム描画あり / 0:フレーム描画なし\n
* @see PNLDispBak()
* @note 2003.07.17 V5.0ﾀﾌﾞ無しﾌﾚｰﾑ背景付け対応でﾀﾌﾞ無しの場合の処理追加
*/
//
// PNLDispBak()にてTab付きフレームの背景表示時に、Tab付きフレームの色を描く処理を追加
// 2000.2.7
static int WINAPI CheckFrameWithTab(AGSWINDOW_SYS *agsGS,PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame,rect *rectR)
{
	/* XXX */
	if(prectFrame == NULL) return 0;
	if(prectFrame->Xmin==0 && prectFrame->Xmax==0 && prectFrame->Ymin==0 && prectFrame->Ymax==0) return 0;
	int i;
	WORD wPage;
	PPANEL_DATA *pppdTemp;
    PPANEL_FRAME_RUN ppnlAct;          			//  フレーム動画データ

	ASSERT(pprwGlobal != NULL);

	pppdTemp = pprwGlobal->getpdpage();
	rect r;
	if ( pppdTemp != NULL )
	{
		for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
			if(pppdTemp[i]==NULL) break;
			if(pppdTemp[i]->wType == ACT_FRAME){
				ppnlAct = pppdTemp[i]->pnlContents.ppnlFrameRun;
				if( incept_rect(prectFrame,&pppdTemp[i]->rBounds,&r)){
					wPage = PNLGetFramePage(pppdTemp[i],pprwGlobal,0);
					if (wPage >= ppnlAct->wPageMax ) continue;
					if ( ppnlAct->nWithTab ) {
						DispFrameWithTab(agsGS,ppnlAct,&pppdTemp[i]->rBounds,wPage);
						return 1;
					} else {
						// 2003.07.22 [NSV5] ﾀﾌﾞ無しﾌﾚｰﾑでの色付け
						if( DispFrameWithNoTab(agsGS,ppnlAct,&pppdTemp[i]->rBounds)) {
							return 1;
						}
					}
				}

			}
		}
	}
	return 0;
}

/**
* PNLDispTableの説明（表部品および表内の部品表示）\n
* 表の描画要求があった場合に表内の各部品に対して描画処理を行う\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param PPANEL_DATA		ppdOrg		I:フレームの部品ヘッダ
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通構造体
* @param int				nType		I:描画オプション\n
*										  (0:変更、1:全体、2:重なり)
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @param int				iIndex		I:部品配列位置
* @param rect				*rClip		I:描画範囲のサイズ
*
* @return	long
* @author	98-10-02    普家浩文
* @todo 1.	2008.07.17 [NSV810] NS15画面切換性能改善対応
* @todo 2.  2013.06.26 [APT13-007] 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
*/
static long PNLDispTable(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						 PPANEL_RUN_GLOBAL pprgGlobal, int nType, rect *prectFrame, PPANEL_DATA ppdTable,
						 WORD wCellX, WORD wCellY,int iIndex, rect *rClip)
{
    PPANEL_TABLE_RUN ppnlAct;              		//  表動画データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	rect rectR,r,r1;
	WORD nChanged;
	MSG mTemp;

	long lRet = 0;

	ASSERT(ppdOrg != NULL);

	nChanged = ppdOrg->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま
	if ( nType != DRAW_FORCE )
		ppdOrg->nChanged = 0;				//	変化フラグOFF

	//	重なり時の再描画のときは自分自身は表示しない
	if ( nType == DRAW_FORCE && ppdOrg->nErr == 1 )
		return lRet;

	//	表示チェック
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlTableRun;

	//	表内部の部品表示
	iMax = (int)ppnlAct->nXCell * (int)ppnlAct->nYCell;
	pppdTemp = ppnlAct->pppnldataCell;
	if ( pppdTemp == NULL )
		return lRet;

	//	変化時表示モードでもここにくるということは、
	//	この中はすべて描画する必要がある。
	if ( nType == DRAW_CHANGED && nChanged == 1 )	//	変更箇所描画
	{
		//	背景画を描画
		PNLDispBak(hWnd, agsGS, ppdOrg,	pprgGlobal->getrunwindow(), prectFrame);

		//	重なっている部分を再描画

		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

		ppdOrg->nErr = 1;
		/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(), agsGS,	&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
		ppdOrg->nErr = 0;
		nType = DRAW_ALL;
	}

	ppdOrg->nDisped = 1;				//	表示中

	//	再帰呼出をする
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	for ( i = 0 ; i < iMax ; i++ )
	{
		wCellX = i % ppnlAct->nXCell;
		wCellY = i / ppnlAct->nXCell;
		pprgGlobal->getrunwindow()->incrementmouseevent();
		if( !pprgGlobal->getrunwindow()->getstoppeekmessage() && nType == DRAW_CHANGED && pprgGlobal->getrunwindow()->getmouseevent() == PEEK_EVENT_TIMES){
			pprgGlobal->getrunwindow()->setmouseevent(0);
			if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) ){
				// todo 2. [APT13-007]画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
				SetStopPeekMessage(TRUE);
				break;
			}
		}
		if ( pppdTemp[i] == NULL )
			break;
		if(rClip != NULL){
			//	高速化のため、交わらない部分は表示にいかない
			PNLOffsetRect(&pppdTemp[i]->rBounds, &r1, &rectR);
			if ( incept_rect(rClip, &r1, &r) == 0 )
				continue;
			lRet = PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
				&rectR, ppdOrg, wCellX, wCellY,iIndex,rClip);
			if(lRet==RET_UNDER_DISP){ break; }	/* NSV6:表内部品の重なり描画終了OK */
		} else {
			PNLOffsetRect(&pppdTemp[i]->rBounds, &r1, &rectR);
			if(prectFrame){
				if ( incept_rect(prectFrame, &r1, &r) == 0 )
					continue;
				incept_rect( prectFrame, &rectR, &rectR );
			}
			lRet = PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
				&rectR, ppdOrg, wCellX, wCellY,iIndex);
			if(lRet==RET_UNDER_DISP){ break; }	/* NSV6:表内部品の重なり描画終了OK */
		}
	}
	return( lRet );
}

/**
* PNLDispFrameの説明（フレーム内部品の描画処理）\n
* フレームの描画要求があった場合にフレーム内の各部品に対して描画処理を行う\n
* フレーム切替時に描画範囲が指定されていた場合は描画範囲をフレームサイズに変更する\n
*   NSV5:フレーム制御フラグのA/B接点対応\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param PPANEL_DATA		ppdOrg		I:フレームの部品ヘッダ
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通構造体
* @param int				nType		I:描画オプション\n
*										  (0:変更、1:全体、2:重なり)
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @param int				iIndex		I:部品配列位置
* @param rect				*rClipOrg	I:描画範囲のサイズ
*
* @return	long
* @todo 1.	2008.07.17 [NSV810] NS15画面切換性能改善対応
* @todo 2.  2013.06.26 [APT13-007] 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
*/
static long PNLDispFrame(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						 PPANEL_RUN_GLOBAL pprgGlobal, int nType,
						 rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int iIndex,rect *rClipOrg)
{
    PPANEL_FRAME_RUN ppnlAct;          			//  フレーム動画データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
	rect rectR,r,r1;
	int i;
	int iMax,iHead;
	WORD wPage;
	WORD nChanged,nChangeFactor;
	MSG mTemp;
	BOOL bTabDisped = FALSE;
	BOOL bPartsDisped = FALSE;

	rect rTemp;					/* 2002.02.22 T.Shimizu */
	rect *rClip	= rClipOrg;		/* 2002.10.30 T.Shimizu */

	long lRet = 0;

	ASSERT(ppdOrg != NULL);
	ASSERT(pprgGlobal != NULL);

    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlFrameRun;
	nChanged = ppdOrg->nChanged;			//	変化フラグ
	nChangeFactor = ppnlAct->nChangeFactor;

	//	重なり時の再描画のときは変化フラグはそのまま
	if ( nType != DRAW_FORCE ){
		ppdOrg->nChanged = 0;				//	変化フラグOFF
		ppnlAct->nChangeFactor = 0;
	}

	//	重なり時の再描画のときは自分自身は表示しない
	if ( nType == DRAW_FORCE && ppdOrg->nErr == 1 )
		return lRet;

	//	表示チェック
	//  NSV5:B接対応
	if ( IPSSIsCtrlFlag(&ppnlAct->numrCtrlDisp,ppnlAct->nIndirectDisp) == 0 )
	{
		if ( nType == DRAW_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			PNLDispBak(hWnd, agsGS, ppdOrg,
				pprgGlobal->getrunwindow(), prectFrame);

			//			描画ハンドルをローカル変数へコピー
			agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

			ppdOrg->nDisped = 0;			//	非表示中

			//	重なっている部分を再描画
			ppdOrg->nErr = 1;
			/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
			PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(), agsGS,
				&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
			ppdOrg->nErr = 0;
		}
		return lRet;							//	非表示
	}

	//	変化時表示モードでもここにくるということは、
	//	この中はすべて描画する必要がある。
	if ( nType == DRAW_CHANGED && nChanged == 1 && nChangeFactor != 2)	//	変更箇所描画
	{
		//	背景画を描画
		PNLDispBak(hWnd, agsGS, ppdOrg,
			pprgGlobal->getrunwindow(), prectFrame);

		//		描画ハンドルをローカル変数へコピー
		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]
		/* APT02-071 フレーム切替時にフレーム内の部品が表示されない 2002.10.30 T.Shimizu */
		/*           フレーム切替時はフレームサイズを描画範囲とする                      */
		if( rClip != NULL ){
			rClip = &ppdOrg->rBounds;
		}

		ppdOrg->nErr = 1;
		/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(), agsGS,
			&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
		ppdOrg->nErr = 0;
		nType = DRAW_ALL;
	}else if( nType == DRAW_CHANGED && nChanged == 1 && nChangeFactor == 2){	//	変更箇所描画
		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();
		clip_rect( agsGS, &ppdOrg->rBounds );
		/* APT02-071 フレーム切替時にフレーム内の部品が表示されない 2002.10.30 T.Shimizu */
		/*           フレーム切替時はフレームサイズを描画範囲とする                      */
		if( rClip != NULL ){
			rClip = &ppdOrg->rBounds;
		}
		nType = DRAW_ALL;
	}else if( nType == DRAW_ALL && nChanged == 1){
		// [No6403]不具合修正 2004.12.01 APT04-130修正確認中発見された不具合
		// APT04-080不具合修正時、VK_RETURN／VK_ENTERの処理後、PNLMessTimerProc関数で数値更新
		// の描画更新高速化したことによりフレームの全体描画が出来なくなった。
		// 全描画要求時、背景描画と重なり部品描画を行うように変更する。
		if( rClip != NULL ){		// 以下は、ﾃﾝｷｰ入力後のみ通す
			// Clip付きDRAW_ALLで変化有りの時はﾌﾚｰﾑにClip範囲外領域があれば次回描画する
			if( (rClip->Xmin > ppdOrg->rBounds.Xmin) || (rClip->Ymin > ppdOrg->rBounds.Ymin) ||
				(rClip->Xmax < ppdOrg->rBounds.Xmax) || (rClip->Ymax < ppdOrg->rBounds.Ymax) ){
				ppdOrg->nChanged = 1;
			}
		}
	}else if( pprgGlobal->getrunwindow()->getDrawStatus() == DRAWSTATUS_PREFERENCEDRAW_2ND ){
	    //[NSV820]
		//枠優先描画のときは、DRAWSTATUS_PREFERENCEDRAW_2ND のときに描画を行うため、
		//nType == DRAW_CHANGEDとなっている。
		//そのため、nChanged = 1にしてフレーム描画ができるようにする。
		nChanged = 1;
	}


	//	表示ページ番号
	wPage = PNLGetFramePage(ppdOrg,pprgGlobal->getrunwindow(),0);
	if ( wPage >= ppnlAct->wPageMax )
	{
		//	範囲外
		//	変化時描画の際は背景を描く必要があるが、
		//	上で描画済みのため表示の必要はない。
		ppdOrg->nDisped = 0;			//	非表示中
		return lRet;							//	非表示
	}

	ppdOrg->nDisped = 1;				//	表示中

	if(!(nType == DRAW_CHANGED && nChanged == 0) && !(nType == IPPI_REFRESH_OVERLAP && (iIndex & 0xffff0000)!=0)){
		// 00.10.18 K.Konomi Tab付フレームの表示 frame pageが変化してない時、重ねあわせ表示でフレーム内からの重ねあわせ表示の時は除く
		if(rClip != NULL){
			if ( incept_rect(rClip, &ppdOrg->rBounds, &r) == 0 ){	// rClipがこのフレーム外を指しているのでﾀﾌﾞも描かずにリターンする
				ppdOrg->nDisped = 0;			//	非表示中
				ppdOrg->nChanged = 1;
				return lRet;							//	非表示
			}
		}
		// 2000.2.7 表示処理を関数にまとめる
		//	描画の直前で描画ハンドルを取得する
		PNLGetAgs(pprgGlobal->getrunwindow());
		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();
		if(ppnlAct->nWithTab){ 
			DispFrameWithTab(agsGS,ppnlAct,&ppdOrg->rBounds,wPage);
			bTabDisped = TRUE;
		} else {
			// 2003.07.22 [NSV5] ﾀﾌﾞ無しﾌﾚｰﾑでの色付け
			if( DispFrameWithNoTab(agsGS,ppnlAct,&ppdOrg->rBounds) ) {
				bTabDisped = TRUE;
			}
		}
	}

	//	フレーム内部の部品表示
	iMax = (int)ppnlAct->pwActNumInPage[wPage];
	pppdTemp = ppnlAct->ppppnldataCell[wPage];
	if ( pppdTemp == NULL ){
		if(bTabDisped) goto DrawOverlap;
		return lRet;
	}

	pprgGlobal->getrunwindow()->setclipframe(&ppdOrg->rBounds);

	//	再帰呼出をする
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	rectR.Xmax--;	// 00.10.20 K.Konomi 1dot大きいので補正
	rectR.Ymax--;	// 00.10.20 K.Konomi 1dot大きいので補正

	if(iIndex & 0xffff0000)
		iHead = iIndex >> 16;		// 重ねあわせ部品表示時はこの番号以降を表示
	else
		iHead = 0;

	/*****************************************************************/
	/* Ver6.3 FB時発見                                               */
	/*****************************************************************/
	////	agsGS = pprgGlobal->getrunwindow()->getgsGlobal();

	for ( i = iHead ; i < iMax ; i++ )
	{
		pprgGlobal->getrunwindow()->incrementmouseevent();
		if( !pprgGlobal->getrunwindow()->getstoppeekmessage() && nType == DRAW_CHANGED && pprgGlobal->getrunwindow()->getmouseevent() == PEEK_EVENT_TIMES){
			pprgGlobal->getrunwindow()->setmouseevent(0);
			if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) ){
				// todo 2. [APT13-007]画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
				SetStopPeekMessage(TRUE);
				break;
			}
		}
		if ( pppdTemp[i] == NULL )
			break;
		if(rClip != NULL){
			//	高速化のため、交わらない部分は表示にいかない
			PNLOffsetRect(&pppdTemp[i]->rBounds, &r1, &rectR);
			if ( incept_rect(rClip, &r1, &r) == 0 )
				continue;
			/*****************************************************************/
			/* Ver6.3 FB時発見                                               */
			/* 以下の4行が無いとフレームからはみ出した部品をﾎﾟｯﾌﾟｱｯﾌﾟ消去    */
			/* などで再描画する時にはみ出した部分が再描画されないように見え  */
			/* てしまう。                                                    */
			/* 次ﾊﾞｰｼﾞｮﾝで修正としVer6.2、Ver6.3では修正しない               */
			/*****************************************************************/
			////			if ( incept_rect(&rectR, &r, &r) == 0 ){
			////				continue;
			////			}
			/* V200S-001 フレームのクリップ処理追加 2002.02.22 T.Shimizu */
			if( agsGS ){
				get_clip_rect( agsGS, &rTemp );
				clip_rect( agsGS, &r );
			}
			lRet = PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
				&rectR, ppdOrg, wCellX, wCellY,iIndex+((i+1)<<16),rClip);
			if( agsGS ){
				clip_rect( agsGS, &rTemp );
			}
			bPartsDisped = TRUE;
			if(lRet==RET_UNDER_DISP){ break; }	/* NSV6:ﾌﾚｰﾑ内部品の重なり描画終了OK */
		} else {
			/* フレームからはみ出す場合は描画しない 2002.02.21 T.Shimizu */
			PNLOffsetRect(&pppdTemp[i]->rBounds, &r1, &rectR);
			if ( incept_rect(&rectR, &r1, &r) == 0 )
				continue;
			/* V200S-001 フレームのクリップ処理追加 2002.02.22 T.Shimizu */
			if( agsGS ){
				get_clip_rect( agsGS, &rTemp );
				clip_rect( agsGS, &r );
			}
			lRet = PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
				&rectR, ppdTable, wCellX, wCellY,iIndex+((i+1)<<16));
			if( agsGS ){
				clip_rect( agsGS, &rTemp );
			}
			if(nChanged)
				bPartsDisped = TRUE;
			if(lRet==RET_UNDER_DISP){ break; }	/* NSV6:表内部品の重なり描画終了OK */
		}
	}

DrawOverlap:

#ifdef _LINUX /* OS-9版でのタブの上の部品が再描画しつづける件の対策 */
	if ( ppnlAct->nWithTab ){
		bPartsDisped = 0;
	}
#endif /*LINUX*/

	if(( nChanged == 1 && nChangeFactor == 2 || bTabDisped || bPartsDisped)&& nType != DRAW_FORCE){
		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();	// 2000.2.16
		ppdOrg->rBounds.Xmax++;
		ppdOrg->rBounds.Ymax++;
		/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		//==============================================================
		//  [NSV3 Porting] : defects 10875
		//==============================================================
//NSV3 porting :: 10875 scenario 1,5 ,6 7
#ifndef _LINUX
		PNLDispAllPageRect( hWnd, pprgGlobal->getrunwindow(), agsGS, &ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,iIndex+1);
#else
		PNLDispAllPageRect( hWnd, pprgGlobal->getrunwindow(), agsGS,  &rTemp, prectFrame,ppdOrg->pOverLapParts,iIndex+1);
#endif
		ppdOrg->rBounds.Xmax--;
		ppdOrg->rBounds.Ymax--;
	}
	pprgGlobal->getrunwindow()->setclipframe(NULL);
	return( lRet );
}
// MODULE   : PNLDispUserTable
// ABSTRACT : 表動画の表示
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
/**
* @todo 1. とりあえず
* @todo 2.	2008.07.17 [NSV810] NS15画面切換性能改善対応
* @todo 3.  2013.06.26 [APT13-007] 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
*/
static void PNLDispUserTable(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
							 PPANEL_RUN_GLOBAL pprgGlobal, int nType,
							 rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int iIndex,rect *rClip)
{
    PPANEL_TABLE_USER_RUN ppnlAct;         		//  USER表動画データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	int iRet = 1;
	rect rectR,r,r1;
	WORD nChanged;
	MSG mTemp;

	ASSERT(ppdOrg != NULL);

	nChanged = ppdOrg->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま
	if ( nType != DRAW_FORCE )
		ppdOrg->nChanged = 0;				//	変化フラグOFF

	//	重なり時の再描画のときは自分自身は表示しない
	if ( nType == DRAW_FORCE && ppdOrg->nErr == 1 )
		return;

	pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlTableUserRun;

	//	変化時表示モードでもここにくるということは、
	//	この中はすべて描画する必要がある。
	if ( nType == DRAW_CHANGED && nChanged == 1 )	//	変更箇所描画
	{
		//	背景画を描画
		if ( nType == DRAW_CHANGED )	//	変更箇所描画
		{
			PNLDispBak(hWnd, agsGS, ppdOrg,
				pprgGlobal->getrunwindow(), prectFrame);

			//			描画ハンドルをローカル変数へコピー
			agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

			//	重なっている部分を再描画
			ppdOrg->nErr = 1;
			/// todo 2. [NSV810]NS15画面切換性能改善：重なり情報を渡す
			PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(), agsGS,
				&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
			ppdOrg->nErr = 0;
		}
		nType = DRAW_ALL;
	}

	//	ユーザ部品描画
	if ( nType == DRAW_ALL || ( nType == DRAW_CHANGED && nChanged == 1 ) )
	{

		//	描画の直前で描画ハンドルを取得する
		PNLGetAgs(pprgGlobal->getrunwindow());//	Ver.1.00B	[256色モード高速化]
		agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

		//todo 1 // とりあえず//♪どこがとりあえず？
		PNLDispUserReflesh(pprgGlobal, pprgGlobal->getdllinfo(),
			(char *)ppnlAct->szLibName, ppdOrg, prectFrame,
			ppdTable, wCellX, wCellY, agsGS, nType,0,NULL);
		//	表示体には標準の描画無いので、リターンは関係なく
		//	表内部の処理を続行
	}
	iRet = 1;

	ppdOrg->nDisped = 1;				//	表示中

	//	デフォルトの処理
	if ( iRet == 1 )
	{

		pnlContents = ppdOrg->pnlContents;
		ppnlAct = pnlContents.ppnlTableUserRun;

		//	表内部の部品表示
		iMax = (int)ppnlAct->nXCell * (int)ppnlAct->nYCell;
		pppdTemp = ppnlAct->pppnldataCell;
		if ( pppdTemp == NULL )
			return;

		//	再帰呼出をする
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		for ( i = 0 ; i < iMax ; i++ )
		{
			wCellX = i % ppnlAct->nXCell;
			wCellY = i / ppnlAct->nXCell;
			pprgGlobal->getrunwindow()->incrementmouseevent();
			if( !pprgGlobal->getrunwindow()->getstoppeekmessage() && nType == DRAW_CHANGED && pprgGlobal->getrunwindow()->getmouseevent() == PEEK_EVENT_TIMES){
				pprgGlobal->getrunwindow()->setmouseevent(0);
				if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) ){
					// todo 3. [APT13-007]画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策(システムメニューで将来処理組み込んだ場合用に念の為組み込む)
					SetStopPeekMessage(TRUE);
					break;
				}
			}
			if ( pppdTemp[i] == NULL )
				break;
			if(rClip != NULL){
				//	高速化のため、交わらない部分は表示にいかない
				PNLOffsetRect(&pppdTemp[i]->rBounds, &r1, &rectR);
				if ( incept_rect(rClip, &r1, &r) == 0 )
					continue;
				PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
					&rectR, ppdOrg, wCellX, wCellY,iIndex,rClip);
			} else {
				PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
					&rectR, ppdOrg, wCellX, wCellY,iIndex);
			}
		}
	}
}
// MODULE   : PNLDispUser
// ABSTRACT : ユーザ定義の表示
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
/**
* @todo 1.	2008.07.17 [NSV810] NS15画面切換性能改善対応
*/
static void PNLDispUser(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						PPANEL_RUN_GLOBAL pprgGlobal, int nType,
						rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int iIndex)
{
    PPANEL_USER_RUN ppnlAct;                	//  ユーザ定義動画データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	WORD nChanged,nChangeFactor;
	rect rBounds;
	int iRet = 0;

	ASSERT(ppdOrg != NULL);

	//	表示チェック
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlUserRun;
	nChanged = ppdOrg->nChanged;			//	変化フラグ
	nChangeFactor = ppnlAct->nChangeFactor;

	//	重なり時の再描画のときは変化フラグはそのまま
	if ( nType != DRAW_FORCE ){
		ppdOrg->nChanged = 0;				//	変化フラグOFF
		ppnlAct->nChangeFactor = 0;
	}

	//	重なり時の再描画のときは自分自身は表示しない
	if ( nType == DRAW_FORCE && ppdOrg->nErr == 1 )
		return;

	//	表示チェック
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlUserRun;

	if ( PNLIsNumDisp(&ppnlAct->numrCtrlDisp) == 0 )
	{
		if ( nType == DRAW_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			PNLDispBak(hWnd, agsGS, ppdOrg,
				pprgGlobal->getrunwindow(), prectFrame);

			//			描画ハンドルをローカル変数へコピー
			agsGS = pprgGlobal->getrunwindow()->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

			ppdOrg->nDisped = 0;			//	非表示中

			memcpy( &rBounds, &ppdOrg->rBounds, sizeof(rect));
			rBounds.Xmin--;
			rBounds.Ymin--;
			rBounds.Xmax++;
			rBounds.Ymax++;

			//	重なっている部分を再描画
			ppdOrg->nErr = 1;
			/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
			PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(), agsGS,
				&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
			ppdOrg->nErr = 0;
		}
		return;							//	非表示
	}

	if ( nType == DRAW_CHANGED && nChanged == 0 ){	//	変更箇所描画
		nType = DRAW_OTHERS;
	}
	if( nChangeFactor == 1 ){
		nType = DRAW_ALL;
	}

	//	描画の直前で描画ハンドルを取得する
	PNLGetAgs(pprgGlobal->getrunwindow());
	agsGS = pprgGlobal->getrunwindow()->getgsGlobal();

	ppdOrg->nDisped = 1;				//	表示中
	if( (nType == DRAW_CHANGED && nChanged == 1) || nType == DRAW_OTHERS ){
		PNLDispClip(hWnd, agsGS, ppdOrg,
			pprgGlobal->getrunwindow(), prectFrame);
	}

	iRet = PNLDispUserReflesh(pprgGlobal, pprgGlobal->getdllinfo(),
		(char *)ppnlAct->szLibName, ppdOrg, prectFrame,
		ppdTable, wCellX, wCellY, agsGS, (WORD)nType,0,NULL);

	if( iRet == 1 && ((nType == DRAW_CHANGED && nChanged == 1) || nType == DRAW_OTHERS ) ){
		/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		PNLDispAllPageRect( hWnd, pprgGlobal->getrunwindow(), agsGS, &ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,iIndex+1);
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLDispShapeFuncの説明（図形の描画処理）\n
* 指定された図形種別で図形を描画する
* 図形共通構造体のオプション設定により立体枠、影の描画を行なう
*   NSV5:直線、連続直線の場合に外接矩形を太線分小さくする\n
*        (読み込み時に大きくしているため)
*   NSV5:太線対応・矩形の面取り対応を追加\n
*
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param rect				*rB			I:図形の外接矩形
* @param WORD				wShapeType	I:図形種別\n
*										ACT_RECT (100):矩形(NSV5：面取り追加)\n
*										ACT_OVAL (101):円・楕円\n
*										ACT_LINE (102):直線\n
*										ACT_ARC  (103):円弧\n
*										ACT_POLY (104):多角形\n
*										ACT_PIE  (105):扇型\n
*										ACT_LINES(106):連続直線\n
*										ACT_ALLOW(107):矢印図形（直線含む）\n
* @param PPANEL_SHAPE		pPnl		I:図形共通構造体
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN画面共通構造体
* @param short				sDispMode	I:表示モード
*
* @return なし
*
* @todo 1.	[NSV700] 2007.01.08 フリッカ機能改善\n
* @todo 2.	2008.07.17 [NSV810] NS15画面切換性能改善対応
*
* @note		NSV62:矢印図形の描画処理を追加
*/
static void PNLDispShapeFunc(AGSWINDOW_SYS *agsGS,rect *rB,WORD wShapeType,PPANEL_SHAPE pPnl,
							 PPANEL_RUN_WINDOW pprwGlobal,short sDispMode, PPANEL_DATA ppdOrg, HWND hWnd, rect* prectFrame)
{
	rect rBound		= {0};
	rect rShadow	= {0};
	RECT r			= {0};
	RECT rIn		= {0};
	PANEL_USER_DLL hHandle;
	short	nGrow = 0;				/* 図形サイズ戻す用 */
#ifdef _LINUX
	short	nXorNo   = 0xFF;
	short	nXorLine = 0xFF;
#else
	short	nXorNo = 15;
#endif

#ifdef _LINUX

	ASSERT(pPnl != NULL);
	ASSERT(rB != NULL);
	
	// lock-unlockは部品単位で行う 2000.06.27
	GsLockDctx( agsGS, 0, rB->Xmin, rB->Ymin, rB->Xmax-rB->Xmin, rB->Ymax-rB->Ymin );
	
	// todo 1.	[NSV700] フリッカ機能改善 Added by zzl 2007/01/08 --->
	WORD wFlickerIndex = ppdOrg->wFlickerIndex;		/// フリッカのインデックス（11以上は従来のフリッカ）
	WORD wFlickerType = 0;							/// フリッカのタイプ（反転、表示／非表示、指定色）
	WORD nDispType = 0;								/// 表示／非表示の場合に銘板か、部品全体をフリッカするか（0:部品全体 1:銘板）
	WORD nBlink = ppdOrg->nBlink;					/// 部品のフリッカ状態
	WORD wLineColorShape = 0;						/// フリッカ時の線色
	WORD wBackColorParts = 0;						/// フリッカ時の背景色
	PPANEL_BLINK pnlBlink = NULL;					/// フリッカ情報構造体
	short nParaFill = -1;							/// 部品全体を塗りつぶさない(0以下)塗りつぶす（0以上）

	/// todo 1.	[NSV700] 2007.01.08 フリッカがある場合設定値を取得
	if ( wFlickerIndex > 0 ) {
		pnlBlink = &pprwGlobal->getpfgpage()->pnlBlink[wFlickerIndex-1];
		wFlickerType = pnlBlink->wFlickerType;
		nDispType = pnlBlink->nDispType;
		
		if (pprwGlobal->getpfhOptpage() != NULL) {
			PPANEL_BLINK_COLOR pnlColor = &pprwGlobal->getpfhOptpage()->pnlBlinkColor[wFlickerIndex-1];
			if (pPnl->para.nPenColor == -1) {
				wLineColorShape = pnlColor->wLineColorShape;
			} else {
				wLineColorShape = pnlBlink->nLineColor ? pnlColor->wLineColorShape : pPnl->para.nPenColor;
			}
			
			if (pPnl->para.nFill == -1) { // パターン指定無し
				wBackColorParts = pnlColor->wBackColorParts;
			} else {
				wBackColorParts = pnlBlink->nBackColor ? pnlColor->wBackColorParts : pPnl->para.wBkColor;
			}
		}
		
		/* todo 1. [NSV700] 2007.1.19 */
		/* 塗りつぶし無しでフリッカ有りの場合、指定色→塗りつぶし無しに切り換わる時背景から描き直す必要がある */
		if( pPnl->para.nFill == -1 && wFlickerType == 2 && !ppdOrg->nBlink ){
			rect rClipOrg;
			rClipOrg = agsGS->agsUser.cliprect;
			ppdOrg->rBounds.Xmax+=1;
			ppdOrg->rBounds.Ymax+=1;
			PNLDispBak(pprwGlobal->getwnd(), agsGS, ppdOrg, pprwGlobal, prectFrame);
			ppdOrg->rBounds.Xmax-=1;
			ppdOrg->rBounds.Ymax-=1;
			clip_rect(agsGS,&rClipOrg);	
			
			pPnl->para.nUnder = 1;
			/// todo 2. [NSV810]NS15画面切換性能改善：重なり情報を渡す
			PNLDispAllPageRect(hWnd, pprwGlobal, agsGS,
				&ppdOrg->rBounds, prectFrame,ppdOrg->pOverLapParts,0);
			pPnl->para.nUnder = 0;
		}
	}

	if( pPnl->para.nPenColor < 0 ){
		nXorLine = -1;
	}
#endif
	
	/* NSV5 :直線、連続直線の場合は外接矩形を元のサイズに戻す */
	/* NSV62:矢印図形を追加 */
	if( pPnl->para.bPenWidth > 1 ){
		if( wShapeType == ACT_LINE  ||
			wShapeType == ACT_LINES ||
			wShapeType == ACT_ALLOW ){
			nGrow = (short)pPnl->para.bPenWidth / 2;
			/* X軸のサイズを戻す */
			if( rB->Xmin <= rB->Xmax ){
				rB->Xmin += nGrow;
				rB->Xmax -= nGrow;
			} else {
				rB->Xmin -= nGrow;
				rB->Xmax += nGrow;
			}
			/* Y軸のサイズを戻す */
			if( rB->Ymin <= rB->Ymax ){
				rB->Ymin += nGrow;
				rB->Ymax -= nGrow;
			} else {
				rB->Ymin -= nGrow;
				rB->Ymax += nGrow;
			}
		}
	}

	/*************************************************************************/
	/* 描画モード設定 */
	/// todo 1. 2007.01.27 [NSV700] 反転フリッカまたは従来からのフリッカ以外はagsREPモードとする。
	if( wFlickerType != 0 ) {
		drawing_mode( agsGS, agsREP );
		sDispMode = agsREP;
	}else{
		drawing_mode(agsGS,sDispMode);	
	}

	/*************************************************************************/
	/* 立体枠、影を描画                                                      */
	/* 影付きでフリッカ表示時or立体枠・影無しの場合は描画サイズを求める      */
	// todo 1.	[NSV700] 2007.01.16 Modified by zzl
	if ( sDispMode == agsXOR && !pPnl->para.nShadow ) {
		hHandle.setprgGlobal(pprwGlobal->getrunglobal());
		hHandle.setprwGlobal(pprwGlobal);
		r.left = rB->Xmin;
		r.right = rB->Xmax;
		r.top = rB->Ymin;
		r.bottom = rB->Ymax;
		IPSSDrawBox(
			&hHandle, // 部品ハンドル
			NULL, // ウィンドウハンドル
			NULL, // GENIFA描画ハンドル
			&r, // 描画矩形領域
			&rIn, // 内部矩形エリア格納用
			(wShapeType==ACT_OVAL)? (IPSS_OVAL_GROUP):(IPSS_RECT_GROUP), // 描画タイプ
			-1, // メインカラー (-1:描画なし)
			-1, // サブカラー (-1:描画なし)
			0, // 枠の幅
			pPnl->para.bOptCol1, // 左上描画色 (-1:描画なし)
			pPnl->para.bOptCol2, // 右下描画色 (-1:描画なし)
			(pPnl->para.n3DOutline)? pPnl->para.bOptCol3:-1); // 縁描画色 (-1:描画なし)
		PNLRect2GenRect( &rIn, &rBound );
	} else if(pPnl->para.n3D){
		hHandle.setprgGlobal(pprwGlobal->getrunglobal());
		hHandle.setprwGlobal(pprwGlobal);
		r.left = rB->Xmin;
		r.right = rB->Xmax;
		r.top = rB->Ymin;
		r.bottom = rB->Ymax;
		IPSSDrawBox(
			&hHandle, // 部品ハンドル
			NULL, // ウィンドウハンドル
			agsGS, // GENIFA描画ハンドル
			&r, // 描画矩形領域
			&rIn, // 内部矩形エリア格納用
			(wShapeType==ACT_OVAL)? (IPSS_OVAL_GROUP):(IPSS_RECT_GROUP), // 描画タイプ
			-1, // メインカラー (-1:描画なし)
			-1, // サブカラー (-1:描画なし)
			pPnl->para.nOptWidth, // 枠の幅
			pPnl->para.bOptCol1, // 左上描画色 (-1:描画なし)
			pPnl->para.bOptCol2, // 右下描画色 (-1:描画なし)
			(pPnl->para.n3DOutline)? pPnl->para.bOptCol3:-1); // 縁描画色 (-1:描画なし)
		PNLRect2GenRect( &rIn, &rBound );
	} else if(pPnl->para.nShadow){
		memcpy(&rShadow,rB,sizeof(rect));
		memcpy(&rBound,rB,sizeof(rect));
		short nWidth = pPnl->para.nOptWidth;
		//===============================================================
		//[NSV3 Porting]:: Line width changes
		//===============================================================
#ifndef _LINUX //NSV3 Porting:: line width > 1 takes up shadow space, so increase shadow area accordingly.
		switch(pPnl->para.nShadowDir){
		case 0:		// 左上 //upper left
			rShadow.Xmax -= nWidth - (pPnl->para.bPenWidth/2);
			rShadow.Ymax -= nWidth - (pPnl->para.bPenWidth/2);
			rBound.Xmin += nWidth;
			rBound.Ymin += nWidth;
			rShadow.Xmin -= (pPnl->para.bPenWidth/2);
			rShadow.Ymin -= (pPnl->para.bPenWidth/2);
			break;
		case 1:		// 右上 //Upper right
			rShadow.Xmin += nWidth - (pPnl->para.bPenWidth/2);
			rShadow.Ymax -= nWidth - (pPnl->para.bPenWidth/2);
			rBound.Ymin += nWidth;
			rBound.Xmax -= nWidth;
			rShadow.Xmax += (pPnl->para.bPenWidth/2);
			rShadow.Ymin -= (pPnl->para.bPenWidth/2);
			break;
		case 2:		// 左下 //Lower left
			rShadow.Ymin += nWidth - (pPnl->para.bPenWidth/2);
			rShadow.Xmax -= nWidth - (pPnl->para.bPenWidth/2);
			rBound.Xmin += nWidth;
			rBound.Ymax -= nWidth;
			rShadow.Xmin -= (pPnl->para.bPenWidth/2);
			rShadow.Ymax += (pPnl->para.bPenWidth/2);
			break;
		case 3:		// 右下 //Lower right
			rShadow.Xmin += nWidth - (pPnl->para.bPenWidth/2);
			rShadow.Ymin += nWidth - (pPnl->para.bPenWidth/2);
			rBound.Xmax -= nWidth;
			rBound.Ymax -= nWidth;
			rShadow.Xmax += (pPnl->para.bPenWidth/2);
			rShadow.Ymax += (pPnl->para.bPenWidth/2);
			break;
		}
#else
		switch(pPnl->para.nShadowDir){
		case 0:		// 左上
			rShadow.Xmax -= nWidth;
			rShadow.Ymax -= nWidth;
			rBound.Xmin += nWidth;
			rBound.Ymin += nWidth;
			break;
		case 1:		// 右上
			rShadow.Xmin += nWidth;
			rShadow.Ymax -= nWidth;
			rBound.Ymin += nWidth;
			rBound.Xmax -= nWidth;
			break;
		case 2:		// 左下
			rShadow.Ymin += nWidth;
			rShadow.Xmax -= nWidth;
			rBound.Xmin += nWidth;
			rBound.Ymax -= nWidth;
			break;
		case 3:		// 右下
			rShadow.Xmin += nWidth;
			rShadow.Ymin += nWidth;
			rBound.Xmax -= nWidth;
			rBound.Ymax -= nWidth;
			break;
		}
#endif
		short nFill = (pPnl->para.nFill==-1)? -1:0;
		short sDispModeTmp = sDispMode;
		if (sDispMode == agsXOR && ppdOrg->nBlink == 0) {
			if (pprwGlobal->getpfgpage()->pnlBlink[ppdOrg->wFlickerIndex-1].wFlickerType == 1) {
				//表示・非表示
				sDispMode = agsREP;
			}
		}
		if(sDispMode != agsXOR){
			switch(wShapeType){
				/* NSV5:面取り指定のある場合はdraw_rrectを使用する */
			case ACT_RECT:		// 矩形
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rShadow,
						pPnl->para.bOptCol4,pPnl->para.bOptCol4, pPnl->para.bOptCol4, nFill, sDispMode);
				} else {
					draw_rrect(agsGS, &rShadow,
						pPnl->para.nRCutSize,pPnl->para.nRCut,
						pPnl->para.bOptCol4,pPnl->para.bOptCol4, pPnl->para.bOptCol4, nFill, sDispMode);
				}
				break;
			case ACT_OVAL:		// 円
				//===============================================================
				//[NSV3 Porting]:: gdc sync function call
				//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
				draw_oval(agsGS, &rShadow,
					pPnl->para.bOptCol4,pPnl->para.bOptCol4, pPnl->para.bOptCol4, nFill, sDispMode);
				break;
			case ACT_LINE:		// 直線
				break;
			case ACT_POLY:		// 多角形
				{
					poly pl;
					point pts[MAX_SHAPE_POINTS];
					pl.num_pts = pPnl->shape_data.data.is_poly.num_pts;
					pl.pts = pts;
					memcpy(pts,pPnl->shape_data.data.is_poly.pts,pPnl->shape_data.data.is_poly.num_pts*sizeof(point));
					offset_poly(&pl,rB->Xmin,rB->Ymin);
					map_poly(&pl,rB,&rShadow);
					if(nFill == -1){
						int i;
						pen_color(agsGS,pPnl->para.bOptCol4);
						move_to(agsGS,pts[0].X,pts[0].Y);
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
						drw_gdc_sync( agsGS->drwctx );
#endif
						for(i=1;i<pl.num_pts;i++){
							line_to(agsGS,pts[i].X,pts[i].Y);
						}
						line_to(agsGS,pts[0].X,pts[0].Y);
					} else {
						draw_poly(agsGS, &pl,
							pPnl->para.bOptCol4,pPnl->para.bOptCol4, pPnl->para.bOptCol4, nFill, sDispMode);
					}
				}
				break;
			case ACT_PIE:		// 扇形
				//===============================================================
				//[NSV3 Porting]:: gdc function call
				//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
				draw_pie(agsGS, &rShadow,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end,
					pPnl->para.bOptCol4,pPnl->para.bOptCol4, pPnl->para.bOptCol4, nFill, sDispMode);
				break;
			case ACT_ARC:		// 円弧
				//===============================================================
				//[NSV3 Porting]:: drw_gdc function call
				//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
				draw_arc(agsGS, &rShadow,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, pPnl->para.bOptCol4, sDispMode);
				break;
			case ACT_LINES:		// 連続直線
				{
					poly pl;
					point pts[MAX_SHAPE_POINTS];
					int i;
					pl.num_pts = pPnl->shape_data.data.is_poly.num_pts;
					pl.pts = pts;
					memcpy(pts,pPnl->shape_data.data.is_poly.pts,pPnl->shape_data.data.is_poly.num_pts*sizeof(point));
					offset_poly(&pl,rB->Xmin,rB->Ymin);
					map_poly(&pl,rB,&rShadow);
					pen_color(agsGS,pPnl->para.bOptCol4);
					move_to(agsGS,pts[0].X,pts[0].Y);
					//===============================================================
					//[NSV3 Porting]:: drw gdc Function call
					//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
					for(i=1;i<pl.num_pts;i++)
						line_to(agsGS,pts[i].X,pts[i].Y);
				}
				break;
			}
			sDispMode = sDispModeTmp;
		}
	} else {
		hHandle.setprgGlobal(pprwGlobal->getrunglobal());
		hHandle.setprwGlobal(pprwGlobal);
		r.left = rB->Xmin;
		r.right = rB->Xmax;
		r.top = rB->Ymin;
		r.bottom = rB->Ymax;
		IPSSDrawBox(
			&hHandle, // 部品ハンドル
			NULL, // ウィンドウハンドル
			NULL, // GENIFA描画ハンドル
			&r, // 描画矩形領域
			&rIn, // 内部矩形エリア格納用
			(wShapeType==ACT_OVAL)? (IPSS_OVAL_GROUP):(IPSS_RECT_GROUP), // 描画タイプ
			-1, // メインカラー (-1:描画なし)
			-1, // サブカラー (-1:描画なし)
			0, // 枠の幅
			pPnl->para.bOptCol1, // 左上描画色 (-1:描画なし)
			pPnl->para.bOptCol2, // 右下描画色 (-1:描画なし)
			(pPnl->para.n3DOutline)? pPnl->para.bOptCol3:-1); // 縁描画色 (-1:描画なし)
		PNLRect2GenRect( &rIn, &rBound );
	}

	/*************************************************************************/
	/* 図形の線の幅とスタイルを設定 */
	/// todo 1. 2007.01.27 従来からのフリッカ
	if( wFlickerType == 0 && ( wFlickerIndex >= SHAPE_FLICKER_LOW && wFlickerIndex <= SHAPE_FLICKER_HIGH ) ){
		if(sDispMode == agsXOR && pPnl->para.n3D){
			pen_dash_win(agsGS,0);
			pen_size(agsGS,0,0);
		} else {
			pen_dash_win(agsGS,pPnl->para.bPenPattern);
			if( pPnl->para.bPenWidth == 1 ){
				pen_size(agsGS,0,0);
			}else{
				pen_size(agsGS,pPnl->para.bPenWidth,pPnl->para.bPenWidth);
			}
		}
	}
	/// 画面のフリッカ設定
	else{
		pen_dash_win(agsGS,pPnl->para.bPenPattern);
		if( pPnl->para.bPenWidth == 1 ){
			pen_size(agsGS,0,0);
		}else{
			pen_size(agsGS,pPnl->para.bPenWidth,pPnl->para.bPenWidth);
		}
	}
#ifndef _LINUX
	if(pPnl->para.bPenWidth > 1){		// 2000.2.12
		short nWidth = pPnl->para.bPenWidth/2;
		/* NSV5:V500-121 面取りカットの時は太線による外接矩形の補正を行わない */
		if( !(wShapeType==ACT_RECT && pPnl->para.nRCut==2) ){
			set_rect(&rBound,rBound.Xmin+nWidth,rBound.Ymin+nWidth,rBound.Xmax-nWidth,rBound.Ymax-nWidth);
		}
		if(wShapeType==ACT_LINE){	// 2000.2.13
			if(rB->Ymax - rB->Ymin < pPnl->para.bPenWidth){
				rBound.Ymin = rB->Ymin;
				rBound.Ymax = rB->Ymax;
			}
			if(rB->Xmax - rB->Xmin < pPnl->para.bPenWidth){
				rBound.Xmin = rB->Xmin;
				rBound.Xmax = rB->Xmax;
			}
		}
	}
#endif
	
	/*************************************************************************/
	/* todo 1.	[NSV700] 画面のフリッカ設定に応じた処理 */
	/// 反転フリッカ（従来のフリッカを除く）
	if (wFlickerType == 0 && !( wFlickerIndex >= SHAPE_FLICKER_LOW && wFlickerIndex <= SHAPE_FLICKER_HIGH ) ) {
		if ( sDispMode == agsXOR && wFlickerIndex > 0 ) {
			short nWidth = !(pPnl->para.bPenWidth%2);
			if (wShapeType != ACT_LINE && wShapeType != ACT_ARC && wShapeType != ACT_LINES && wShapeType != ACT_ALLOW) {
				switch( pnlBlink->wType) {
				case BLINK_TYPE_1:
				case BLINK_TYPE_3:
				case BLINK_TYPE_5:
					pen_size(agsGS, 1+pnlBlink->wType*2, 1+pnlBlink->wType*2 );
					nXorNo = 0;
					nXorLine = 0xFF;
					break;
				case BLINK_TYPE_ALL:
					pen_size(agsGS, 1, 1 );
					nParaFill = 1;
					break;
				case BLINK_TYPE_STR:
					pen_size(agsGS, 1, 1 );
					//CB/59 追加　→
					if (pPnl->para.n3D) {
						set_rect(&rBound,rBound.Xmin+pPnl->para.nOptWidth,rBound.Ymin+pPnl->para.nOptWidth,
							rBound.Xmax-pPnl->para.nOptWidth,rBound.Ymax-pPnl->para.nOptWidth);
					}
					//CB/59 追加　←
					nParaFill = 1;			
					break;
				default:
					break;
				}  
			}else{
				// 線、連続直線、円弧、矢印は設定にかかわらず全体フリッカ
				pen_size(agsGS, pPnl->para.bPenWidth, pPnl->para.bPenWidth );
				nParaFill = 1;
			}
		}  
		/// 表示／非表示フリッカ
	} else if ( wFlickerType == 1 ) {
		if (nDispType == 1) {	//1:銘板
			// CB191 修正
			nBlink = 0;	// フリッカ無
		}
		if (nBlink == 1) {	// 表示/非表示・フリッカONの場合
			rect rClipOrg;
			rClipOrg = agsGS->agsUser.cliprect;
			ppdOrg->rBounds.Xmax+=1;
			ppdOrg->rBounds.Ymax+=1;
			PNLDispBak(pprwGlobal->getwnd(), agsGS, ppdOrg, pprwGlobal, prectFrame);
			ppdOrg->rBounds.Xmax-=1;
			ppdOrg->rBounds.Ymax-=1;
			clip_rect(agsGS,&rClipOrg);

			GsUnlockDctx( agsGS );
			return;
		}
		/// 指定色フリッカ 設定のないときはフリッカしない
	} else if ( wFlickerType == 2 ) {
		if (pnlBlink->nLineColor == 0 && pnlBlink->nLabelColor == 0 &&
			pnlBlink->nBackColor == 0 ) {
			ppdOrg->wFlickerIndex = 0;	// フリッカ無
		}
		/// 従来の図形フリッカ
	}else{
		/// 従来からのフリッカは反転色で図形全体描画
		if( sDispMode == agsXOR ){
			nXorNo   = 0xFF;
			nParaFill = 1;
		}
	}
	
	/*************************************************************************/
	/* 図形の描画 */
	switch(wShapeType){

		//////////////////////////////////////
		// 矩形
	case ACT_RECT:		
		if (wFlickerType == 2) {	// 指定色
			if (nBlink != 1) {						//初期色
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rBound,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
				} else {
					draw_rrect(agsGS, &rBound,
						pPnl->para.nRCutSize,pPnl->para.nRCut-1,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
				}
			} else {								//指定色
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rBound,
						wLineColorShape, pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
				} else {
					draw_rrect(agsGS, &rBound,
						pPnl->para.nRCutSize,pPnl->para.nRCut-1,
						wLineColorShape,pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
				}
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rBound,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
				} else {
					draw_rrect(agsGS, &rBound,
						pPnl->para.nRCutSize,pPnl->para.nRCut-1,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
				}
			}
		} else {	// 反転色
			/* NSV5:面取り指定のある場合はdraw_rrectを使用する */
			if(sDispMode == agsXOR){
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rBound,nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
				} else {
					draw_rrect(agsGS, &rBound,pPnl->para.nRCutSize,pPnl->para.nRCut-1,
						nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
				}
			} else {
				if( pPnl->para.nRCut == 0 ){
					draw_rect(agsGS, &rBound,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, sDispMode);
				} else {
//============================================================
// [NSV3 Porting] <Changing bounds of round rect to be drawn>
//============================================================
#ifndef _LINUX
					rBound.Xmax-=1;
					rBound.Xmin+=1;
					rBound.Ymax-=1;
					rBound.Ymin+=1;
#endif
					draw_rrect(agsGS, &rBound,
						pPnl->para.nRCutSize,pPnl->para.nRCut,
						pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, sDispMode);
				}
			}
		}
		break;

		//////////////////////////////////////
		// 円
	case ACT_OVAL:
		//===============================================================
		//[NSV3 Porting]:: drw gdc function call
		//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
		if (wFlickerType == 2) {
			if (nBlink != 1) {	//初期色
				draw_oval(agsGS, &rBound,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
			} else {			//指定色
				draw_oval(agsGS, &rBound,
					wLineColorShape, pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				draw_oval(agsGS, &rBound,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
			}
		} else {	// 反転色
			if(sDispMode == agsXOR){
				draw_oval(agsGS, &rBound,nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
			} else {
				draw_oval(agsGS, &rBound,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, sDispMode);
			}
		}
		break;

		//////////////////////////////////////
		// 直線
	case ACT_LINE:		// 直線
		if (wFlickerType == 2) {
			if (nBlink != 1) {	//初期色
				pen_color(agsGS,pPnl->para.nPenColor);
			} else {			//指定色
				pen_color(agsGS, wLineColorShape);
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				pen_color(agsGS,pPnl->para.nPenColor);
			}
		} else {	// 反転色
			if(sDispMode == agsXOR) {
				pen_color(agsGS,nXorNo);
			} else {
				pen_color(agsGS,pPnl->para.nPenColor);
			}
		}
		if(rB->Xmin == rB->Xmax){
			rBound.Xmin = rBound.Xmax;		// 00.8.8 補正
			rBound.Ymax++;					// 00.8.8 補正
		}
		if(rB->Ymin == rB->Ymax){
			rBound.Ymin = rBound.Ymax;		// 00.8.8 補正
			rBound.Xmax++;					// 00.8.8 補正
		}
		//===============================================================
		//[NSV3 Porting]:: drw gdc function call
		//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		if( (rBound.Xmin!=rBound.Xmax) && (rBound.Ymin!=rBound.Ymax) ){
			drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
		}
#endif
		if( PNLGetNsdVersion(pprwGlobal->getrunglobal()) >= 0x600 ){
			/* APT04-129:描画時にNS-Dと絵が一致しないのでNS-Dと同じ値とする */
			memcpy( &rBound, rB, sizeof(rect) );
		}
		if(pPnl->shape_data.data.is_line.nDirection==LINE_RIGHTDOWN){
			move_to(agsGS,rBound.Xmin,rBound.Ymin);
			line_to(agsGS,rBound.Xmax,rBound.Ymax);
		} else {
			move_to(agsGS,rBound.Xmin,rBound.Ymax);
			line_to(agsGS,rBound.Xmax,rBound.Ymin);
		}
		break;

		//////////////////////////////////////
		// 多角形
	case ACT_POLY:		// 多角形
		{
			poly pl;
			point pts[MAX_SHAPE_POINTS];
			pl.num_pts = pPnl->shape_data.data.is_poly.num_pts;
			pl.pts = pts;
			memcpy(pts,pPnl->shape_data.data.is_poly.pts,pPnl->shape_data.data.is_poly.num_pts*sizeof(point));
			offset_poly(&pl,rB->Xmin,rB->Ymin);
			if(pPnl->para.nShadow || pPnl->para.bPenWidth > 1)	// 2000.2.13
				map_poly(&pl,rB,&rBound);
			if(pPnl->para.nFill == -1){
				int i;
//===============================================================
//[NSV3 Porting]:: dwr_gdc funcction call
//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
				drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
				if (wFlickerType == 2) {
					if (nBlink != 1 && sDispMode != agsXOR) {	//初期色
						pen_color(agsGS,pPnl->para.nPenColor);
					} else {			//指定色
						pen_color(agsGS, wLineColorShape);
						// CB/237 修正　↓
						if (pnlBlink->nBackColor) {
							draw_poly(agsGS, &pl,
								wLineColorShape, pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
						}
						// CB/237 修正　↑
					}
				} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
					if (nBlink != 1) {
						pen_color(agsGS,pPnl->para.nPenColor);
					}
				} else {	// 反転色
					if(sDispMode == agsXOR) {
						pen_color(agsGS,nXorNo);
					} else {
						pen_color(agsGS,pPnl->para.nPenColor);
					}
				}
				move_to(agsGS,pts[0].X,pts[0].Y);
				for(i=1;i<pl.num_pts;i++){
					line_to(agsGS,pts[i].X,pts[i].Y);
				}
				line_to(agsGS,pts[0].X,pts[0].Y);
			} else {
				if (wFlickerType == 2) {
					if (nBlink != 1) {	//初期色
						draw_poly(agsGS, &pl,
							pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
					} else {			//指定色
						draw_poly(agsGS, &pl,
							wLineColorShape, pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
					}
				} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
					if (nBlink != 1) {
						draw_poly(agsGS, &pl,
							pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
					}
				} else {	// 反転色
					if(sDispMode == agsXOR){
						draw_poly(agsGS, &pl,nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
					} else {
						draw_poly(agsGS, &pl,
							pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, sDispMode);
					}
				}
			}
		}
		break;

		//////////////////////////////////////
		// 扇形

	case ACT_PIE:		// 扇形
		//===============================================================
		//[NSV3 Porting]:: dwr_gdc funcction call
		//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
		if (wFlickerType == 2) {	
			if (nBlink != 1) {	//初期色
				draw_pie(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
			} else {			//指定色
				draw_pie(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end,
					wLineColorShape, pPnl->para.wFgColor, wBackColorParts, 0, agsREP);
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				draw_pie(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, agsREP);
			}
		} else {	// 反転色
			if(sDispMode == agsXOR){
				draw_pie(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, nXorLine,nXorNo,nXorNo,nParaFill,agsXOR);
			} else {
				draw_pie(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end,
					pPnl->para.nPenColor,pPnl->para.wFgColor, pPnl->para.wBkColor, pPnl->para.nFill, sDispMode);
			}
		}
		break;

		//////////////////////////////////////
		// 円弧
	case ACT_ARC:		// 円弧
		//===============================================================
		//[NSV3 Porting]:: dwr_gdc funcction call
		//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
#endif
		if (wFlickerType == 2) {	
			if (nBlink != 1) {	//初期色
				draw_arc(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, pPnl->para.nPenColor, agsREP);
			} else {			//指定色
				draw_arc(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, wLineColorShape, agsREP);
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				draw_arc(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, pPnl->para.nPenColor, agsREP);
			}
		} else {	// 反転色
			if(sDispMode == agsXOR){
				draw_arc(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, nXorNo, agsXOR);
			} else {
				draw_arc(agsGS, &rBound,
					pPnl->shape_data.data.is_arc.bgn,pPnl->shape_data.data.is_arc.end, pPnl->para.nPenColor, sDispMode);
			}
		}
		break;


		//////////////////////////////////////
		// 連続直線
	case ACT_LINES:		// 連続直線
		{
//================================================
// [NSv3 Porting] To proper joinig of arrow lines for planio 236
//================================================		
#ifdef _LINUX
			agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X, NULL,CapNotLast, JoinBevel);
#endif/*_LINUX*/			
			poly pl;
			point pts[MAX_SHAPE_POINTS];
			int i;
			pl.num_pts = pPnl->shape_data.data.is_poly.num_pts;
			pl.pts = pts;
			memcpy(pts,pPnl->shape_data.data.is_poly.pts,pPnl->shape_data.data.is_poly.num_pts*sizeof(point));
			offset_poly(&pl,rB->Xmin,rB->Ymin);
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
			drw_gdc_sync( agsGS->drwctx() );
#endif
			if(pPnl->para.nShadow)
				map_poly(&pl,rB,&rBound);
#ifdef _LINUX
			if (wFlickerType == 2) {
				if (nBlink != 1) {	//初期色
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				} else {			//指定色
					draw_polyline(agsGS,&pl,(wLineColorShape+256), agsREP);
				}
			} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
				if (nBlink != 1) {
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				}
			} else {	// 反転色
				/* 色番号に[+256]すると連続直線を閉じない */
				if(sDispMode == agsXOR){
					draw_polyline(agsGS,&pl,(nXorNo+256),agsXOR);
				}else{
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256),sDispMode);
				}
			}
#else
			if(sDispMode == agsXOR) {
				pen_color(agsGS,nXorNo);
			} else {
				pen_color(agsGS,pPnl->para.nPenColor);
			}
			move_to(agsGS,pts[0].X,pts[0].Y);
			for(i=1;i<pl.num_pts;i++){
				line_to(agsGS,pts[i].X,pts[i].Y);
				// NSV5 1/4補完円描画 2003.07.17 T.Shimizu
				if( pPnl->para.bPenWidth>1 ){
					if( i+1 < pl.num_pts ){
						draw_Boldpoly( agsGS, &pts[i-1] );
					}
				}
			}
#endif
		}
//================================================
// [NSv3 Porting] To proper joinig of arrow lines for planio 236
//================================================	
#ifdef _LINUX
		agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X, NULL,NULL, NULL);
#endif
		break;

		//////////////////////////////////////
		// 矢印
	case ACT_ALLOW:		// NSV62:矢印
		poly  pl;
		point pts[3];
		point ptsTemp[6];
		short i;
		pl.num_pts = 3;
		pl.pts = pts;
		/* 描画モード設定 */
		if (wFlickerType == 2) {	
			if (nBlink != 1) {	//初期色
				pen_color(agsGS,pPnl->para.nPenColor);
			} else {			//指定色
				pen_color(agsGS, wLineColorShape);
			}
		} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
			if (nBlink != 1) {
				pen_color(agsGS,pPnl->para.nPenColor);
			}
		} else {	// 反転色
			if(sDispMode == agsXOR){
				pen_color(agsGS,nXorNo);
			}else{
				pen_color(agsGS,pPnl->para.nPenColor);
			}
		}
		//===============================================================
		//[NSV3 Porting]:: dwr_gdc funcction call
		//===============================================================
#ifdef _LINUX /* NSV4 HW描画とSW描画の問題の対策 2003.03.28 */
		if( (pPnl->shape_data.allow.pts[0].X!=pPnl->shape_data.allow.pts[1].X) &&
			(pPnl->shape_data.allow.pts[0].Y!=pPnl->shape_data.allow.pts[1].Y) ||
			(pPnl->shape_data.allow.nAllowStyle!=0) ){
			drw_gdc_sync( agsGS->drwctx() );		//[NSV3 Porting]: function call
		}
#endif
		/* 矢印の各座標は相対座標なので絶対座標を求める */
		memcpy( ptsTemp, pPnl->shape_data.allow.pts, sizeof(point)*6 );
		for( i=0 ; i<6 ; i++ ){
			ptsTemp[i].X += rB->Xmin;
			ptsTemp[i].Y += rB->Ymin;
		}

		move_to(agsGS,ptsTemp[0].X,ptsTemp[0].Y);		/* 直線描画 */
		line_to(agsGS,ptsTemp[1].X,ptsTemp[1].Y);
		pen_dash_win(agsGS,0);
//================================================
// [NSv3 Porting] To proper joinig of arrow lines according to NS V2 6.62
//================================================


		#ifdef _LINUX
						if(agsGS->agsUser.pensize.X>3){

						if(ptsTemp[0].Y== ptsTemp[1].Y){
							ptsTemp[0].X+=2;
							ptsTemp[1].X-=3;
						}

						if(ptsTemp[0].X== ptsTemp[1].X){
							ptsTemp[0].Y+=2;
							ptsTemp[1].Y-=3;
						}

						}

						else{
							if(ptsTemp[0].Y== ptsTemp[1].Y){

										ptsTemp[1].X-=1;

							}

							if(ptsTemp[0].X== ptsTemp[1].X){

										ptsTemp[1].Y-=1;


									}
							if(agsGS->agsUser.pensize.X==1){
								if(ptsTemp[0].Y== ptsTemp[1].Y){
									ptsTemp[2].X+=1;
									ptsTemp[2].Y+=1;
								}
								if(ptsTemp[0].X== ptsTemp[1].X){
									ptsTemp[2].X+=1;
									ptsTemp[2].Y+=1;
								}

							}

						}
		#endif

		if( pPnl->shape_data.allow.nAllowStyle & 0x1 ){	/* 始点側矢印 */
			pts[0] = ptsTemp[2];
			pts[1] = ptsTemp[0];
			pts[2] = ptsTemp[3];
#ifdef _LINUX
//================================================
// [NSv3 Porting] To proper joinig of arrow lines for defect 9686
//================================================
#ifdef _LINUX
			agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X, NULL,CapNotLast, JoinBevel);
#endif/*_LINUX*/			
			if (wFlickerType == 2) {
				if (nBlink != 1) {	//初期色
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				} else {			//指定色
					draw_polyline(agsGS,&pl,(wLineColorShape+256), agsREP);
				}
			} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
				if (nBlink != 1) {
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				}
			} else {	// 反転色
				/* 色番号に[+256]すると連続直線を閉じない */
				if(sDispMode == agsXOR){
					draw_polyline(agsGS,&pl,(nXorNo+256),agsXOR);
				}else{
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256),sDispMode);
				}
			}
#else
			/* 描画モード設定 */
			if (wFlickerType == 2) {
				if (nBlink != 1) {	//初期色
					pen_color(agsGS,pPnl->para.nPenColor);
				} else {			//指定色
					pen_color(agsGS, wLineColorShape);
				}
			} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
				if (nBlink != 1) {
					pen_color(agsGS,pPnl->para.nPenColor);
				}
			} else {	// 反転色
				if(sDispMode == agsXOR){
					pen_color(agsGS,nXorNo);
				}else{
					pen_color(agsGS,pPnl->para.nPenColor);
				}
			}

			move_to(agsGS,pts[0].X,pts[0].Y);
			for(i=1;i<pl.num_pts;i++){
				line_to(agsGS,pts[i].X,pts[i].Y);
				if( pPnl->para.bPenWidth>1 ){	// 1/4補完円描画
					if( i+1 < pl.num_pts ){
						draw_Boldpoly( agsGS, &pts[i-1] );
					}
				}
			}
#endif
		}
		if( pPnl->shape_data.allow.nAllowStyle & 0x2 ){	/* 終点側矢印 */
			pts[0] = ptsTemp[4];
			pts[1] = ptsTemp[1];
			pts[2] = ptsTemp[5];
#ifdef _LINUX
			if (wFlickerType == 2) {	
				if (nBlink != 1) {	//初期色
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				} else {			//指定色
					draw_polyline(agsGS,&pl,(wLineColorShape+256), agsREP);
				}
			} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
				if (nBlink != 1) {
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256), agsREP);
				}
			} else {	// 反転色
				/* 色番号に[+256]すると連続直線を閉じない */
				if(sDispMode == agsXOR){
					draw_polyline(agsGS,&pl,(nXorNo+256),agsXOR);
				}else{
					draw_polyline(agsGS,&pl,(pPnl->para.nPenColor+256),sDispMode);
				}
			}
#else
			/* 描画モード設定 */
			if (wFlickerType == 2) {	
				if (nBlink != 1) {	//初期色
					pen_color(agsGS,pPnl->para.nPenColor);
				} else {			//指定色
					pen_color(agsGS, wLineColorShape);
				}
			} else if (wFlickerType == 1) {	//　表示/非表示･フリッカOFFの場合
				if (nBlink != 1) {
					pen_color(agsGS,pPnl->para.nPenColor);
				}
			} else {	// 反転色
				if(sDispMode == agsXOR){
					pen_color(agsGS,nXorNo);
				}else{
					pen_color(agsGS,pPnl->para.nPenColor);
				}
			}
			move_to(agsGS,pts[0].X,pts[0].Y);
			for(i=1;i<pl.num_pts;i++){
				line_to(agsGS,pts[i].X,pts[i].Y);
				if( pPnl->para.bPenWidth>1 ){	// 1/4補完円描画
					if( i+1 < pl.num_pts ){
						draw_Boldpoly( agsGS, &pts[i-1] );
					}
				}
			}
#endif
		}
//================================================
// [NSv3 Porting] To proper joinig of arrow lines for defect 9686
//================================================
#ifdef _LINUX		
		agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X, NULL,NULL, NULL);
#endif/*_LINUX*/		
		break;
		default:
			break;
	}
	pen_dash_win(agsGS,0);
	pen_size(agsGS,0,0);

	if( sDispMode == agsXOR ){		// 2000.2.9 Bugfix
		drawing_mode(agsGS,agsREP);
	}
	
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.06.27
	GsUnlockDctx( agsGS );
#endif
}


/////////////////////////////////////////////////////////////////////////////////
// public


/**
* 背景を描画する関数です。
* @param HWND hWnd <BR>
*         I: ウインドウハンドル
* @param AGSWINDOW_SYS *agsGS <BR>
*         I: Genifaハンドル  <BR>
* @param PPANEL_DATA ppdOrg <BR>
*         I: 部品の情報
* @param PPANEL_RUN_WINDOW pprwGlobal <BR>
*         I:   ウィンドウ毎Ｇｌｏｂａｌ構造体のポインタ
* @param rect *prectFrame <BR>
*         I: フレームの矩形座標(ﾌﾚｰﾑでない場合NULL指定)  <BR>
*
* @return	none
* @see		PNLDispBak()
* @author	98-09-30    普家浩文
*
* @note	部品をNULLで渡した場合は、全エリア描画
*			2003.07.17 V5.0ﾀﾌﾞ無しﾌﾚｰﾑ背景付け対応でﾀﾌﾞ無しの場合の処理追加
* todo 1.	[NSV800] 性能改善 画像のファイル文字列をcharで扱う
*/
short GsUnlockDctxBack(AGSWINDOW_SYS *agsGS);

void WINAPI PNLDispBak(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
					   PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame)
{
	rect rectR = {0};
	rect rectR2 = {0};
	WORD wBackCol = 0;							//	背景色
	// todo 1. 
	char szFile[MAX_PATH+1];					//	ファイル名
	size_t sz = 0;
	_TCHAR *ptc = NULL, ptcWk[1] = {0};
	char szVectFileName[_MAX_PATH+1];
	szFile[0] = NULL;
	szVectFileName[0] = NULL;
	
#ifdef _LINUX
	WCHAR	szJPG[4] = {0};
	swprintf( szJPG, "JPG" );
#endif /*LINUX*/
	
	ASSERT(pprwGlobal != NULL);
	
	//	描画の直前で描画ハンドルを取得する
	PNLGetAgs(pprwGlobal);
	agsGS = pprwGlobal->getgsGlobal();
	if(agsGS==NULL) return;
	
	if ( ppdOrg != NULL )
	{
		/* DB5577:ﾎﾟｯﾌﾟｱｯﾌﾟ移動時の再描画で１ﾄﾞｯﾄ残る件修正→ﾃｽﾄﾗﾝとあわせた */
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		rectR.Xmax--;
		rectR.Ymax--;
		// 00.10.28 K.Konomi Frameにまたがっている部品の時
		if(prectFrame && (prectFrame->Xmin || prectFrame->Xmax || prectFrame->Ymin || prectFrame->Ymax)){
			rect r1;
			if(incept_rect(&rectR,prectFrame,&r1))
				memcpy(&rectR,&r1,sizeof(rect));
		}
	}
	else
	{
#ifdef _LINUX
		if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
			// タイトルバー付ポップアップ画面の時はclient areaを計算
			rectR.Xmin = GetSystemMetrics(SM_CXFRAME);
			rectR.Ymin = GetSystemMetrics(SM_CYMINIMIZED);
			rectR.Xmax = agsGS->rectClient.Xmax - (GetSystemMetrics(SM_CXFRAME)-1);
			rectR.Ymax = agsGS->rectClient.Ymax - GetSystemMetrics(SM_CYFRAME);
		}
		else{
			set_rect( &rectR, 0, 0, agsGS->rectClient.Xmax, agsGS->rectClient.Ymax );
		}
#else /*LINUX*/
		set_rect(&rectR, (short)pprwGlobal->getviewHscrollpos(),
			(short)pprwGlobal->getviewVscrollpos(), pprwGlobal->getchildclientwidth()
			pprwGlobal->getchildclientheight());
#endif /*LINUX*/
	}
	//	背景色で塗り潰し
	if(pprwGlobal->getpfgpage()){
		ptc = pprwGlobal->getpfgpage()->szDwgName;
	} else {
		ptc = ptcWk;
		ptcWk[0]=0;
	}
	SelectClipRgn(agsGS->hGenifaDC, NULL);
	clip_rect(agsGS, &rectR);
	BOOL bDispBack = TRUE;
#ifdef _LINUX
	BOOL bLocked = FALSE;
#endif
	
	/* 背景用画像指定無し・・・背景色で塗りつぶし */
	if( !pprwGlobal->getrunglobal()->getclearback() || ptc[0] == 0 ){
		// 2000.2.7 タブ付きフレーム処理を追加
		if(CheckFrameWithTab(agsGS,pprwGlobal,prectFrame,&rectR)){
			bDispBack = FALSE;
		} else {
#ifdef _LINUX
			// lock-unlockは部品単位で行う 00.10.31  0->1 off screen 処理する
			GsLockDctx( agsGS, 1, rectR.Xmin, rectR.Ymin, rectR.Xmax-rectR.Xmin+1, rectR.Ymax-rectR.Ymin+1 );
			bLocked = TRUE;
#endif
			if(pprwGlobal->getpfgpage())
				wBackCol = pprwGlobal->getpfgpage()->wBackCol;
			else
				wBackCol = 15;		// 白
			draw_rect(agsGS, &rectR, wBackCol, wBackCol, wBackCol, 0, agsREP);
#ifdef _LINUX
			GsUnlockDctxBack( agsGS );
			bLocked = FALSE;
			/* 実画面に表示する場合だけ改めて塗りつぶし描画を行う */
			if( agsGS->nRgn == 0 ){
				draw_rect(agsGS, &rectR, wBackCol, wBackCol, wBackCol, 0, agsREP);
			}
#endif
		}
	} else {
#ifdef _LINUX
		GsLockDctx( agsGS, 1, rectR.Xmin, rectR.Ymin, rectR.Xmax-rectR.Xmin+1, rectR.Ymax-rectR.Ymin+1 );
		bLocked = TRUE;
#endif
	}
	PNLSetWindowOrgEx( agsGS->hGenifaDC, 0, 0, NULL);
	
	if ( ptc[0] != 0  && bDispBack)
	{
#ifdef _LINUX
		GsLockDctx( agsGS, 1, rectR.Xmin, rectR.Ymin, rectR.Xmax-rectR.Xmin+1, rectR.Ymax-rectR.Ymin+1 );
		bLocked = TRUE;
#endif
		//	背景表示BMP
		push_graphics(agsGS);
		
		//	スクロール対応
		agsGS->rectClient.Xmin += (short)pprwGlobal->getviewHscrollpos();
		agsGS->rectClient.Ymin += (short)pprwGlobal->getviewVscrollpos();
		agsGS->rectClient.Xmax += (short)pprwGlobal->getviewHscrollpos();
		agsGS->rectClient.Ymax += (short)pprwGlobal->getviewVscrollpos();
		
#ifdef _LINUX
		CHAR szMC1[STRING_MAX_CHAR],szMC2[STRING_MAX_CHAR];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptc,
			-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
		
		// todo 1. fr1固定で渡す
		sprintf( szFile, "%s", FromPathCheck( szMC2, -1 ) );
		
#else /* _LINUX */
		_stprintf(szFile, TEXT("%s\\%s"), pprwGlobal->getrunglobal()->getprojectdatapath(), ptc);
#endif /* _LINUX */
		sz = lstrlen(ptc);
		if ( ptc[sz-1] == 'p' || ptc[sz-1] == 'P' )
		{
			
#ifdef _LINUX	/* 00.12.21 mod By Nakata Genではなく、ここでずらしておいてあげる */
			if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
				// タイトルバー付ポップアップ画面の時はclient areaを計算
				rectR2.Xmin = GetSystemMetrics(SM_CXFRAME);
				rectR2.Ymin = GetSystemMetrics(SM_CYMINIMIZED);
				rectR2.Xmax = rectR2.Xmin;
				rectR2.Ymax = rectR2.Ymin;
			} else {
				set_rect(&rectR2, 0, 0, 0, 0 );
			}
#else
			set_rect(&rectR2, -(short)pprwGlobal->getviewHscrollpos(),
				-(short)pprwGlobal->getviewVscrollpos(),
				-(short)pprwGlobal->getviewHscrollpos(),
				-(short)pprwGlobal->getviewVscrollpos());
#endif
			
#ifdef _UNICODE
			// Ver4 画像データをDMAPで保持する
			//===============================================================
			//[NSV3 Porting]:: Rectangle max bounds changes
			//===============================================================
			//[NSV3 Porting]
			rectR2.Xmax = agsGS->rectClient.Xmax;
			rectR2.Ymax = agsGS->rectClient.Ymax;
			DrawBmp_SaveMem(agsGS, szFile, &rectR2, IMG_DRAW_REALSIZE);
#else
			GetBitMapFileVir2(agsGS, szFile, &rectR2);
#endif
		}
		/* XXX */
#ifdef _LINUX
		else if(_tcsicmp(&ptc[sz-3],szJPG)==0)
#else /*LINUX*/
			else if(_tcsicmp(&ptc[sz-3],_T("JPG"))==0)
#endif /*LINUX*/
		{
#ifdef _LINUX	/* 00.12.21 mod By Nakata Genではなく、ここでずらしておいてあげる */
			if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
				// タイトルバー付ポップアップ画面の時はclient areaを計算
				rectR2.Xmin = GetSystemMetrics(SM_CXFRAME);
				rectR2.Ymin = GetSystemMetrics(SM_CYMINIMIZED);
				rectR2.Xmax = rectR2.Xmin;
				rectR2.Ymax = rectR2.Ymin;
			} else {
				set_rect(&rectR2, 0, 0, 0, 0 );
			}
#else
			set_rect(&rectR2, -(short)pprwGlobal->getviewHscrollpos(),
				-(short)pprwGlobal->getviewVscrollpos(),
				-(short)pprwGlobal->getviewHscrollpos(),
				-(short)pprwGlobal->getviewVscrollpos());
#endif
			
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
			//CEでは削除する
			// Ver4 画像データをDMAPで保持する
			DrawJpg_SaveMem( agsGS, szFile, &rectR2, IMG_DRAW_REALSIZE);
#endif
		}
#ifndef _LINUX /* OS-9ではGenEdit(dwg)未ｻﾎﾟｰﾄ */
		else
		{
			//	BMPでないGENSKETCH
			set_rect(&rectR2, 0, 0, 0, 0);
			if( (!pprwGlobal->getloaddwg() && LOAD_DWG( agsGS, szFile )) || pprwGlobal->getloaddwg() )
			{
				rect rectR3 = {0};
				SetPenDashMode(agsGS,1);		// 00.7.31 Bugfix
				pprwGlobal->setloaddwg(1);
				rectR3 = rectR;
				disp_dwg_scroll( agsGS, &agsGS->rectClient, &rectR3 );
			}
		}
#endif /*LINUX*/
		
		//	スクロール対応
		PNLSetWindowOrgEx( agsGS->hGenifaDC, 0, 0, NULL );
		agsGS->rectClient.Xmin -= (short)pprwGlobal->getviewHscrollpos();
		agsGS->rectClient.Ymin -= (short)pprwGlobal->getviewVscrollpos();
		agsGS->rectClient.Xmax -= (short)pprwGlobal->getviewHscrollpos();
		agsGS->rectClient.Ymax -= (short)pprwGlobal->getviewVscrollpos();
		pop_graphics(agsGS);
	}
	else
	{
		//	現在のグラフィック環境を正しくセットするため
		push_graphics(agsGS);
		pop_graphics(agsGS);
	}
	clip_rect(agsGS, &rectR);
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.06.27
	if(bLocked){
		GsUnlockDctx( agsGS );
	}
#endif
}


// MODULE   : PNLDispClip
// ABSTRACT : 背景画描画しない場合の図形エリアクリップ
// FUNCTION : none
// NOTE     : 部品をNULLで渡した場合は、全エリア
// RETURN   :
// CREATE   : 98-11-06    普家浩文
// UPDATE   : none
void WINAPI PNLDispClip(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame)
{
	rect rectR;
	
	ASSERT((ppdOrg != NULL) || (pprwGlobal != NULL));
	
	if ( ppdOrg != NULL )
	{
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		// 2000.2.17
		if(prectFrame &&
			(prectFrame->Xmin || prectFrame->Ymin || prectFrame->Xmax || prectFrame->Ymax)){		// Frameとの重なりでクリップする
			rect r;
			if(incept_rect(&rectR,prectFrame,&r)){
				memcpy(&rectR,&r,sizeof(rect));
			} else {
				memset(&rectR,0,sizeof(rect));		// 00.10.26 K.Konomi 完全にフレームの外
			}
		}
	}
	else
	{
		set_rect(&rectR, (short)pprwGlobal->getviewHscrollpos(),
			(short)pprwGlobal->getviewVscrollpos(), pprwGlobal->getchildclientwidth(),
			pprwGlobal->getchildclientheight());
	}
	clip_rect(agsGS, &rectR);
}

/////////////////////////////////////////////////////////////////////////////
/**
* IPSSDispShapeの説明（図形の表示チェックと描画関数呼び出し）\n
* 図形描画を行なうかどうか判定し、図形描画を行なう場合は描画関数を呼び出す\n
*
* @param void*				pHandle		I:部品ハンドル
* @param RECT*				r			I:描画矩形
* @param WORD				wShapeType	I:図形種別\n
* @param void*				pPnl		I:図形データ
* @param short				sDispMode	I:表示モード\n
*										  ( agsXOR, agsREP )
* @return なし
*
* @note マルチファンクションの図形描画 新規作成 \n
* @todo 1.	2007.09.12 フレーム内の多角形描画がおかしい。(2009/02/04 [NSV820] この修正入っていないのでテストランから処理反映)
*/
void IPSSDispShape( void* pHandle, RECT* r, WORD wShapeType, void* pPnl, short sDispMode )
{
	if( !pHandle ){
		return;
	}

	PPANEL_USER_DLL		pudData		= ( ( PPANEL_USER_DLL )pHandle );;
	PPANEL_RUN_GLOBAL	pprgGlobal	= pudData->getprgGlobal();;
	AGSWINDOW_SYS*		agsGS		= pudData->getprwGlobal()->getgsGlobal();;
	rect				rBounds		= {0};			// 描画矩形
	rect				rClip		= {0};			// クリップ矩形
	rect				rClipOrg	= {0};			// 元のクリップ矩形（クリップ解除に仕様）
	rect* prectFrame = pudData->getpFrame();		// フレームの矩形
	rect 				rBoundsTemp;				// NSV5:外接矩形一時保管用

	PNLRect2GenRect( r, &rBounds );

	// todo 1. フレーム矩形を考慮してクリップをかける
	rClip = rBounds;
	if( prectFrame ){
		// フレームからはみ出している場合、フレーム内に補正する
		if(rClip.Xmin < prectFrame->Xmin) rClip.Xmin = prectFrame->Xmin;
		if(rClip.Ymin < prectFrame->Ymin) rClip.Ymin = prectFrame->Ymin;
		if(rClip.Xmax > prectFrame->Xmax) rClip.Xmax = prectFrame->Xmax;
		if(rClip.Ymax > prectFrame->Ymax) rClip.Ymax = prectFrame->Ymax;
	}

	rClipOrg = agsGS->agsUser.cliprect;

	// フレーム再描画処理の修正
	if( prectFrame ){
		if(rClip.Xmin < rClipOrg.Xmin) rClip.Xmin = rClipOrg.Xmin;
		if(rClip.Ymin < rClipOrg.Ymin) rClip.Ymin = rClipOrg.Ymin;
		if(rClip.Xmax > rClipOrg.Xmax) rClip.Xmax = rClipOrg.Xmax;
		if(rClip.Ymax > rClipOrg.Ymax) rClip.Ymax = rClipOrg.Ymax;
	}

	// クリップ
	if( prectFrame ){
		clip_rect( agsGS, &rClip );
	}

	// 図形描画
	memcpy( &rBoundsTemp, &rBounds, sizeof(rect) );
	PNLDispShapeFunc( agsGS, &rBounds, wShapeType, ( PPANEL_SHAPE )pPnl, pudData->getprwGlobal(),
		sDispMode, pudData->getpdData(), pudData->getwnd(), pudData->getpFrame() );
	memcpy( &rBounds, &rBoundsTemp, sizeof(rect) );

	// クリップの解除
	if( prectFrame ){
		clip_rect( agsGS, &rClipOrg );
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLDispShapeの説明（図形の表示チェックと描画関数呼び出し）\n
* 図形描画を行なうかどうか判定し、図形描画を行なう場合は描画関数を呼び出す\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param PPANEL_DATA		ppdOrg		I:フレームの部品ヘッダ
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通構造体
* @param int				nType		I:描画オプション\n
*										  (0:変更、1:全体、2:重なり)
* @param WORD				nShapeType	I:図形種別\n
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param int				iIndex		I:部品配列位置
* @param short				sDispMode	I:表示モード
*
* @return なし
* @todo 1.	2008.07.17 [NSV810] NS15画面切換性能改善対応
*/
void PNLDispShape(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
				  PPANEL_RUN_GLOBAL pprgGlobal, int nType,WORD wShapeType,
				  rect *prectFrame, int iIndex,short sDispMode, long* plRet)
{
    PPANEL_SHAPE ppnlAct;	                	//  図形データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	WORD nChanged;
	int iRet = 0;
	rect rBounds,rClip,rClipOrg;
	rect rBoundsTemp;							// NSV5:外接矩形一時保管用
	int nX,nY;

	ASSERT(ppdOrg != NULL);

	//	表示チェック
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlShape;
	nChanged = ppdOrg->nChanged;			//	変化フラグ

	/* [NSV700] 2007.01.19 */
	/* 自分より下までを描画する場合は、抜ける */
	if( nType == IPPI_REFRESH_OVERLAP && ppnlAct->para.nUnder == 1 ){
		if( plRet ){ *plRet = RET_UNDER_DISP; }		
		return;
	}

	//	重なり時の再描画のときは変化フラグはそのまま
	if ( nType != IPPI_REFRESH_OVERLAP ){
		ppdOrg->nChanged = 0;				//	変化フラグOFF
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( nType == IPPI_REFRESH_OVERLAP && ppnlAct->para.nOverlap == 1 ){		
		return;
	}

	//	表示チェック
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlShape;

	if ( nType == DRAW_CHANGED && nChanged == 0 ){	//	変更箇所描画
		return;
	}

	//	描画の直前で描画ハンドルを取得する
	PNLGetAgs(pprgGlobal->getrunwindow());				//	Ver.1.00B	[256色モード高速化]
	agsGS = pprgGlobal->getrunwindow()->getgsGlobal();	//	Ver.1.00B	[256色モード高速化]

	ppdOrg->nDisped = 1;				//	表示中

	// 図形を描く
	rBounds	= ppdOrg->rBounds;				// 外形の座標取得
	rClip = rBounds;	// 2000.2.9 Bugfix
	if(prectFrame){	// inside frame
		nX = prectFrame->Xmin;
		nY = prectFrame->Ymin;
		rBounds.Xmin	+= nX;
		rBounds.Ymin	+= nY;
		rBounds.Xmax	+= nX;
		rBounds.Ymax	+= nY;
		rClip = rBounds;
		if(rClip.Xmin < prectFrame->Xmin) rClip.Xmin = prectFrame->Xmin;
		if(rClip.Ymin < prectFrame->Ymin) rClip.Ymin = prectFrame->Ymin;
		if(rClip.Xmax > prectFrame->Xmax) rClip.Xmax = prectFrame->Xmax;
		if(rClip.Ymax > prectFrame->Ymax) rClip.Ymax = prectFrame->Ymax;
	} else {
		nX = nY = 0;
	}

	rClipOrg = agsGS->agsUser.cliprect;
	// [SAKAUE_2000_07_13]
	// [フレーム再描画処理の修正]
	// [Begin]
	if((nType ==DRAW_FORCE || nType==DRAW_ALL) && prectFrame){
		if(rClip.Xmin < rClipOrg.Xmin) rClip.Xmin = rClipOrg.Xmin;
		if(rClip.Ymin < rClipOrg.Ymin) rClip.Ymin = rClipOrg.Ymin;
		if(rClip.Xmax > rClipOrg.Xmax) rClip.Xmax = rClipOrg.Xmax;
		if(rClip.Ymax > rClipOrg.Ymax) rClip.Ymax = rClipOrg.Ymax;
	}
	// [End]
	if ( nType == DRAW_CHANGED || prectFrame || nType == DRAW_OTHERS ){	//	変更箇所描画
		clip_rect(agsGS,&rClip);	// 2000.2.9 Bugfix
	}
	memcpy( &rBoundsTemp, &rBounds, sizeof(rect) );

	PNLDispShapeFunc(agsGS,&rBounds,wShapeType,ppnlAct,pprgGlobal->getrunwindow(),sDispMode, ppdOrg, hWnd, prectFrame);
	memcpy( &rBounds, &rBoundsTemp, sizeof(rect) );

	//	重なっている部分を再描画(自分より上層にいる部品のみ描画)
	if ( nType == DRAW_CHANGED){	//	変更箇所描画
		ppnlAct->para.nOverlap = 1;
		/// todo 1. [NSV810]NS15画面切換性能改善：重なり情報を渡す
		PNLDispAllPageRect(hWnd, pprgGlobal->getrunwindow(),agsGS, &rBounds, prectFrame,ppdOrg->pOverLapParts,iIndex+1);
		ppnlAct->para.nOverlap = 0;
	}


	//	フリッカ中なら
	if ((nType == IPPI_REFRESH_OVERLAP && ppdOrg->nBlink == 1) || (nType == DRAW_ALL && ppdOrg->nBlink == 1) ){	//  1:フリッカON
		PNLDispShapeFunc(agsGS,&rBounds,wShapeType,ppnlAct,pprgGlobal->getrunwindow(),agsXOR, ppdOrg, hWnd, prectFrame);
	}

	ppdOrg->nDisped = 0;				//	表示中ではない
	if ( nType == DRAW_CHANGED || prectFrame || nType == DRAW_OTHERS ){	//	変更箇所描画
		clip_rect(agsGS,&rClipOrg);	// 2000.2.9 Bugfix
	}
}
// MODULE   : PNLDisp
// ABSTRACT : １部品の表示
// FUNCTION : none
// NOTE     : この関数は再入する(表、フレーム)
// RETURN   :
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
long WINAPI PNLDisp(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
					PPANEL_RUN_GLOBAL pprgGlobal, int nType,
					rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY ,int iIndex)
{
	UINT i;
	IPPI_DRAW_PARTS idpDraw;
	PANEL_USER_DLL pudData;
	long lRet=0;
	BOOL bRet;
	xw::Rect winstat;//Linux poc matching call for hWnd->win.GetRect(winstat);
	//WIN_STATUS winstat;

	TRACE19(("PNLDisp:ppdOrg->wType=%d\n",ppdOrg->wType));
	switch (ppdOrg->wType) {
	case ACT_TABLE:				//  表動画
		PNLDispTable(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,NULL);
		break;
	case ACT_FRAME:				//  フレーム動画
		lRet = PNLDispFrame(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,NULL);
		break;
	case ACT_USER:				//  ユーザ定義動画
		PNLDispUser(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex);
		break;
	case ACT_TABLE_USER:		//  表USER動画
		PNLDispUserTable(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,NULL);
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		PNLDispShape(hWnd, agsGS, ppdOrg, pprgGlobal, nType,ppdOrg->wType, prectFrame, iIndex ,agsREP, &lRet);	/* [NSV700] 2007.01.19 lRet追加 */
		break;
	case ACT_GROUP:		// Group
		/// todo 1. SAP情報表示用に追加
		PNLDispDevInofo( hWnd, pprgGlobal->getrunwindow(), &ppdOrg->rBounds, prectFrame, wCellX, wCellY , ppdOrg->wID );
		break;
	default:
		pudData.setwnd(hWnd);
		pudData.setprwGlobal(pprgGlobal->getrunwindow());
		pudData.setprgGlobal(pprgGlobal);
		pudData.setpdData(ppdOrg);
		pudData.setpppdPage(pprgGlobal->getrunwindow()->getpdpage());
		pudData.setpFrame(prectFrame);
		pudData.setpdTable(ppdTable);
		pudData.setcellX(wCellX);
		pudData.setcellY(wCellY);
		idpDraw.hWnd = hWnd;
		PNLGenRect2Rect(  &ppdOrg->rBounds, &idpDraw.r );
		if(prectFrame){
			idpDraw.r.left += prectFrame->Xmin;
			idpDraw.r.top += prectFrame->Ymin;
			idpDraw.r.right += prectFrame->Xmin;
			idpDraw.r.bottom += prectFrame->Ymin;
			//===============================================================
			//[NSV3 Porting]:: window change for width and height
			//===============================================================
#ifdef _LINUX /* 画面範囲外の部品は描画しない 2000.11.28 */
			//win_get_win_status( &winstat, hWnd->win );
			hWnd->win.GetRect(winstat);		//[NSV3 Porting]
			if ( (long)winstat.width  < (long)(GFX_DIMEN)idpDraw.r.left ||
				(long)winstat.height < (long)(GFX_DIMEN)idpDraw.r.top  ){
				break;
			}
#endif
			if(iIndex & 0xffff0000)
				idpDraw.lDispIndex = iIndex;		// frame内は自分自身の番号をセット(B16-B31にはFrameの何番目かがセットされている)
			else
				idpDraw.lDispIndex = iIndex+1;		// table内は自分の次の番号をセット
		} else {
			idpDraw.lDispIndex = iIndex+1;		// frame,table以外は自分の次の番号をセット
		}
		pudData.setmessageType(nType);
		pudData.setlParam( (void*)&idpDraw );
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh != NULL ){
			idpDraw.hInst = pprgGlobal->getpartsdllinfoaddr(i)->hInstanceDll;
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh(
				&pudData, nType, &idpDraw, &lRet);
		}
		break;
	}
	return(lRet);
}

// MODULE   : PNLDispRect
// ABSTRACT : １部品の表示(表、フレーム内でも指定の矩形以外は描かない)
// FUNCTION : none
// NOTE     : この関数は再入する(表、フレーム)
// RETURN   :
// CREATE   : 99-03-20 K.Konomi
// UPDATE   : none
long WINAPI PNLDispRect(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg,
						PPANEL_RUN_GLOBAL pprgGlobal, int nType,
						rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY ,int iIndex,rect *rClip)
{
	UINT i;
	IPPI_DRAW_PARTS idpDraw;
	PANEL_USER_DLL pudData;
	long lRet=0;
	BOOL bRet;

	ASSERT(ppdOrg != NULL);

	TRACE19(("PNLDispRect:ppdOrg->wType=%d\n",ppdOrg->wType));
	switch (ppdOrg->wType) {
	case ACT_TABLE:				//  表動画
		lRet = PNLDispTable(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,rClip);
		break;
	case ACT_FRAME:				//  フレーム動画
		lRet = PNLDispFrame(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,rClip);
		break;
	case ACT_USER:				//  ユーザ定義動画
		PNLDispUser(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex);
		break;
	case ACT_TABLE_USER:		//  表USER動画
		PNLDispUserTable(hWnd, agsGS, ppdOrg, pprgGlobal, nType,
			prectFrame, ppdTable, wCellX, wCellY,iIndex,rClip);
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		PNLDispShape(hWnd, agsGS, ppdOrg, pprgGlobal, nType,ppdOrg->wType, prectFrame, iIndex ,agsREP, &lRet);	/* [NSV700] 2007.01.19 lRet追加 */
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		pudData.setwnd(hWnd);
		pudData.setprwGlobal(pprgGlobal->getrunwindow());
		pudData.setprgGlobal(pprgGlobal);
		pudData.setpdData(ppdOrg);
		pudData.setpppdPage(pprgGlobal->getrunwindow()->getpdpage());
		pudData.setpFrame(prectFrame);
		pudData.setpdTable(ppdTable);
		pudData.setcellX(wCellX);
		pudData.setcellY(wCellY);
		idpDraw.hWnd = hWnd;
		PNLGenRect2Rect(  &ppdOrg->rBounds, &idpDraw.r );
		if(prectFrame){
			idpDraw.r.left += prectFrame->Xmin;
			idpDraw.r.top += prectFrame->Ymin;
			idpDraw.r.right += prectFrame->Xmin;
			idpDraw.r.bottom += prectFrame->Ymin;
			if(iIndex & 0xffff0000)
				idpDraw.lDispIndex = iIndex;		// frame内は自分自身の番号をセット(B16-B31にはFrameの何番目かがセットされている)
			else
				idpDraw.lDispIndex = iIndex+1;		// table内は自分の次の番号をセット
		} else {
			idpDraw.lDispIndex = iIndex+1;		// frame,table以外は自分の次の番号をセット
		}
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh != NULL ){
			idpDraw.hInst = pprgGlobal->getpartsdllinfoaddr(i)->hInstanceDll;
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh(
				&pudData, nType, &idpDraw, &lRet);
		}
		break;
	}
	return( lRet );
}

/////////////////////////////////////////////////////////////////////////////
/**
*  MODULE   : PNLDispAllProj
*  ABSTRACT : 全部品の表示
*  FUNCTION : none
*  NOTE     :
*  RETURN   :
*  CREATE   : 98-09-30    普家浩文
*  UPDATE   : none
*/
void WINAPI PNLDispAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nType)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_WINDOW pprwGlobal;
	AGSWINDOW_SYS *agsGS=NULL;
	int i;
	int nInitEdit = 0;
	MSG mTemp;

	ASSERT(pprgGlobal != NULL);
	//	ウィンドウは１つ
	pprwGlobal = pprgGlobal->getrunwindow();
	if ( pprwGlobal == NULL )
		return;
	if ( pprwGlobal->getpageload() == 0 )			//	画面ロード済みフラグ
		return;
	if ( pprwGlobal->getondispok() == 0 )			//	描画OKでない
		return;
	pprgGlobal->setrunwindow(pprwGlobal);

	pprwGlobal->setondisp(1);				//	描画中

	//	描画ハンドルの取得
	if ( nType == DRAW_ALL )
		PNLGetAgs(pprwGlobal);

#ifdef CHK_TIM
	if ( nType == DRAW_ALL ){
		time_t			tTime;
		u_int32			tTick;
		_os_getime( &tTime, &tTick );
		tTick &= 0x0000FFFF;
		printf( "Start Draw <DRAW_ALL> (%ld.%03ld)\n", tTime%100000, tTick );
	}
#endif
	//	背景を塗り潰し
	if ( nType == DRAW_ALL )
		PNLDispBak(pprwGlobal->getwnd(), agsGS, NULL, pprwGlobal, NULL);
#ifdef _LINUX		// 00.10.28 K.Konomi PeekMessageのために画面のWindow handleをセット
	hWnd = pprwGlobal->getwnd();
#endif
	//	絵を描画
	pppdTemp = pprwGlobal->getpdpage();
	pprwGlobal->setmouseevent(0);
	if ( pppdTemp != NULL )
	{
		pprwGlobal->setclipframe( NULL );
		for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
		{
			pprwGlobal->incrementmouseevent();
			if( !pprwGlobal->getstoppeekmessage() && nType == DRAW_CHANGED && pprwGlobal->getmouseevent() == PEEK_EVENT_TIMES){
				pprwGlobal->setmouseevent(0);
				if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) )
					break;
			}
			if ( pppdTemp[i] == NULL )
				break;
			PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType,
				NULL, NULL, 0, 0,i);
		}
	}
#ifdef CHK_TIM
	if ( nType == DRAW_ALL ){
		time_t			tTime;
		u_int32			tTick;
		_os_getime( &tTime, &tTick );
		tTick &= 0x0000FFFF;
		printf( "End   Draw <DRAW_ALL> (%ld.%03ld)\n", tTime%100000, tTick );
	}
#endif

	pprwGlobal->setondisp(0);				//	描画終了
#ifdef _LINUX
	/*KIMURA 2000/10/14 タイトルバーにはみだす start*/
	/* タイトルバーがあるなら再描画する */
	if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
		extern void ChildDrawTitle(HWND, AGSWINDOW_SYS *, GFX_POS, GFX_POS, GFX_DIMEN, GFX_DIMEN);
		int cx, cy, ty;
		ty = GetSystemMetrics(SM_CYMINIMIZED);
		cy = pprwGlobal->getpfgpage()->nYScreen + ty;
		cy += GetSystemMetrics(SM_CYFRAME);
		cx = pprwGlobal->getpfgpage()->nXScreen;
		cx += GetSystemMetrics(SM_CXFRAME);
		cx += GetSystemMetrics(SM_CXFRAME);

		rect rclip;
		set_rect( &rclip, 0, 0, cx-1, ty-1 );
		GsLockDctx( pprwGlobal->getgsGlobal(), 1, 0, 0, cx, ty );

		clip_rect( pprwGlobal->getgsGlobal(), &rclip );
		ChildDrawTitle(pprwGlobal->getwnd(), pprwGlobal->getgsGlobal(), 0, 0, cx, cy);
		clip_rect( pprwGlobal->getgsGlobal(), NULL );

		GsUnlockDctx( pprwGlobal->getgsGlobal() );
	}
	/*KIMURA 2000/10/14 タイトルバーにはみだす end*/
#endif
}

/////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetDrawStatusの説明 \n
* 描画ステータスの取得\n
*
* @param	void*	pHandle		I:部品ハンドル
*
* @return	int : 描画ステータス
*
* @note 2009.01.22 [NSV820]画面切換高速化 *
*/
int	IPSSGetDrawStatus(void *pHandle)
{
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_USER_DLL		pudData		= NULL;
	PPANEL_RUN_WINDOW pprwGlobal;

	pudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = pudData->getprgGlobal();
	pprwGlobal = pprgGlobal->getrunwindow();

	if (NULL != pprwGlobal) {
		return(pprwGlobal->getDrawStatus());
	}else{
		return(DRAWSTATUS_NORMAL);
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLSetNextDrawStatusの説明 \n
* 描画ステータスの変更\n
*
* @note 2009.01.22 [NSV820]画面切換高速化 *
*/

void PNLSetNextDrawStatus( PPANEL_RUN_WINDOW pprwGlobal )
{
	int nDrawStutus = DRAWSTATUS_NORMAL;
	switch( pprwGlobal->getDrawStatus() ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:		//枠優先描画_1回目
		nDrawStutus = DRAWSTATUS_PREFERENCEDRAW_2ND;
		break;
	case DRAWSTATUS_PREFERENCEDRAW_2ND:		//枠優先描画_2回目
		nDrawStutus = DRAWSTATUS_NORMAL;
		break;
	case DRAWSTATUS_DRAW_1ST:				//一斉描画_1回目
		nDrawStutus = DRAWSTATUS_NORMAL;
		break;
	case DRAWSTATUS_POPUP_1ST:
		nDrawStutus = DRAWSTATUS_NORMAL;	//ポップアップ_1回目
		break;
	case DRAWSTATUS_SYSTEMPOPUP_1ST:
		nDrawStutus = DRAWSTATUS_NORMAL;	//システムポップアップ_1回目
		break;
	case DRAWSTATUS_PREFERENCEDRAW_FORCEUPDATE:
		nDrawStutus = DRAWSTATUS_PREFERENCEDRAW_2ND;
		break;
	default:
//	case DRAWSTATUS_NORMAL:
		return;
	}
	pprwGlobal->setDrawStatus(nDrawStutus);
}

/**
* 画面の全部品を描画する関数です \n
* @param HWND hWnd \n
* 			I: ウィンドウハンドル \n
* @param PPANEL_RUN_WINDOW pprwGlobal \n
* 			I: ウィンドウ毎Global構造体のポインタ \n
* @param int nType \n
* 			I: 描画タイプ (0:変化した部品のみ/1:全再描画) \n
* @param RECT *prectClip \n
* 			I: クリップ領域のポインタ \n
* @return void \n
*
* @see PNLReadReceive(),PNLChildWndProc(),etc \n
* @todo 1. 2008/07/15 [NSV810] NS15開発　画面性能改善対応処理組み込み
* @todo 2. 2008/08/25 [NSV810] NS15開発　先書きしないものを描かないようにする
* @todo 3. 2009.01.22 [NSV820]画面切換高速化
* @todo 4. 2013.06.26 [APT13-007] 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
*/
void WINAPI PNLDispAllPage( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, int nType, RECT *prectClip )
{
	PPANEL_DATA* pppdTemp			= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal	= NULL;
	AGSWINDOW_SYS *agsGS			= NULL;
	PANEL_DATA pdDummy				= {0};
	rect r							= {0};
	MSG mTemp						= {0};
	
	ASSERT(pprwGlobal != NULL);
	pprgGlobal = pprwGlobal->getrunglobal();
	pprgGlobal->setrunwindow(pprwGlobal);
	
	pprwGlobal->setondisp(1);				//	描画中
	
	///	全描画の場合、描画ハンドルの取得
	if ( nType == DRAW_ALL ) {
		PNLGetAgs(pprwGlobal);
	}

	if( pprwGlobal->getgsGlobal() ){
		if( pprwGlobal->getDrawStatus() != DRAWSTATUS_NORMAL ){
			// 初期表示時全描画となるため、変なところにクリップをかけない
			rect clipr;
			//===============================================================
			//[NSV3 Porting]:: set_rect changes
			//===============================================================
			set_rect( &clipr, 0, 0, pprwGlobal->getgsGlobal()->GetWidth(), pprwGlobal->getgsGlobal()->GetHeight());			//[NSV3 Porting]
			clip_rect( pprwGlobal->getgsGlobal(), &clipr );
			prectClip=NULL;
		 }
	}

	//	全描画のときは、クリップ領域をセットする
	if( prectClip != NULL ){
		PNLRect2GenRect( prectClip, &pdDummy.rBounds );
	}

	//	背景を塗り潰し
	if ( nType == DRAW_ALL ){
		if( prectClip != NULL ){
			PNLDispBak( pprwGlobal->getwnd(), agsGS, &pdDummy, pprwGlobal, NULL );
		}else{
			PNLDispBak( pprwGlobal->getwnd(), agsGS, NULL, pprwGlobal, NULL );
		}
	}

	//DRAW_PARTS_ONLYのとき、DRAW_ALLに戻す。
	if( nType == DRAW_PARTS_ONLY ){
		nType = DRAW_ALL;
	}
	
	hWnd = pprwGlobal->getwnd();
	pppdTemp = pprwGlobal->getpdpage();
	pprwGlobal->setmouseevent(0);

	// [性能改善2] 描画条件変更に通信無し描画優先を考慮する
	if ( ( pppdTemp != NULL ) &&
		 ( pprgGlobal->getcompletefirstdraw()			||		// 通信1ｻｲｸﾙ完了している
		   pprwGlobal->getpfgpage()->nDrawPreference	||		// 描画優先
		   pprwGlobal->getwindowid() 					||		// ポップアップウィンドウ
		   prectClip != NULL )									// 描画領域を指定しているとき(ポップアップウインドウを閉じたときの処理に関係する)
		)
	{
		pprwGlobal->setclipframe( NULL );
	
		SetStopPeekMessage ( FALSE );								// todo 4. APT13-007 PeekMessageによる中断フラグリセット
		TRACE19(("PNLDispAllPage:befor_for\n"));
		for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
		{
			TRACE19(("PNLDispAllPage:i=%d\n",i));
			pprwGlobal->incrementmouseevent();
			if( !pprwGlobal->getstoppeekmessage() && nType == DRAW_CHANGED && pprwGlobal->getmouseevent() == PEEK_EVENT_TIMES){
				pprwGlobal->setmouseevent(0);
				if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) ){
					// todo 4. APT13-007 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
					SetStopPeekMessage( TRUE );							//  PeekMessageによる中断フラグON
					break;
				}
			}
			if ( pppdTemp[i] == NULL ){
				break;
			}

			if( nType == DRAW_ALL && prectClip != NULL ){
				//	高速化のため、交わらない部分は表示にいかない
				if ( incept_rect(&pdDummy.rBounds, &pppdTemp[i]->rBounds, &r) == 0 ){
					TRACE19(("PNLDispAllPage:continue\n"));
					continue;
				}
			}
			
			pprwGlobal->setclip(prectClip);

			if( prectClip == NULL ){
				switch( pprwGlobal->getDrawStatus() ){
				case DRAWSTATUS_DRAW_1ST:
				case DRAWSTATUS_SYSTEMPOPUP_1ST:
				case DRAWSTATUS_POPUP_1ST:
					PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, DRAW_ALL, NULL, NULL, 0, 0 ,i);
					break;
				case DRAWSTATUS_PREFERENCEDRAW_1ST://枠優先描画1回目
				case DRAWSTATUS_PREFERENCEDRAW_FORCEUPDATE:
					if (pppdTemp[i]->nAtDraw) {
						/// 初回描画時は、先描き指定ありの部品のみ描画
						PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, DRAW_ALL, NULL, NULL, 0, 0 ,i);
					}
					break;
				case DRAWSTATUS_PREFERENCEDRAW_2ND://枠優先描画2回目
					// [NSV820]先書きしないもの、もしくは重なり情報があるもののみを描くようにする
					if ( !pppdTemp[i]->nAtDraw || (
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_PB  ||	//ONOFFボタン
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_PBW ||	// WORDボタン
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_PBC ||	// コマンドボタン
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_PL  ||	// Bitランプ
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_PLW ||	// WORDランプ
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_NUM ||	// 数値表示入力
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_STR ||	// 文字列表示入力
						pppdTemp[i]->ulSizeOfData == PARTSINDEX_MBL )	// マルチファンクション部品
					   ) {
						PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType, NULL, NULL, 0, 0 ,i);
					}
					break;
				default:
//				case DRAWSTATUS_NORMAL:
					PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType, NULL, NULL, 0, 0 ,i);
					break;
				}
			}else{
				PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, nType, NULL, NULL, 0, 0 ,i, &pdDummy.rBounds);
			}
		}
		// todo 4. APT13-007 画面切替を素早く繰り返すと、シートの部品が表示されないことがある件対策
		// PeekMessageによる中断フラグがONの場合、描画ステータスを更新しない
		if( GetStopPeekMessage() != TRUE ) {
			PNLSetNextDrawStatus( pprwGlobal );	///[NSV820]画面切換性能改善
		}
	}


#ifdef CHK_TIM
	if ( nType == DRAW_ALL ){
		time_t			tTime;
		u_int32			tTick;
		_os_getime( &tTime, &tTick );
		tTick &= 0x0000FFFF;
		printf( "End   Disp <DRAW_ALL> (%ld.%03ld)\n", tTime%100000, tTick );
	}
#endif
	
	pprwGlobal->setondisp(0);				//	描画終了
	
#ifdef _LINUX
	/* タイトルバーがあるなら再描画する */
	if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
		extern void ChildDrawTitle(HWND, AGSWINDOW_SYS *, GFX_POS, GFX_POS, GFX_DIMEN, GFX_DIMEN);
		int cx, cy, ty;
		ty = GetSystemMetrics(SM_CYMINIMIZED);
		cy = pprwGlobal->getpfgpage()->nYScreen + ty;
		cy += GetSystemMetrics(SM_CYFRAME);
		cx = pprwGlobal->getpfgpage()->nXScreen;
		cx += GetSystemMetrics(SM_CXFRAME);
		cx += GetSystemMetrics(SM_CXFRAME);

		rect rclip;
		set_rect( &rclip, 0, 0, cx-1, ty-1 );
		GsLockDctx( pprwGlobal->getgsGlobal(), 1, 0, 0, cx, ty );

		clip_rect( pprwGlobal->getgsGlobal(), &rclip );
		ChildDrawTitle(pprwGlobal->getwnd(), pprwGlobal->getgsGlobal(), 0, 0, cx, cy);
		clip_rect( pprwGlobal->getgsGlobal(), NULL );

		GsUnlockDctx( pprwGlobal->getgsGlobal() );
	}
#endif
	
	if( pprwGlobal->getgsGlobal() ){
		pprwGlobal->getgsGlobal()->do_offscreen = 1;
	}
}


//////////////////////////////////////////////////////////////////////////////
/**
* PNLDispInputString\n
* 数値・文字列入力中にキーボードから入力があり入力中文字列が変化した場合に\n
* 表示更新を行う\n
*
* @param	PPANEL_RUN_WINDOW	pprwGlobal		I : ウィンドウ別共通領域
* @param	PPANEL_DATA			ppdOrg			I : 入力中の部品のポインタ
* @param	rect				*prectFrame		I : フレーム矩形のポインタ
* @param	PPANEL_DATA			ppdTable		I : 表のポインタ
* @param	WORD				wCellX			I : 表内の横位置
* @param	WORD				wCellY			I : 表内の縦位置
* @param	short				nStatus			I : ステータス\n
*													(0=入力終了、1=入力中、2=入力中で変化無し)
*
* @return	無し\n
*
* @note NSV60:ﾃﾝﾎﾟﾗﾘ入力部品使用中はﾃﾝﾎﾟﾗﾘ入力部品に変化を伝えるフラグをONする
* @todo 1. 2005.06.24:NS5で数値入力後に通信ｴﾗｰでｼｽﾃﾑﾒﾆｭｰに切替えるときにﾛｯｸする不具合を修正
*/
void WINAPI PNLDispInputString(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
							   rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short nStatus)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	AGSWINDOW_SYS *agsGS=NULL;
	int nType;
	int nInitEdit = 0;
	short nTempChange = 1;			/* NSV6 */
	TCHAR szBuf[STRING_MAX_CHAR];	/* NSV6 */

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	nType = DRAW_ALL;
	/// todo 2005.06.24 入力中に通信ｴﾗｰが発生しｼｽﾃﾑﾒﾆｭｰ強制切替時、pprw開放される
	if( !pprwGlobal ) {
		return;
	}
	pprgGlobal = pprwGlobal->getrunglobal();
	if( !pprgGlobal || (pprgGlobal && !pprgGlobal->ischildrunwindow(pprwGlobal)) ) {
		return;					// pprwGlobalがなくなった場合、この後の処理継続できないため終了する。
	}

	pprgGlobal->setrunwindow(pprwGlobal);

	// NSV6:変化があったので入力中 or 入力終了
	if( nStatus == 2 ){	/* 何も無いところをﾀｯﾁした時はﾃﾝﾎﾟﾗﾘ入力変化無しとする */
		nTempChange = 0;
		nStatus = 1;
	}
	ppdOrg->nInput = nStatus;                     //  1:入力中(ラン)
	ppdOrg->nChanged = 1;

	pprwGlobal->setondisp(1);				//	描画中

	PNLGetAgs(pprwGlobal);
	//	Ver.1.00B	[256色モード高速化]	<---

	//	背景を塗り潰し
	//  入力中はちらつくのでやめる 2000.3.11
	/* nStatuc=0の時に背景描画矩形が１ドット大きいので補正 2001.06.28 T.Shimizu↓ */
#ifdef _LINUX
	if(nStatus == 0){
		ppdOrg->rBounds.Xmax -= 1;
		ppdOrg->rBounds.Ymax -= 1;
		PNLDispBak(pprwGlobal->getwnd(), agsGS, ppdOrg, pprwGlobal, prectFrame);
		ppdOrg->rBounds.Xmax += 1;
		ppdOrg->rBounds.Ymax += 1;
	}
	/* NSV6:ﾃﾝﾎﾟﾗﾘ入力中は入力中文字列情報をpprgGlobalに反映する */
	/*      （初期処理中は反映を行わない）                       */
	if( pprgGlobal->get_nTmpChange() != TMPCHG_INIT ){
		if( (pprgGlobal->get_nModeTemp(TMPTYPE_INPUT) == TMPIN_PARTS  ||
			pprgGlobal->get_nModeTemp(TMPTYPE_INPUT) == TMPIN_INPUT) &&
			nTempChange ){
			pprwGlobal->getinput(szBuf);
			_tcscpy( pprgGlobal->get_szTempInput(), szBuf );		/* 入力中文字列 */
			pprgGlobal->set_wCursor( pprwGlobal->getcursorpos() );	/* ｶｰｿﾙ位置 */
			pprgGlobal->set_nTmpChange( TMPCHG_INPUT );				/* 変化ﾌﾗｸﾞ */
		}
	}
#else
	if(nStatus == 0){
		PNLDispBak(pprwGlobal->getwnd(), agsGS, ppdOrg, pprwGlobal, prectFrame);
	}
	/* NSV6:ﾃﾝﾎﾟﾗﾘ入力中は入力中文字列情報をpprgGlobalに反映する */
	/*      （初期処理中は反映を行わない）                       */
	if( pprgGlobal->nTmpChange != TMPCHG_INIT ){
		if( (pprgGlobal->nModeInput == TMPIN_PARTS  ||
			pprgGlobal->nModeInput == TMPIN_INPUT) &&
			nTempChange ){
			_tcscpy( pprgGlobal->szTempInput, pprwGlobal->szInput );	/* 入力中文字列 */
			pprgGlobal->wCursor = pprwGlobal->wCursorPos;				/* ｶｰｿﾙ位置 */
			pprgGlobal->nTmpChange = TMPCHG_INPUT;						/* 変化ﾌﾗｸﾞ */
		}
	}
#endif
	/* nStatuc=0の時に背景描画矩形が１ドット大きいので補正 2001.06.28 T.Shimizu↑ */
	rect rectR;
	agsGS = pprwGlobal->getgsGlobal();
	if(agsGS == NULL){
		pprwGlobal->setondisp(0);				//	描画終了
		return;
	}
	if ( ppdOrg != NULL ){
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		rectR.Xmax--;
		rectR.Ymax--;
	} else {
		set_rect(&rectR, (short)pprwGlobal->getviewHscrollpos(),
			(short)pprwGlobal->getviewVscrollpos(), pprwGlobal->getchildclientwidth(),
			pprwGlobal->getchildclientheight());
	}
	clip_rect(agsGS, &rectR);

	pprwGlobal->setclipframe(pprwGlobal->getcursorframe());
	//	描画実行
	PNLDisp(pprwGlobal->getwnd(), agsGS, ppdOrg, pprgGlobal, nType,
		prectFrame, ppdTable, wCellX, wCellY,0);
	pprwGlobal->setclipframe(NULL);

	/* 変更フラグは描画したら落とす 2002.03.19 T.Shimizu */
	ppdOrg->nChanged = 0;

	pprwGlobal->setondisp(0);				//	描画終了
}

/**
* PNLDispPartsDrawの説明 \n
* 1部品の重なり描画処理。重なり描画情報に従って1部品を描画します。
*
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	PPANEL_DATA pData			 	I : 部品情報
* @param	int nDispHead				 	I : 自部品のすぐ上の重なり部品のZオーダー（配列番号）
* @param	int i						 	I : 重なり描画情報によるZオーダー（配列番号）
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note 	[NSV810]NS15画面切換性能改善：新規作成
*/
void PNLDispPartsDraw(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
					  AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
					  PPANEL_DATA pData, int nDispHead, int i, long lDispIndex )
{
	long 				lRet=0;
	PPANEL_RUN_GLOBAL 	pprgGlobal=NULL;
	rect 				rectR = {0};
	rect 				r1 = {0};;
	RECT 				prectClip = {0};;

	pprgGlobal = pprwGlobal->getrunglobal();

	PNLOffsetRect(prBounds, &rectR, prectFrame);
	/// 00.10.28 K.Konomi Frameにまたがっている部品の時
	if(prectFrame && (prectFrame->Xmin || prectFrame->Xmax || prectFrame->Ymin || prectFrame->Ymax)){
		if(incept_rect(&rectR,prectFrame,&r1)) {
			memcpy(&rectR,&r1,sizeof(rect));
		}
	}
	clip_rect(agsGS, &rectR);
	PNLGenRect2Rect( &rectR, &prectClip );
	pprwGlobal->setclip(&prectClip);

	switch(pData->wType){
	case ACT_TABLE:				//  表動画
	case ACT_TABLE_USER:
		lRet = PNLDispRect(hWnd, agsGS, pData, pprgGlobal, IPPI_REFRESH_OVERLAP,
			NULL, NULL, 0, 0 ,i,&rectR);
		break;
	case ACT_FRAME:				//  フレーム動画
		if( i == nDispHead ){
			lRet = PNLDispRect(hWnd, agsGS, pData, pprgGlobal, IPPI_REFRESH_OVERLAP,
				NULL, NULL, 0, 0 ,i+(lDispIndex & 0xffff0000),&rectR);
		}else{
			lRet = PNLDispRect(hWnd, agsGS, pData, pprgGlobal, IPPI_REFRESH_OVERLAP,
				NULL, NULL, 0, 0 ,i,&rectR);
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
		lRet = PNLDisp(hWnd, agsGS, pData, pprgGlobal, IPPI_REFRESH_OVERLAP,
			NULL, NULL, 0, 0 ,i);
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		lRet = PNLDisp(hWnd, agsGS, pData, pprgGlobal, IPPI_REFRESH_OVERLAP,
			NULL, NULL, 0, 0 ,i);
		break;
	}
}

/**
* PNLUnderDispOverlapDrawの説明 \n
* 自分より下に重なっている部品を重なり描画情報について描画を実施する
*
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	void *pOverlapRun			 	I : 部品の重なり情報[NSV810]NS15対応で追加
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note 	[NSV810]NS15画面切換性能改善：新規作成
*/
void PNLUnderDispOverlapDraw(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
						AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
						PPANEL_OVERLAP_PARTS_RUN pOverlapRun, long lDispIndex)
{
	PPANEL_DATA 		*pppdTemp = NULL;
	PPANEL_RUN_GLOBAL 	pprgGlobal = NULL;
	int 				nDispHead = 0,nDispMax = 0;
	int					i = 0,nIndex = 0;

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ) {
		return;
	}
	/// 自分より下を描画
	nDispHead = (int)pOverlapRun->pUnderOverlapArrayNo[0];
	nDispMax = pOverlapRun->wUnderOverlapNum + nDispHead;

	//	各部品の表示
	int j = 0;
	for ( i = nDispHead ; i < nDispMax ;i++, j++ ){
		nIndex = pOverlapRun->pUnderOverlapArrayNo[j];
		if ( pppdTemp[nIndex] == NULL ){
			break;
		}
		// 部品描画
		PNLDispPartsDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pppdTemp[nIndex], nDispHead, i, lDispIndex );
	}
}
/**
* PNLOnDispOverlapDrawの説明 \n
* 自分より上に重なっている部品を重なり描画情報について描画を実施する
*
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	void *pOverlapRun			 	I : 部品の重なり情報[NSV810]NS15対応で追加
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note 	[NSV810]NS15画面切換性能改善：新規作成
*/
void PNLOnDispOverlapDraw( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
						  AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
						  PPANEL_OVERLAP_PARTS_RUN pOverlapRun,	long lDispIndex)
{
	PPANEL_DATA 		*pppdTemp = NULL;
	PPANEL_RUN_GLOBAL 	pprgGlobal = NULL;
	int 				nDispHead = 0,nDispMax = 0;
	int					i = 0,nIndex = 0;

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ) {
		return;
	}
	nDispHead = (int)pOverlapRun->pOnOverlapArrayNo[0];
	nDispMax = pOverlapRun->wOnOverlapNum + nDispHead;

	//	各部品の表示
	int j = 0;
	for ( i = nDispHead ; i < nDispMax; i++, j++ )	{
		nIndex = pOverlapRun->pOnOverlapArrayNo[j];
		if ( pppdTemp[nIndex] == NULL ){
			break;
		}
		// 部品描画
		PNLDispPartsDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pppdTemp[nIndex], nDispHead, i,lDispIndex);
	}
}

/**
* PNLOnDispOverlapDrawAllの説明 \n
* 自分より上の画面について重なり描画処理を実施する
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	void *pOverlapRun			 	I : 部品の重なり情報[NSV810]NS15対応で追加
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note 	[NSV810]NS15画面切換性能改善：新規作成
*/
void PNLOnDispOverlapDrawAll( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
							 AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
							 PPANEL_OVERLAP_PARTS_RUN pOverlapRun,	long lDispIndex)
{
	PPANEL_DATA 		*pppdTemp	= NULL;
	PPANEL_RUN_GLOBAL 	pprgGlobal	= NULL;;
	int 				nDispHead = 0;
	rect 				rectR = {0};
	rect 				r = {0},r1 = {0};
	RECT 				prectClip = {0};

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ) {
		return;
	}

	// 自部品の描画インデックスから上を描画する
	nDispHead = pOverlapRun->nDispIndex;

	//	背景は塗り潰さないし(塗り潰してから呼ばれる)
	PNLOffsetRect(prBounds, &rectR, prectFrame);
	// フレームにまたがっている部品の時
	if( prectFrame && ( prectFrame->Xmin || prectFrame->Xmax || prectFrame->Ymin || prectFrame->Ymax ) ){
		if( incept_rect( &rectR,prectFrame,&r1 ) ){
			memcpy( &rectR, &r1, sizeof( rect ) );
		}
	}
	clip_rect( agsGS, &rectR );
	PNLGenRect2Rect( &rectR, &prectClip );

	//	自分より上の全部品について重なりを調べて描画させる
	for ( int i = nDispHead + 1; i < ( int )pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
		if ( pppdTemp[i] == NULL ){
			break;
		}
		//	交わらない部分は表示にいかない
		if ( incept_rect( &rectR, &pppdTemp[i]->rBounds, &r ) == 0 ){
			continue;
		}
		// 部品描画
		PNLDispPartsDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pppdTemp[i], nDispHead,i,lDispIndex);
	}
}


////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* PNLDispAllPageRectFastの説明 \n
* 自部品に対して、本当に重なっている部品の描画を行う \n
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	void *pOverlapParts			 	I : 部品の重なり情報[NSV810]NS15対応で追加
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note
* @todo 1. [NSV810]NS15画面切換性能改善：重なり部品情報が設定されていればその部品のみ処理する
*/
void WINAPI PNLDispAllPageRectFast(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
								   AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
								   PPANEL_OVERLAP_PARTS_RUN pOverlapRun,long lDispIndex)
{
	PPANEL_DATA 		*pppdTemp = NULL;
	PPANEL_RUN_GLOBAL 	pprgGlobal = NULL;
	rect 				r = {0};
	int 				nDispFlag = 0,nDispHead = 0,nMax = 0;
	rect 				rectR = {0};
	RECT 				prectClip = {0};
	long 				lRet = 0;
	int					i = 0;


	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	pprgGlobal->setrunwindow(pprwGlobal);

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ) {
		return;
	}

	// 自分より上を描画？
	if( ( lDispIndex & 0xffff ) > 0 ){
		if( pOverlapRun->nMaster ) {

			push_graphics(agsGS);
			// シート内の部品重なり描画処理
			if( pOverlapRun->wOnOverlapNum > 0 ) {
				// シート内の重なり描画を行う
				PNLOnDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			}

			// 上のシート、画面をすべて確認し描画する
			PNLOnDispOverlapDrawAll( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			pop_graphics(agsGS);

		} else {
			// 画面内の部品重なり描画処理
			if( pOverlapRun->wOnOverlapNum > 0 ) {
				// 画面上の重なり描画を行う
				push_graphics(agsGS);
				PNLOnDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
				pop_graphics(agsGS);
			} else {
				// 重なりがないのですぐ返る
			}
		}
	} else {

		// シート内の部品重なり描画処理
		if( pOverlapRun->nMaster ) {
			// シート内の自分より下の重なり描画を行う
			push_graphics(agsGS);
			if( pOverlapRun->wUnderOverlapNum > 0 ) {
				PNLUnderDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			}
			// 自分を描画する
			PNLDispPartsDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pppdTemp[pOverlapRun->nDispIndex], 0, pOverlapRun->nDispIndex, lDispIndex );

			if( pOverlapRun->wOnOverlapNum > 0 ) {
				PNLOnDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			}
			// 上のシート、画面をすべて確認し描画する
			PNLOnDispOverlapDrawAll( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			pop_graphics(agsGS);

		} else {
			push_graphics(agsGS);
			// 画面内の部品重なり描画処理
			if( pOverlapRun->wUnderOverlapNum > 0 ) {
				// 画面内の自分より下の重なり描画を行う
				PNLUnderDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			}
			// 自分を描画する
			PNLDispPartsDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pppdTemp[pOverlapRun->nDispIndex], 0, pOverlapRun->nDispIndex, lDispIndex );

			if( pOverlapRun->wOnOverlapNum > 0 ) {
				// 画面内の自分より上の重なり描画を行う
				PNLOnDispOverlapDraw( hWnd, pprwGlobal, agsGS, prBounds, prectFrame, pOverlapRun, lDispIndex);
			}
			pop_graphics(agsGS);
		}
	}

}

////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* PNLDispAllPageRectの説明 \n
* 指定矩形内全部品に対して、重なり描画要求を発行し描画する \n
* @param	HWND hWnd		 				I : ウィンドウハンドル
* @param	PPANEL_RUN_WINDOW pprwGlobal 	I : ウィンドウ情報構造体
* @param	AGSWINDOW_SYS *agsGS  			I : 描画ハンドル
* @param	rect *prBounds		  			I : 再描画矩形座標
* @param	rect *prectFrame	  			I : 部品が属する矩形範囲(フラーム外:NULL／フレーム内:フレーム座標)
* @param	void *pOverlapParts			 	I : 部品の重なり情報[NSV810]NS15対応で追加
* @param	long lDispIndex		  			I : 当該部品情報の配列番号(pprwGlobal->getpdpage()に属する配列番号)
* @return	NONE
* @note
* @todo 1. [NSV810]NS15画面切換性能改善：重なり部品情報が設定されていればその部品のみ処理する
*/
void WINAPI PNLDispAllPageRect(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
							   AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prectFrame,
							   void *pOverLapParts,	long lDispIndex)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	rect r;
	int 				i,nDispFlag,nDispHead;
	rect rectR;
	RECT prectClip;
	long lRet;
	PAGE_FILE_HEAD*	pPageHead = NULL;
	PPAGE_FILE_HEAD_OPTION_RUN pOptionR = NULL;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	pprgGlobal->setrunwindow(pprwGlobal);

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;

	if( prBounds == NULL )
		return;
	//===============================================================
	//[NSV3 Porting]:: rectangle bounds for width and height
	//===============================================================

#ifdef _LINUX /* 画面範囲外の領域は実施しない 2000.11.14 */
	// V30_DB_5078 Xmin,Yminがﾏｲﾅｽの時に符号付で比較できていない件修正 2002.12.06 T.Shimizu */
	if ( ((long)agsGS->GetWidth()  < (long)prBounds->Xmin) &&					//[NSV3 Porting]
		 ((long)agsGS->GetWidth()  < (long)prBounds->Xmax) ||
		 ((long)agsGS->GetHeight() < (long)prBounds->Ymin )&&
		 ((long)agsGS->GetHeight() < (long)prBounds->Ymax )){
		return;
	}
#endif

	// [NSV810]NS15画面切換性能改善：重なり部品情報がある場合、その情報に従って高速に描画する
	// 表、フレーム内部品については重なり描画情報を無視する
	PPANEL_OVERLAP_PARTS_RUN pOverRun = ( PPANEL_OVERLAP_PARTS_RUN )pOverLapParts;
	PPANEL_DATA *pppData = pprwGlobal->getpdpage();
	if( !pppData ){
		return;
	}

	// 重なり描画の状態によって重なり描画処理を分ける
	pPageHead = pprwGlobal->getpfgpage();
	if ( NULL == pPageHead ) {
		return;
	}
	pOptionR = pPageHead->pOptionRun;

	// 背景から全て描画する場合にシートが一つでも設定されていた場合、
	// シート同士の重なり情報については現状関連が不明なため、背景から重なりを調べて全て描画する
	if( !( pppData[0]->nMaster && lDispIndex == 0 ) ){
		if (  pOverRun && pOptionR ) {
			if ( !pOverRun->nTable && !pOverRun->nFrame && !pOptionR->nOverDrawType ) {
				PNLDispAllPageRectFast( hWnd, pprwGlobal, agsGS, prBounds, prectFrame,
					(PPANEL_OVERLAP_PARTS_RUN)pOverLapParts, lDispIndex);
				return;
			}
		}
	}

	//	各部品の表示check
	PNLOffsetRect(prBounds, &rectR, prectFrame);
	nDispFlag = 0;
	// nDispHead: B0-B15=全体のindex B16-B31=Frame内のindex
	for ( i = ( lDispIndex & 0xffff ) ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		//	交わらない部分は表示にいかない
		if ( incept_rect(&rectR,&pppdTemp[i]->rBounds, &r) == 0 ){
			continue;
		}
		nDispFlag = 1;
		break;
	}
	if(!nDispFlag) return;		// 何も交わっていない
	nDispHead = i;

	push_graphics(agsGS);

	//	背景は塗り潰さないし(塗り潰してから呼ばれる)
	PNLOffsetRect(prBounds, &rectR, prectFrame);
	// 00.10.28 K.Konomi Frameにまたがっている部品の時
	if(prectFrame && (prectFrame->Xmin || prectFrame->Xmax || prectFrame->Ymin || prectFrame->Ymax)){
		rect r1;
		if(incept_rect(&rectR,prectFrame,&r1))
			memcpy(&rectR,&r1,sizeof(rect));
	}
	clip_rect(agsGS, &rectR);
	PNLGenRect2Rect( &rectR, &prectClip );

	//	各部品の表示
	for ( i = nDispHead ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;

		//	交わらない部分は表示にいかない
		if ( incept_rect(&rectR,&pppdTemp[i]->rBounds, &r) == 0 ){
			continue;
		}
		pprwGlobal->setclip(&prectClip);
		switch(pppdTemp[i]->wType){
		case ACT_TABLE:				//  表動画
		case ACT_TABLE_USER:		//  表USER動画
			lRet = PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, IPPI_REFRESH_OVERLAP,
				NULL, NULL, 0, 0 ,i,&rectR);
			if( lRet == RET_UNDER_DISP ){
				pop_graphics(agsGS);
				return;
			}
			break;
		case ACT_FRAME:				//  フレーム動画
			if( i == nDispHead ){
				lRet = PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, IPPI_REFRESH_OVERLAP,
					NULL, NULL, 0, 0 ,i+(lDispIndex & 0xffff0000),&rectR);
			}else{
				lRet = PNLDispRect(hWnd, agsGS, pppdTemp[i], pprgGlobal, IPPI_REFRESH_OVERLAP,
					NULL, NULL, 0, 0 ,i,&rectR);
			}
			/* NSV6:重なり再描画終了ﾁｪｯｸ */
			if( lRet == RET_UNDER_DISP ){
				pop_graphics(agsGS);
				return;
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
			/* [NSV700] 2007.01.19 */
			/* 戻り値を取得し、自部品より下を描画した場合は抜ける */
			lRet = PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, IPPI_REFRESH_OVERLAP,
				NULL, NULL, 0, 0 ,i);
			if( lRet == RET_UNDER_DISP ){
				pop_graphics(agsGS);
				return;
			}
			break;
		case ACT_GROUP:		// Group
			break;
		default:
			lRet = PNLDisp(hWnd, agsGS, pppdTemp[i], pprgGlobal, IPPI_REFRESH_OVERLAP,
				NULL, NULL, 0, 0 ,i);
			/* NSV6:重なり再描画終了ﾁｪｯｸ */
			if( lRet == RET_UNDER_DISP ){
				pop_graphics(agsGS);
				return;
			}
			break;
		}
	}

	pop_graphics(agsGS);
}

// MODULE   : PNLGetAgs
// ABSTRACT : GENIFA描画ハンドルの取得
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 99-01-12    普家浩文
// UPDATE   : none
void WINAPI PNLGetAgs(PPANEL_RUN_WINDOW pprwGlobal)
{
	_TCHAR *ptc;
	size_t sz;
	AGSWINDOW_SYS *agsGS;

	ASSERT(pprwGlobal != NULL);

	if ( pprwGlobal->getgsGlobal() != NULL ){
		if(pprwGlobal->getpfgpage()){
			ptc = pprwGlobal->getpfgpage()->szDwgName;
			if ( ptc[0] != 0 ){
				//	背景表示BMP
				sz = lstrlen(ptc);
#ifndef _LINUX
				if ( ptc[sz-1] != 'p' && ptc[sz-1] != 'P' ){
					if( pprwGlobal->getinitedit() != 1 ){
						pprwGlobal->setinitedit(1);
						init_edit( pprwGlobal->getgsGlobal() );
					}
				}
#endif /*LINUX*/
			}
		}
		pprwGlobal->getgsGlobal()->agsUser.localorigin.X = (short)pprwGlobal->getviewHscrollpos();
		pprwGlobal->getgsGlobal()->agsUser.localorigin.Y = (short)pprwGlobal->getviewVscrollpos();
		PNLSetWindowOrgEx( pprwGlobal->getgsGlobal()->hGenifaDC, (short)pprwGlobal->getviewHscrollpos(),
			(short)pprwGlobal->getviewVscrollpos() , NULL );

		return;
	}
	agsGS = begin_paint( pprwGlobal->getwnd(),
		pprwGlobal->getrunglobal()->getpanelinstance(), "" );
#ifdef _LINUX 	/* begin_paintに失敗したら戻る 2000.11.15 */
	if ( agsGS == NULL ){
		return;
	}
#endif
	if(pprwGlobal->getpfgpage()){
		ptc = pprwGlobal->getpfgpage()->szDwgName;
		if ( ptc[0] != 0 ){
			//	背景表示BMP
			sz = lstrlen(ptc);
#ifndef _LINUX
			if ( ptc[sz-1] != 'p' && ptc[sz-1] != 'P' ){
				pprwGlobal->setinitedit(1);
				init_edit( agsGS );
			}
#endif /*LINUX*/
		}
	}
	//	ウィンドウスクロール対応
	agsGS->agsUser.localorigin.X = (short)pprwGlobal->getviewHscrollpos();
	agsGS->agsUser.localorigin.Y = (short)pprwGlobal->getviewVscrollpos();
	PNLSetWindowOrgEx( agsGS->hGenifaDC, (short)pprwGlobal->getviewHscrollpos(),
		(short)pprwGlobal->getviewVscrollpos() , NULL );

	push_graphics(agsGS);
	pop_graphics(agsGS);

	pprwGlobal->setgsGlobal(agsGS);
}



// MODULE   : PNLReleaseAgs
// ABSTRACT : GENIFA描画ハンドルの開放
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 99-01-12    普家浩文
// UPDATE   : none
void WINAPI PNLReleaseAgs(PPANEL_RUN_WINDOW pprwGlobal)
{
	ASSERT(pprwGlobal != NULL);

	if ( pprwGlobal->getgsGlobal() == NULL )
		return;

	PNLSetWindowOrgEx( pprwGlobal->getgsGlobal()->hGenifaDC, 0 , 0 , NULL );
#ifndef _LINUX  /* GenEdit無し／begin_paint-end_paintは画面切換時のみ */
	if ( pprwGlobal->getinitedit() != 0 )
		end_edit(pprwGlobal->getgsGlobal());
	end_paint(pprwGlobal->getgsGlobal());
	pprwGlobal->setgsGlobal(NULL);
#endif /*LINUX*/
	pprwGlobal->setinitedit(0);
}
//////////////////////////////////////////////////////////////////////////////
/**
* 指定されたグループのデバイスライブラリフラグの取得を行う関数です。 \n
*
* @param int nGroupID			I:  グループID
* @param PPANEL_DATA *pData	I:  動画データの先頭ポインタ
* @param int *iIndex			O:  見つかった配列番号を返す
*
* @return PPANEL_DATA  != NULL SAP部品動画情報
*		 	    		== NULL 見つからなかった
* @see PNLDispDevInofo()
* @todo 2008.02.13 [NSV7003] ﾌﾚｰﾑ表の後にSAPが設定されている場合ｱﾄﾞﾚｽ表示できない件修正
* @note 2007.03.17 [NSV700] SAP改善(SAP通信設定情報表示で追加)
*/
static PPANEL_DATA SearchSAPLibrary(int nGroupID,PPANEL_DATA *pData,int *iIndex)
{
	int	i;
	PPANEL_DATA pppdSap=NULL;			/// 動画データ構造体(SAP用動画)

	if( !pData ){ return NULL; }

	/// 画面上に表示する部品すべて確認する
	for( i = 0; pData[i] != NULL; i++ ){
		/// 表内部の検索
		if( ( pData[i]->wType == ACT_TABLE ) ||
			( pData[i]->wType == ACT_TABLE_USER ) ){
			PPANEL_DATA *pDataWK = pData[i]->pnlContents.ppnlTable->pppnldataCell;
			if( pDataWK != NULL ){
				/// todo 1. 表の場合、表中も検索する
				pppdSap = SearchSAPLibrary( nGroupID,pDataWK,iIndex );
				if( pppdSap ) { return pppdSap; }
			}
		}
		/// フレーム内の検索
		else if( pData[i]->wType == ACT_FRAME ){
			PPANEL_DATA **pDataWKArray = pData[i]->pnlContents.ppnlFrame->ppppnldataCell;
			if( pDataWKArray ){
				short l;
				for( l=0; l<pData[i]->pnlContents.ppnlFrame->wPageMax; l++ ){
					PPANEL_DATA *pDataWK = pDataWKArray[ l ];
					if( pDataWK ){
						/// todo 2. フレームの場合、フレーム中も検索する
						pppdSap = SearchSAPLibrary( nGroupID,pDataWK,iIndex );
						if( pppdSap ) { return pppdSap; }
					}
				}
			}
		}
		if(pData[i]->wType == ACT_GROUP){
			continue;
		}else if(pData[i]->wTableID == nGroupID){
#ifdef _LINUX
			CHAR szMC[STRING_MAX_CHAR+1];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pData[i]->szPartsName,
				-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
			if( strcmp(szMC,"DEV") == 0){
#else /*LINUX*/
			if(_tcscmp(pData[i]->szPartsName, _T("DEV")) == 0){
#endif /*LINUX*/
				/// SAPフラグがON
				*iIndex=i;				/// 見つかった配列番号を返す
				return pData[i];		///	自分のデータ
			}
		}
	}
	return NULL;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定されたグループにSAP有無を調べてSAPがあればSAP情報を表示する関数です。 \n
*
* @param HWND hWnd 					I : ウィンドウハンドル
* @param int nType						I : 描画方法
* @param PPANEL_RUN_WINDOW	pprwGlobal	I : ウィンドウ別共通領域
* @param rect *prBounds				I : 矩形情報（グループ）
* @param rect *prectFrame				I : フレーム矩形情報
* @param WORD wCellX					I : 表セルX座標
* @param WORD wCellY					I : 表セルY座標
* @param int nGroupID					I : グループID\n
* @return NONE
* @see PNLDisp(),PNLDispRect()
* @note 2007.03.17 [NSV700] SAP改善(SAP通信設定情報表示で追加)
*
*/
void WINAPI PNLDispDevInofo( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
	rect *prBounds, rect *prectFrame, WORD wCellX, WORD wCellY , int nGroupID )
{
	PPANEL_DATA *pppdTemp=NULL;			/// 動画データ構造体(各部品毎)
	PPANEL_DATA pppdSap=NULL;			/// 動画データ構造体(SAP用動画)
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	IPPI_DRAW_PARTS idpDraw={0};
	PANEL_USER_DLL pudData;
	int 	iIndex=0;
	int 	i;
	long	lRet = 0;
	
	/// パラメータの確認
	if (hWnd == NULL)	{return;}
	if (pprwGlobal == NULL)	{return;}

	pprgGlobal = pprwGlobal->getrunglobal();
	if (pprgGlobal == NULL)	{return;}

	/// キャプションモード（アドレス表示）か確認
	if (pprgGlobal->getcaption() == 0 ) {
		return;					/// 通常表示なので処理せずに抜ける
	}
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ) {return;}

	/// SAPライブラリを検索し、最初に見つかったSAP部品情報を返す
	pppdSap = SearchSAPLibrary( nGroupID,pppdTemp,&iIndex );
	if( pppdSap ) {
		/// SAPアドレス表示を行う。各種パラメータをセット
		pudData.setwnd(hWnd);
		pudData.setprwGlobal(pprgGlobal->getrunwindow());
		pudData.setprgGlobal(pprgGlobal);
		pudData.setpdData(pppdSap);
		pudData.setpppdPage(pprgGlobal->getrunwindow()->getpdpage());
		pudData.setpFrame(prectFrame);
		pudData.setpdTable(NULL);
		pudData.setcellX(wCellX);
		pudData.setcellY(wCellY);
		/// 部品描画情報をセットする
		idpDraw.hWnd = hWnd;
		/// 部品描画矩形情報をセットする
		idpDraw.r.left = prBounds->Xmin;
		idpDraw.r.top = prBounds->Ymin;
		idpDraw.r.right = prBounds->Xmax;
		idpDraw.r.bottom = prBounds->Ymax;
		if(prectFrame){
			/// 部品描画矩形情報をセットする
			idpDraw.r.left += prectFrame->Xmin;
			idpDraw.r.top += prectFrame->Ymin;
			idpDraw.r.right += prectFrame->Xmax;
			idpDraw.r.bottom += prectFrame->Ymax;
			if(iIndex & 0xffff0000)
				idpDraw.lDispIndex = iIndex;		// frame内は自分自身の番号をセット(B16-B31にはFrameの何番目かがセットされている)
			else
				idpDraw.lDispIndex = iIndex+1;		// table内は自分の次の番号をセット
		} else {
			idpDraw.lDispIndex = iIndex+1;			// frame,table以外は自分の次の番号をセット
		}
		/// OnRefreshコマンドでSAP部品で描画させる(IPPI_REFRESH_DRAW_DEVICEは新規追加)
		i = pppdSap->ulSizeOfData;					// ここにDLL index no.がセットされている
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh != NULL ){
			idpDraw.hInst = pprgGlobal->getpartsdllinfoaddr(i)->hInstanceDll;
			pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnRefresh(
				&pudData, IPPI_REFRESH_DRAW_DEVICE, &idpDraw, &lRet);
		}
	}

	return ;
}
