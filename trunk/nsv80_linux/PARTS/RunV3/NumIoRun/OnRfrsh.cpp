//#define DRW_TIME
//	@(h) OnRfrsh.cpp  		   ver 2.00 ( '01.07.26 T.Baba )
//	@(h) OnRfrsh.cpp  [Nakata_2001_04_13 Float範囲チェック処理追加]
//	@(h) OnRfrsh.cpp  		   ver 1.01 ( '01.02.06 S.Nakata )
//	@(h) OnRfrsh.cpp  [SAKAUE_2000_10_07 short型のnDataに入れた時点で32767以上はマイナス,dDataの値を直接変換するように修正する]
//	@(h) OnRfrsh.cpp  [SAKAUE_2000_08_28 ユニット単位文字が表示できるように修正]
//	@(h) OnRfrsh.cpp  [SAKAUE_2000_08_28 数値から文字列への変換で%dに対して実数データ(dData)を渡していた件を修正]
//	@(h) OnRfrsh.cpp
//	@(s) 
//		数値表示＆入力部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		数値表示＆入力部品に関するOnCommand関数群を集めたものである。
//

/* 修正履歴: KIMURA 2000/10/03 プラス値を入力したあとマイナス値を入力するとごみが残る*/
/* 修正履歴: NAKATA 2000/12/15 実数データとしてOKかどうかの判定追加	*/
/* 修正履歴: NAKATA 2001/02/06 V1.01BCD小数点対応	*/
/* 修正履歴: NAKATA 2001/04/13 Realの処理でFloat変数キャスト時にFloat範囲を超えた場合エラーとするように修正	*/
/* 修正履歴: t.baba 2001/07/26 V2.0 対応 (アドレス表示機能改善、テンポラリ入力対応、画面切替機能改善 */


#include "partscommoninclude.h"
#include "_NumIo.h"
//#include "LIMITS.H"
#include "COLOR.h"
#include "NumIoRun.h"
#include <float.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//#include "extfont.h"
//Added by langxj 2006.12.31 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.31 <---
#ifdef _LINUX
static BOOL DrawParts( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
int WINAPI IPSSGetInputMode(void *);

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   数値表示＆入力部品のフリッカ表示を行なう\n
*   NSV5:入力時にカーソルを"_"では無く直線描画するように変更\n
*        制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	NUM_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	int		nType = 0;
	int		iRet = 1;
	int		nFlickerType = 0;
	RECT	rBounds;
	RECT	rectFrame;
	RECT	rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	PPANEL_NUM_RUN partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

	// 表示したときだけフリッカ			// 2000.2.3
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 1 &&
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDispAll) == 1 ){
		if(partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(LPTSTR)partsData->szLibName,0);
		}
		 if( iRet != 1 ){ 
		 	return TRUE;
		 }
		 	
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nEdgef)? partsData->bEdgeColor:-1);

		nFlickerType = IPSSGetFlickerType( pHandle, partsData->wFlickerIndex );
		partsData->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;

		switch( nFlickerType ) {
		case FLICKER_REVERSECOLOR:    //色を反転して表示
			FlickerReverseColor(pHandle,agsGS,&rBounds, &rIn, &rectFrame, nType);
			break;
		case FLICKER_DISPLAYPARTS:		//表示/非表示でフリッカ
			FlickerDisplayParts(pHandle, lParam, pResult, agsGS, &rBounds, &rIn, &rectFrame, nType);
			break;
		case FLICKER_SPECIFYCOLOR:    // 指定色でフリッカ
			FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rectFrame);
			break;
		default:
			break;
		}
		// todo 1 
		if( ( nFlickerType != FLICKER_REVERSECOLOR &&
		( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
				partsData->nOverlap = 1;
				PIPPI_DRAW_PARTS pidpDraw = ( IPPI_DRAW_PARTS* )lParam;
				IPSSDispAllPageRect( pHandle,  &rBounds, &rectFrame, pidpDraw->lDispIndex );
				partsData->nOverlap = 0;
		}
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   数値表示＆入力部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*   NSV6:テンポラリ入力設定時はモニタ値を表示するように変更\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see NUM_IPPIOnRefresh()
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 2.	2007.06.14 [NSV700] 数値の表示更新時、背景塗りつぶしの場合全部塗りつぶしてから数値描画するように変更
* @todo 3.	2008.07.23 [NSV8001] 数値のちらつき対策処理をV701から修正を反映
* @todo 4.	2008.08.26 [NSV810]性能改善　枠優先描画時の初回描画時には背景を塗りつぶさない
* @todo 5.	2008.09.05 [NSV810] 重なり描画処理を実施前にLock/Unlockするように修正
* @todo 6.	2009.11.25 [NSV840] NEX対応 SINT型とLINT型の追加対応
* @todo 6.	2010.07.02 [NSV8252] ﾌﾘｯｶ設定で開始ﾌﾗｸﾞを間接指定で停止中、数値がちらつく件対策
* @todo 7.	2010.10.05 [APT10-019] 上下限監視値を設定した数値部品を素早く更新させるとチラつく件に対応
* @todo 8.	2011.10.11 [APT11-009] 枠線表示有で、上下値監視値により背景色を変化させると、枠の１ドット分の背景色が変化しない。
* @todo 9.	2012.06.12 [APT12-010] 数値７セグ表示部品で残像が残る場合がある
* @todo 10.	2013.04.16 [APT07-071] 入力中文字色が白の場合、7セグの文字が表示されない。
*/
static BOOL DrawParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_NUM_RUN		partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS*		agsGS = NULL;
	PIPPI_DRAW_PARTS	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	short	nChanged = partsData->nChanged;			//	変化フラグ
	short	nChangeFactor = partsData->nChangeFactor;
	RECT	rBounds;
	RECT	rectFrame;
	WORD wCursorPos;
	rect rInp;

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.6 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
		partsData->nChangeFactor &= 2;			//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}

	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 ){
		return TRUE;
	}

	// 値が無効か、値が非表示(0)の時に非表示		// 2000.2.3
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDispAll) == 0 ){
		// 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged != 0 )	//	変更箇所描画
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
			/// todo . 2009/11/06 補正は行わない!!!
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	重なっている部分を再描画
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			partsData->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		// 次回は全体描画にする 2002.09.24 T.Shimizu
		partsData->nNotDisped = 1;
		return TRUE;							//	非表示
	}

	//	表示チェック
	if( IPSSIsNumrValid(&partsData->numrData) == 0 ){
		partsData->nNotDisped = 1;
		/* 2001.08.02 mod by S.Nakata : Ver2対応 画面切替向上の対策 */
#ifdef APT_NORMAL
		return TRUE;	//  表示データ用 が無効のとき
#else
		/* 通信の結果がNGでも描画させる */
#endif
	}

	if( IPSSIsNumrValid(&partsData->numrUnit) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  単位データ用 が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrUpper) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  表示上限値 が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrUnder) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  表示下限値 が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrBkColor) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  背景色が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrCtrlValid) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  有効／無効が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrOutline) == 0 ){
		partsData->nNotDisped = 1;
		return TRUE;	//  周辺枠指定が無効のとき
	}
	if( IPSSIsNumrValid(&partsData->numrNumCol) == 0 ){	/* ﾁｪｯｸ追加 2000.09.23 */
		partsData->nNotDisped = 1;
		return TRUE;	//  文字色指定が無効のとき
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 ){	//	変更箇所描画
		return TRUE;							//	変更なし
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );
	
	partsData->nDisp = 1;				//	表示中

	{
		int iRet = 1;

	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}
		IPSSSetMyExUsrData( pHandle, partsData->dwUserDataSize, partsData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)partsData->szLibName,IPPI_REFRESH_DRAW);
	}

		if( iRet != 1 ){
			goto	Draw_Finished;
		}

		// デフォルトの処理
	}

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	{
		//	描画実行
		short nType;			// 描画タイプ 
		short nMainColor;		// メインカラー (-1:描画なし)
		short nSubColor;		// サブカラー (-1:描画なし)
		short nFrameSize;		// 枠の幅 
		short nUpperLeftColor;	// 左上描画色 (-1:描画なし)
		short nLowerRightColor;	// 右下描画色 (-1:描画なし)
		short nEdgeColor;		// 縁描画色 (-1:描画なし)
		short nBackColor;					// NAV6:入力中背景色
		int 	nRet;
		int		nInputMode;
		int nCurLang;
		double	dResultVal;
		double	dUnder=0.0;
		double	dUpper=0.0;
		double	dRawVal;
		RECT	Inside;			// 内接の矩形
		RECT	rInput;
		RECT	rDummy;
		TCHAR	szConvert[(STRING_MAX_CHAR+1)*2];
		TCHAR	szNum[(STRING_MAX_CHAR+1)*2];
		short fErr=0;
		WORD wData;				// ＳＭＥＭデータ
		WORD wBCD;
		ULONG ulBCD;
		BOOL bBackColChanged = FALSE;		// 00.9.26 K.Konomi 上下限監視時の背景色の変化時は背景を書き直すため
		BOOL bLocked = FALSE;				// 00.10.30 K.Konomi Lock/unlock用
		BOOL bInsideLocked = FALSE;			// todo 5. 内側矩形のみLock/unlock用フラグ（TRUE：内側のみLockしている）

		HWND	hWnd = pidpDraw->hWnd;
		RECT*	r = &pidpDraw->r;
		PPANEL_NUM_RUN	pDat = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
		IPSS_CAPTION Caption;	// 文字属性

		// 文字属性
		PPANEL_CAPTION2	pCap = pDat->pCaption;
		nCurLang = IPSSGetCurrentLanguage(pHandle);
		Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
		Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
		Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
		Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
		memcpy( &Caption.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );	//  フォント情報 

		memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
	
		nType = IPSS_RECT1;							// 矩形 
		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		nSubColor = -1;								// サブカラー (-1:描画なし)
		nUpperLeftColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
		nLowerRightColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 

		// 数値色間接指定
		if( pDat->nNumCol == 1 ){
			if (IPSSIsNumrSet(&pDat->numrNumCol)){
				IPSSIsNumrData(&pDat->numrNumCol,&wData);
				Caption.font.bFontColor = (unsigned char)wData;
			}
		}

		// メインカラー間接指定
		if( pDat->nDraw == 1 ) {
			nMainColor=partsData->nBkColor;
			if( pDat->nBkColorInd == 1 ) {
				if (IPSSIsNumrSet(&pDat->numrBkColor)){
					IPSSIsNumrData( &pDat->numrBkColor, (void*)&wData );
					nMainColor = wData;
				}
			}
			if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				//	描画領域をクリップ
				IPSSDispClip(pHandle,agsGS,&rectFrame);
			}
		} else {
			nMainColor=-1;
			if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				IPSSDispClip(pHandle,agsGS,&rectFrame);
#ifdef _LINUX		// 00.10.13 K.Konomi 背景無しの時はここでロックする
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
				bLocked = TRUE;
#endif
				IPSSDispBack( pHandle, &rBounds, &rectFrame);	// 背景を描く
				//	重なっている部分を再描画
				/// todo . 2009/11/06 補正を行わない
//				rBounds.left--;
//				rBounds.top--;
//				rBounds.right++;
//				rBounds.bottom++;
				partsData->nOverlap = 2;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				partsData->nOverlap = 0;
			}
		}

		// 指定アドレスON/OFFで凹凸させる
		if( partsData->nOutline == 1 ) {
			if( IPSSIsNumrDisp( &partsData->numrOutline ) == 0 ) {
				nUpperLeftColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
				nLowerRightColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 
			} else {
				nUpperLeftColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 
				nLowerRightColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
			}
		}

		if( pDat->nEdgef ){
			nEdgeColor =  pDat->bEdgeColor;			//  枠の縁取り色
		}else{
			nEdgeColor =  -1;
		}

		nInputMode = IPSSIsInputMode(pHandle);

		// 2004.05.27 [NSV6]No6008不具合修正。現在値表示は、値が有効になってから表示
		/* 2001.08.02 mod by S.Nakata : Ver2対応 画面切替向上の対策 */
		if( IPSSIsNumrValid(&partsData->numrData) == 0 ){
			/// todo 4. 枠先描きの場合、次回背景塗りつぶさず数値のみ描画させる
			pDat->bNumDisp = 0;
			goto DrawStart;			/* 数字非表示 */
		}

/////////////////////////////////////////////////////////////////////////////
// ここからは入力中表示の場合の表示準備処理
		/* 入力中か確認する */
		/* NSV6:ｵﾌﾟｼｮﾝ設定時は入力するまで、現在値を表示する */
		if( (nInputMode) && (IPSSGetNoInputFlag(pHandle,IPSSGetNumInputMode(pHandle))==0) ){
			/* 入力中の処理 */
			/* 入力中文字列を取得する */
			IPSSGetInputData(pHandle,szNum,&wCursorPos);
			/// 入力中の場合　2003.02.26 mod by V4.0追加機能改善
			if ( partsData->nEchoBack ) {
				/// '*'ｴｺｰﾊﾞｯｸありなので、入力文字数分'*'でｴｺｰﾊﾞｯｸする
				IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
			}

			/* NSV6:テンポラリ入力部品有りの場合は指定文字色で描画する */
			if( partsData->nTempInput ){
				if( !NUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal) ){
					/* エラーのときは、クリアー */
					memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
				}
			}
			/* V200-96: 2002.01.17 木村　(S) */
			/* テンポラリ入力指定(nInputMode=2) かつ
			  「その他の入力以外」        かつ
			  「ﾎﾟｯﾌﾟｱｯﾌﾟ以外」
			  の条件を満たす場合にのみテンポラリ入力用の表示を行う */
			else if( (nInputMode == 2) &&
				//その他入力か
				!( (IPSSGetInputMode(pHandle) == 1) && 
				   (pDat->nLargePad == 0) &&
				   (pDat->nOpenPopup == 0) ) &&
				//ポップアップか
				!(pDat->nOpenPopup == 1)
			){
			/* V200-96: 2002.01.17 木村　(E) */
				// 拡張入力中
				/*2001/08/02 add t.baba (数値キーパッドのテンポラリ入力機能追加) start*/
#ifdef _LINUX
				IPSS_CAPTION CaptionTemp;	// 文字属性
				CaptionTemp.nCaptionAttrH = Caption.nCaptionAttrH;	//  銘板の位置 横 
				CaptionTemp.nCaptionOfstH = Caption.nCaptionOfstH;	//  銘板の位置 横オフセット 
				CaptionTemp.nCaptionAttrV = Caption.nCaptionAttrV;	//  銘板の位置 縦 
				CaptionTemp.nCaptionOfstV = Caption.nCaptionOfstV;	//  銘板の位置 縦オフセット 
				memcpy( &CaptionTemp.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );	//  フォント情報 
				/* APT20-078 入力するまではキーボード側の描画を行わない 2002.02.01 T.Shimizu(S) */
				if ( partsData->nStartInput ){
				  if ( szNum[0] != 0x0000 ){
				    partsData->nStartInput=0;
					IPSSTempKeyInputString(pHandle, &CaptionTemp, szNum);	/*pNewに部品ハンドルを取得*/
				  }
				} else {
					IPSSTempKeyInputString(pHandle, &CaptionTemp, szNum);	/*pNewに部品ハンドルを取得*/
				}
				/* APT20-078 入力するまではキーボード側の描画を行わない 2002.02.01 T.Shimizu(E) */
				/* 元の値を表示させる */
				if( !NUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal) ){
					/* エラーのときは、クリアー */
					memset( szNum, 0, sizeof(TCHAR)*(STRING_MAX_CHAR+1)*2);
				}
#else /* _LINUX */
				Caption.font.bFontColor = BLACK;
#endif /* _LINUX */
/*2001/08/02 add t.baba (数値キーパッドのテンポラリ入力機能追加) end*/

			} else {
				Caption.nCaptionAttrH = 1;	//  銘板の位置 横 
				Caption.nCaptionAttrV = 0;	//  銘板の位置 縦 
				Caption.font.bFontColor = BLACK;
			}

			goto DrawStart;
		}

		//  NSV5:制御フラグＢ接対応
		if ( IPSSIsCtrlFlag(&partsData->numrCtrlDispNum,partsData->nIndirectDisp) == 0 ){
			goto DrawStart;			/* 数字非表示 */
		}

/////////////////////////////////////////////////////////////////////////////
// ここからは通常のモニタ表示の場合に値を取得して上下限チェックを行う処理

		//	フォーマットに従い文字列作成 (単位変換も実行)
		nRet = NUM_NumStringFromNumber(pHandle, 0, szNum, NULL,&dRawVal,&dResultVal);
		if(nRet){		// BCD error 時はnRet = 0
			//	上限チェック
			double	dCheckVal = (pDat->nUnitCheck)? dResultVal:dRawVal;		// 変換後の値と比較するか？ 生値と比較するか？
#ifdef _LINUX
			_stprintf(szConvert,"%lf",dCheckVal);
			_stscanf(szConvert,"%lf",&dCheckVal);
#else /*  _OS9000 */
			_stprintf(szConvert,TEXT("%lf"),dCheckVal);
			_stscanf(szConvert,TEXT("%lf"),&dCheckVal);
#endif /*  _OS9000 */

			short	nDataType = NUM_nType( pHandle, pDat );
			if ( pDat->nUpperFg == 1 ){
				double dUpper=0.0;
				bool	isNotDouble = (pDat->numrUpper.nType != TYPE_DOUBLE);
				/* APT04-060 上限監視が正しく無い件修正(numrUnder->numrUpper) */
				if( nDataType == NUM_SIZE_BCD_SHORT && isNotDouble){
					IPSSIsNumrData( &pDat->numrUpper, (void*)&wBCD );	// 間接指定：ＢＣＤ１ワード
					dUpper = (double)IPSSConvBcd2Bin(wBCD,pDat->nSign,pDat->nCardinal,&fErr,pDat->nInt);
				}else if( nDataType == NUM_SIZE_BCD_LONG && isNotDouble){
					IPSSIsNumrData( &pDat->numrUpper, (void*)&ulBCD );	// 間接指定：ＢＣＤ２ワード
					dUpper = (double)IPSSConvDBcd2Bin(ulBCD,pDat->nSign,pDat->nCardinal,&fErr,pDat->nInt);
				}else if ( ((nDataType == NUM_SIZE_BYTE) || (nDataType == NUM_SIZE_OB_BYTE)) && isNotDouble){
					dUpper = IsNumrSIZE_BYTE( &pDat->numrUpper, pDat->nSign );	// 間接指定：１バイト
				}else{
					// 間接指定(BCD/BYTE以外) または 直接指定

					if(pDat->nSign){		// 00.10.25 K.Konomi 符号の補正
						if(pDat->numrUpper.nType == TYPE_WORD){
							pDat->numrUpper.nType = TYPE_SHORT;
						} else if(pDat->numrUpper.nType == TYPE_ULONG){
							pDat->numrUpper.nType = TYPE_LONG;
						} else if(pDat->numrUpper.nType == TYPE_ULINT){
							pDat->numrUpper.nType = TYPE_LINT;
						}
					}

					if( (nDataType == NUM_SIZE_LLONG) && (pDat->numrUpper.nNum == 0) ){
						dUpper = IPSSIsNumrDoubleINT64( &pDat->numrUpper, pDat->nSign );
						}else{
						dUpper = IPSSIsNumrDouble(&pDat->numrUpper);
					}
#ifdef _LINUX
					_stprintf(szConvert,"%lf",dUpper);
					_stscanf(szConvert,"%lf",&dUpper);
#else /*  _OS9000 */
					_stprintf(szConvert,TEXT("%lf"),dUpper);
					_stscanf(szConvert,TEXT("%lf"),&dUpper);
#endif /*  _OS9000 */
				}
				if ( (fErr == 0) && (dUpper < dCheckVal) ) {
					Caption.font.bFontColor = pDat->bOverFoColor;	//	上限文字色
					nMainColor				= pDat->bOverBkColor;	//	上限背景色
// todo 7. [APT10-019]上下限監視時の背景色変更は変化があった場合のみにする
#ifdef _LINUX
				bBackColChanged = TRUE;		// 00.9.26 K.Konomi 上下限監視時の背景色の変化時は背景を書き直すため
#endif
				}
			}
			//	下限チェック
			if ( pDat->nUnderFg == 1 ){
				double	dUnder=0.0;
				bool	isNotDouble = (pDat->numrUnder.nType != TYPE_DOUBLE);
				if( nDataType == NUM_SIZE_BCD_SHORT && isNotDouble ){
					IPSSIsNumrData( &pDat->numrUnder, (void*)&wBCD );	// 間接指定：ＢＣＤ１ワード
					dUnder = (double)IPSSConvBcd2Bin(wBCD,pDat->nSign,pDat->nCardinal,&fErr,pDat->nInt);
				}else if( nDataType == NUM_SIZE_BCD_LONG && isNotDouble){
					IPSSIsNumrData( &pDat->numrUnder, (void*)&ulBCD );	// 間接指定：ＢＣＤ２ワード
					dUnder = (double)IPSSConvDBcd2Bin(ulBCD,pDat->nSign,pDat->nCardinal,&fErr,pDat->nInt);
				}else if ( ((nDataType == NUM_SIZE_BYTE) || (nDataType == NUM_SIZE_OB_BYTE)) && isNotDouble ){
					dUnder = IsNumrSIZE_BYTE( &pDat->numrUnder, pDat->nSign );	//間接指定：１バイト
				}else{
					// 間接指定(BCD/BYTE以外) または 直接指定

					if(pDat->nSign){		// 00.10.25 K.Konomi 符号の補正
						if( pDat->numrUnder.nType == TYPE_WORD){
							pDat->numrUnder.nType = TYPE_SHORT;
						} else if(pDat->numrUnder.nType == TYPE_ULONG){
							pDat->numrUnder.nType = TYPE_LONG;
						} else if(pDat->numrUnder.nType == TYPE_ULINT){
							pDat->numrUnder.nType = TYPE_LINT;
						}
					}

					if( (nDataType == NUM_SIZE_LLONG) && (pDat->numrUnder.nNum == 0) ){
						dUnder = IPSSIsNumrDoubleINT64( &pDat->numrUnder, pDat->nSign );
						}else{
						dUnder = IPSSIsNumrDouble(&pDat->numrUnder);
					}
#ifdef _LINUX
					_stprintf(szConvert,"%lf",dUnder);
					_stscanf(szConvert,"%lf",&dUnder);
#else /* _OS9000 */
					_stprintf(szConvert,TEXT("%lf"),dUnder);
					_stscanf(szConvert,TEXT("%lf"),&dUnder);
#endif /* _OS9000 */
				}
				if ( (fErr == 0) && (dUnder > dCheckVal) ){
					Caption.font.bFontColor = pDat->bUnderFoColor;	// 下限文字色
					nMainColor				= pDat->bUnderBkColor;	// 下限背景色
// todo 7. [APT10-019]上下限監視時の背景色変更は変化があった場合のみにする
#ifdef _LINUX
				bBackColChanged = TRUE;		// 00.9.26 K.Konomi 上下限監視時の背景色の変化時は背景を書き直すため
#endif
				}
			}
		}

/////////////////////////////////////////////////////////////////////////////
// ここから描画処理を開始
DrawStart:
		
		if( partsData->wFlickerIndex > 0 ){
			if( partsData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
				partsData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION ){
				if( partsData->bFlickerIn == FLICKER_PARTS_HIDE ){
					/// 2009/06/03 unlock漏れのため追加する
					if(bLocked){
						GsUnlockDctx( agsGS );
					}
					return TRUE;
					// 2007.2.16 背景色を部品の色に戻す
				} else {
					// フリッカ時指定色から戻すため部品の背景色を渡す。
					if( partsData->nDraw ){
						// 2007.09.15 背景間接指定の場合を考慮
						nMainColor = partsData->nBkColor;
						if( pDat->nBkColorInd == 1 ) {
							if (IPSSIsNumrSet(&pDat->numrBkColor)){
								IPSSIsNumrData( &pDat->numrBkColor, (void*)&wData );
								nMainColor = wData;
							}
						}
					}else{
						nMainColor = -1;	
					}
				}
			} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
				//背景色を指定色にする
				nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
			}
		}
		
		if ( wParam == IPPI_REFRESH_CHANGED
		 && nInputMode == 0
		 && pDat->wFlickerIndex == 0
		 && nChangeFactor == 0
		 && partsData->nNotDisped == 0
		 && partsData->nDraw
		 && partsData->nOutline==0 		// 00.8.23 bugfix
		 && !bBackColChanged			// 00.9.26 K.Konomi 上下限監視時の背景色の変化時は背景を書き直すため
		){
			nType |= IPSS_INSIDE_ONLY;
		}

		pDat->nNotDisped = 0;

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( partsData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(pDat->nDraw || (pDat->nDraw==0 && wParam==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
			/// todo 6. APT10-007 2010/07/02 フリッカ時ちらつき防止対応
			if( pDat->wFlickerIndex == 0 ) {
				// 00.12.5 K.Konomi 入力中はオフスクリーンメモリを使う
				GsLockDctx( agsGS, (IPSSIsInputMode(pHandle))?1:0, r->left, r->top, r->right-r->left, r->bottom-r->top );
			} else {
				/// todo 6. APT10-007 2010/07/02 フリッカ時（停止／開始時）、数値更新でちらつくので周辺枠含めてLOCKする
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
			}
			bLocked=TRUE;
		}
#endif /*OS9000*/

		// 数値背景描画
		{
			AGSWINDOW_SYS*	QagsGS = agsGS;
#ifdef _LINUX
		/* モニタ値変更の場合は背景付き文字のみ描画 2000.07.13 */
			if ( (nType & IPSS_INSIDE_ONLY) && (Caption.font.nFontPoint & 0x8000) && ( nRet ) ){// BCD error 時はnRet = 0
				QagsGS = NULL;
			}
#endif
			IPSSDrawBox(pHandle, hWnd, QagsGS, r, &Inside, nType, nMainColor, nSubColor, nFrameSize, nUpperLeftColor, nLowerRightColor, nEdgeColor );
		}

		/* APT04-012:IPSSDrawBoxから返される内側矩形サイズに縁線を含むため補正する */
		if( pDat->nEdgef ){
			Inside.top++;
		}

		// 入力中か？
		/* テンポラリー入力のときは、入力枠を専用表示する */
		if( nInputMode ){
			/* NSV6:テンポラリ入力部品有りの場合は指定文字色で描画する */
			if( partsData->nTempInput ){
				// システムのテンポラリ入力中の数値部品表示
				// todo 1.
				int nHeight = IPSSGetFontHeight( pHandle, &Caption, szNum );
				rInp.Xmin = (short)Inside.left;
				rInp.Ymin = (short)(Inside.top+(Inside.bottom-Inside.top)/2 - nHeight/2-1);
				if(rInp.Ymin < Inside.top) rInp.Ymin = Inside.top;
				if(rInp.Ymin < 0) rInp.Ymin = 0;
				rInp.Xmax = (short)Inside.right;
				rInp.Ymax = (short)(Inside.top+(Inside.bottom-Inside.top)/2 + nHeight/2+1);
				if(rInp.Ymax > Inside.bottom) rInp.Ymax = (short)Inside.bottom;
				rInput.left   = rInp.Xmin+1;
				rInput.top    = rInp.Ymin;
				rInput.right  = rInp.Xmax;
				rInput.bottom = rInp.Ymax;
				IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, IPSSGetInputBackColor(pHandle), LWHITE, 0, -1, -1, IPSSGetInputStringColor(pHandle));
				Caption.font.bFontColor = (BYTE)IPSSGetInputStringColor(pHandle);	// 指定文字色を取得
				Caption.nCaptionAttrV = 0;	//  銘板の位置 縦中央 
				if ( partsData->nEchoBack ) {
					/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ値分'*'でｴｺｰﾊﾞｯｸする
					IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
				}
			}
#ifdef _LINUX
/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(S) */
//入力モードの判定
//                pDat->nLargePad：pDat->nOpenPopup：(PANEL_USER_DLL*)pHandle)->ppdData->nInputMode
//標準テンキー    ０             ：０              ：０
//大きいテンキー  １             ：０              ：０
//ポップアップ    ０             ：１              ：０
//その他入力      ０             ：０              ：１
			else if( (nInputMode != 2)
			||	( (IPSSGetInputMode(pHandle) == 1) && (pDat->nLargePad == 0) && (pDat->nOpenPopup == 0) )	//その他入力か
			||	(pDat->nOpenPopup == 1)	//ポップアップか
			)
			/* V200-96: その他入力の時はテンポラリ入力の処理をしない  2002.01.17 木村　(E) */
#else
			else if( true )
#endif
			{
				// 標準の入力中表示
				// 入力枠を表示
				// todo 1.
				int nHeight = IPSSGetFontHeight( pHandle, &Caption, szNum );
				rInp.Xmin = (short)Inside.left;
				rInp.Ymin = (short)(Inside.top+(Inside.bottom-Inside.top)/2 - nHeight/2-1);
				if(rInp.Ymin < 0){ rInp.Ymin = 0; }
				if(rInp.Ymin < Inside.top ){ rInp.Ymin=(short)Inside.top;}	/* APT03-021 はみ出し修正 */
				rInp.Xmax = (short)Inside.right;
				rInp.Ymax = (short)(Inside.top+(Inside.bottom-Inside.top)/2 + nHeight/2+1);
				if(rInp.Ymax > Inside.bottom){ rInp.Ymax = (short)Inside.bottom; }
				rInput.left   = rInp.Xmin+1;
				rInput.top    = rInp.Ymin;
				rInput.right  = rInp.Xmax;
				rInput.bottom = rInp.Ymax;
				/* NSV6:入力中表示色改善 */
				nBackColor = IPSSGetInputBackColor(pHandle);
				Caption.font.bFontColor = (BYTE)IPSSGetInputStringColor(pHandle);
				Caption.nCaptionAttrV = 0;	//  銘板の位置 縦中央 

				IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, nBackColor, nBackColor, 0, -1, -1, -1);
				if ( partsData->nEchoBack ) {
					/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ値分'*'でｴｺｰﾊﾞｯｸする
					IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
				}
#ifdef _LINUX
			/* APT20-433 テンポラリ時は白バックに黒枠付き、黒文字で表示する 2002.03.15 T.Shimizu */
			} else if ( (nInputMode == 2) ){
				// システムのテンポラリ入力中の数値部品表示
				// todo 1.
				int nHeight = IPSSGetFontHeight( pHandle, &Caption, szNum );
				rInp.Xmin = (short)Inside.left;
				rInp.Ymin = (short)(Inside.top+(Inside.bottom-Inside.top)/2 - nHeight/2-1);
				if(rInp.Ymin < Inside.top) rInp.Ymin = Inside.top;
				if(rInp.Ymin < 0) rInp.Ymin = 0;
				rInp.Xmax = (short)Inside.right;
				rInp.Ymax = (short)(Inside.top+(Inside.bottom-Inside.top)/2 + nHeight/2+1);
				if(rInp.Ymax > Inside.bottom) rInp.Ymax = (short)Inside.bottom;
				rInput.left   = rInp.Xmin+1;
				rInput.top    = rInp.Ymin;
				rInput.right  = rInp.Xmax;
				rInput.bottom = rInp.Ymax;
				IPSSDrawBox(pHandle, hWnd, agsGS, &rInput, &rDummy, IPSS_RECT1, LWHITE, LWHITE, 0, -1, -1, BLACK);
				Caption.font.bFontColor = BLACK;
				Caption.nCaptionAttrV = 0;	//  銘板の位置 縦中央 
				if ( partsData->nEchoBack ) {
					/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ値分'*'でｴｺｰﾊﾞｯｸする
					IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
				}
			}
#endif
		} else if(IPSSGetCaptionMode(pHandle)){
			/// アドレス表示
			IPSSChangeDeviceString(pHandle, &pDat->addressData, szNum, sizeof( szNum ));
	   		Caption.nCaptionAttrH = 1;		//  銘板の位置 左端 
		//  NSV5:制御フラグＢ接対応
		} else if ( IPSSIsCtrlFlag(&partsData->numrCtrlDispNum,partsData->nIndirectDisp) == 0 ){
			/* 数字非表示 */
			szNum[0] = 0;
		} else {
			/// モニタの場合　2003.02.26 mod by V4.0追加機能改善
			if ( partsData->nEchoBack ) {
				/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ値分'*'でｴｺｰﾊﾞｯｸする
				IPSSStrToEchoAsta(pHandle,szNum,szNum,0);
			}
		}

		if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
			if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
				 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
				Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
			}

			//数値描画
			if ( wParam == IPPI_REFRESH_CHANGED
			 && !IPSSIsInputMode(pHandle)
			 && pDat->wFlickerIndex == 0
			 && nChangeFactor == 0
			){
				if( partsData->nValidInput ) {

					/* 背景表示するときのみ 塗りつぶす */
					if( pDat->nDraw == 1 ) {
						/*todo 4. [NSV810]性能改善　枠優先時の初回描画時は背景を塗りつぶさない*/
						/*todo 9. APT012-010 7セグフォントの場合は背景を塗りつぶす*/
						if (   (1 == pDat->bNumDisp) 
							|| (EXT_TXT_GUT_7SEG == ext_txt_get_unifont_type( IPSSGetFontHandle( Caption.font.szFontName ) )) ) {
							/// todo 2. [NSV700] KIMURA 2000/10/03対策だけでは描画残りがする場合があり周辺枠を除く
							/// 中を事前に塗りつぶすようにする。6/12HMI石原さんと合意
							rect rIn;
							//todo 8 枠表示設定により描画領域の補正を変更する。
							if(pDat->nEdgef  == 1){
							// APT07-004 不具合修正
								set_rect( &rIn, Inside.left+1, Inside.top , Inside.right-1, Inside.bottom-1 );
							}else{
								set_rect( &rIn, Inside.left, Inside.top , Inside.right, Inside.bottom );
							}
#ifdef _LINUX
							/// 2008/2/19 数値ちらつき対策（OFFスクリーン使用していなかったため、使用するように修正）
							if(bLocked){
								GsUnlockDctx( agsGS );
								/// todo 3. NSV701数値ちらつき対策修正ソース反映
								/// [NSV810] ロックする高さと幅を１ドット広げて周辺枠に接する数値の下にゴミが表示される不具合に対応する
								GsLockDctx( agsGS, 1, rIn.Xmin, rIn.Ymin, rIn.Xmax-rIn.Xmin+1, rIn.Ymax-rIn.Ymin+1 );	/* éƒ¨å“ã‚’ãƒ­ãƒƒã‚¯ã™ã‚‹*/
								
								bInsideLocked=TRUE;
							}
#endif 
							draw_rect( agsGS, &rIn, -1, nMainColor, nMainColor, 1, agsREP );
						}
					}

			 		IPSSDrawCaptionEx2(pHandle, hWnd, agsGS, &Inside,
									&Caption,		// 文字属性
									szNum,			// 数値
									&pDat->nFontNum[nCurLang],
									nMainColor );
					/// todo 4. [NSV810] 数値部品表示フラグONしておく
					pDat->bNumDisp=1;
				}
			}else{

				if(IPSSGetCaptionMode(pHandle)){			/*アドレス表示モードの判定*/
#ifdef _LINUX
				  	GsUnlockDctx( agsGS );		/*アドレス表示のため描画制限をはずす*/
#endif 
					IPSSDrawAddress( hWnd, agsGS, r, szNum );
					
#ifdef _LINUX
					GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );	/* 部品をロックする*/
#endif

				} else if( partsData->nValidInput ) {
					// todo 1. 7セグ背景色対応
					if( nInputMode == 1 ){
						nMainColor = IPSSGetInputBackColor(pHandle);
					}else if( nInputMode == 2 ){
						// 	todo 10. 2013.04.16 [APT07-071] 入力中文字色が白の場合、7セグの文字が表示されない件対策
						// 7SEGフォントの場合は、入力中背景色指定
						if ( EXT_TXT_GUT_7SEG == ext_txt_get_unifont_type( IPSSGetFontHandle( Caption.font.szFontName ) ) ) {
							nMainColor=IPSSGetInputBackColor(pHandle) ;
						// 7SEGフォント以外は、白色指定
						} else {
							nMainColor = LWHITE;
						}
					}
					
					IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside, &Caption, szNum, &pDat->nFontNum[nCurLang], nMainColor );
					
				}else{
					// [NSV6]値表示が有効でない場合なにも表示しない
				}
			}
		}

		/* NSV6:入力中 And ﾃﾝﾎﾟﾗﾘ入力外 And 入力時ﾓﾆﾀ表示でない場合はｶｰｿﾙを表示する */
		if(nInputMode!=0 && !partsData->nTempInput && (IPSSGetNoInputFlag(pHandle,IPSSGetNumInputMode(pHandle))==0) ){
			// NSV5:カーソルを表示
			if( (nInputMode != 2)							// ﾃﾝﾎﾟﾗﾘｰ入力以外
			 || (pDat->nOpenPopup == 1)						// ポップアップか
			 ||	( (IPSSGetInputMode(pHandle) == 1) && (pDat->nLargePad == 0) &&	(pDat->nOpenPopup == 0) ) 		// その他の入力か
			){
				// 2003.10.22 DB5699:ﾃﾝﾎﾟﾗﾘｰ入力以外は、すべてｶｰｿﾙをｺｺで表示
				IPSSDrawCursor( pHandle, agsGS, szNum, &Caption, rInput, 0 );
			}
		} else {
			//	フリッカ中ならフリッカ描画
#ifdef _LINUX
			// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
			if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
				partsData->nNotDisped = 1;
				partsData->nChanged = 1;
			}
#endif
			/// フリッカ中でフリッカONの場合、フリッカ処理を呼び出す
			if ( partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1 ){	//  1:フリッカON
				FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);
			}

			//	重なっている部分を再描画(自分より上層にいる部品のみ描画)
			if ( wParam == IPPI_REFRESH_CHANGED){	//	変更箇所描画
				// todo 5. 重なり描画前にlock-unlockしておかないと描画の残骸が残る
				if( bInsideLocked ){
					GsUnlockDctx( agsGS );
					/// もとは、部品矩形枠としていたので再度もとに戻す
					GsLockDctx( agsGS, nInputMode?1:0, r->left, r->top, r->right-r->left, r->bottom-r->top );
				}
				pDat->nOverlap = 1;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,pidpDraw->lDispIndex);
				pDat->nOverlap = 0;
			}
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(bLocked){
			GsUnlockDctx( agsGS );
		}
#endif
	}

/////////////////////////////////////////////////////////////////////////////
// 描画完了後の後始末
Draw_Finished:
	partsData->nNotDisped = 0;
	partsData->nDisp = 0;				//	表示中でない

#ifdef _LINUX	// 00.12.6 K.Konomi 自分の矩形がクリップと交差しているときは全部描きなおす
	if (wParam != IPPI_REFRESH_CHANGED && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
#else
	if ( wParam == IPPI_REFRESH_OVERLAP){	// 00.8.31 重なりの時はもう一度全部描き直すようにフラグをセットしておく
#endif
		partsData->nNotDisped = 1;
	}
	if( agsGS != NULL ){
		//printf("AGSWINDOW FLUSH\n");
		Display* disp = agsGS->windev.get();
		//XFlush( disp );
	}
	return TRUE;
}



#ifdef _LINUX
BOOL NUM_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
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
	PPANEL_NUM_RUN partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;
	nMsgTypeOrg = IPSSGetFlickerMessageType( pHandle );   
	nMsgType = nMsgTypeOrg | 0x80000000;
	// 指定したタイプの標準のフリッカ
	IPSSDispFlicker(pHandle,agsGS,rBounds, rIn, rectFrame,nType,partsData->wFlickerIndex);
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
	PPANEL_NUM_RUN partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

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
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
		partsData->bFlickerIn = FLICKER_NORMAL;
		pop_graphics( agsGS );
		return;
	}	
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	// 2007.07.25 塗りつぶし無しの場合再描画する。
	if( partsData->nDraw ){
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	}else{
		partsData->nChanged = 1;
		DrawParts( pHandle, IPPI_REFRESH_CHANGED, lParam, pResult );
	}
	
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
	PPANEL_NUM_RUN partsData = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);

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
			// 2007.07.25 塗りつぶし無しの場合再描画する。
			if( partsData->nDraw ){
				DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
			}else{
				partsData->nChanged = 1;
				DrawParts( pHandle, IPPI_REFRESH_CHANGED, lParam, pResult );
			}
			
			partsData->bFlickerIn = FLICKER_NORMAL;
			pop_graphics( agsGS );
		}

		return;
	}

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}
