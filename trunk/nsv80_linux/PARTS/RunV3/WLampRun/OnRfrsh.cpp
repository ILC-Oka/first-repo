//	@(h) OnRfrsh.cpp
//	@(s) 
//		ワードランプ部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		ワードランプ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "_WordLamp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MARU_NO_OFFSCREEN	/* NSV6:丸型部品をOFFｽｸﾘｰﾝ処理しない場合は定義する */

//Added by langxj 2006.12.30 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.30 <---

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール


//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   ワードランプ部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PLW_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_LAMP_WORD_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType;
	int iRet = 1;
	int nFlickerType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;

	switch(partsData->nType)	//ボタン種類
	{
	case LAMP_TYPE_OVAL_1:	//  丸型１重
	case LAMP_TYPE_OVAL_2 :	//  丸形２重 
		nType = 1; 
		break;
	case LAMP_TYPE_RECT_1 :	//  矩形１重 
	case LAMP_TYPE_RECT_2 :	//  矩形２重 
	/*KIMURA 2000/10/13 形状指定がフリッカしない*/
	case LAMP_TYPE_IMAGE :	//  形状指定 
		nType = 0; 
		break;
	}

	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		if(partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(LPTSTR)partsData->szLibName,0);
		}
		if( iRet != 1 ) return TRUE;
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nEdge)? partsData->bEdgeColor:-1);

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
* PLW_IsNumrValidの説明\n
*   ワードランプ部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_LAMP_WORD_RUN		partsData	部品ハンドル(ワードランプ)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PLW_IsNumrValid( PPANEL_LAMP_WORD_RUN partsData )
{
	if ( IPSSIsNumrValid(&partsData->numrDisp) == 0 ){
		return FALSE;			//  表示用が無効のとき
	}
	
	for( int i=0;i<LAMP_COLORS;i++ ) {
		if ( IPSSIsNumrValid(&partsData->numrColor[i]) == 0 ){
			return FALSE;			//  色1-9間接指定が無効のとき
		}
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PL_IsSecondRefreshの説明\n
*   ビットランプ部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PPANEL_BUTTON1_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	void
*
* @note 2009.02.03 [NSV820]画面切換高速化
*/
void PLW_IsSecondRefresh( void* pHandle, PPANEL_LAMP_WORD_RUN partsData, short &nChanged )
{
	if( nChanged ){
		//更新描画をおこなう
		return;
	}

	if( !IPSSGetAtDraw(pHandle) ){
		nChanged = 1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* PB_CanDispの説明\n
*   ワードランプ部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_LAMP_WORD_RUN	partsData	部品ハンドル(ワードランプ)
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PLW_CanDisp( void* pHandle, PPANEL_LAMP_WORD_RUN partsData, int wParam, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		PLW_IsSecondRefresh( pHandle, partsData, nChanged );
		break;
	}

	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		if( partsData->nAutoDispClear ){
			return FALSE;//描画しない。(自動復帰モードありで自動消去されている状態)
		}
	}

	if( !PLW_IsNumrValid( partsData ) ){
		partsData->nNotDisped = 1;
		if( IPSSGetDrawPreference(pHandle)
		 && wincmn->getfAutoRevert()
		 && partsData->nAutoDispClear == 0
		 && IPSSGetDrawStatus(pHandle) == DRAWSTATUS_PREFERENCEDRAW_2ND
		 && IPSSGetSignalError(pHandle) != 0 ){
			partsData->nAutoDispClear = 1;
			return TRUE;//描画する。(自動復帰モードありで自動消去する)
		}else{
			return FALSE;//描画しない
		}
	}
	
	partsData->nAutoDispClear = 0;
	
	return TRUE;//描画する
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   ワードランプ部品の描画を行なう\n
*   NSV5:Windowsﾌｫﾝﾄ使用時はﾒﾓﾘに読み込んだBMPﾌｧｲﾙﾃﾞｰﾀを表示する\n
*        Windowsﾌｫﾝﾄは常に背景無しとすることで丸型にも対応させる\n
*        値により文字列を切替える場合は、ﾌｧｲﾙから取得した文字列を表示する\n
*        制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see PLW_IPPIOnRefresh()
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 2.	2009.01.22 [NSV820]画面切換高速化
*/
static BOOL DrawParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	int i;
	short nChanged,nChangeFactor;
	PPANEL_LAMP_WORD_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	DWORD dwBmpTrans;				/* BMP透過色 */
	BOOL  bShapeNoframe = FALSE;	/* 形状指定で枠無しフラグ */

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 

	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	ASSERT(lParam != NULL);
	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	nChanged = partsData->nChanged;			//	変化フラグ
	nChangeFactor = partsData->nChangeFactor;			//	変化フラグ
	
	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.1 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
		partsData->nChangeFactor = 0;				//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;

	if( !PLW_CanDisp( pHandle, partsData, wParam, nChanged ) ){
		return TRUE;
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );

	// 値が無効か、値が非表示(0)の時に非表示
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrValid(&partsData->numrCtrlDisp) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ||
	     partsData->nAutoDispClear ){
		// 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && ( nChanged != 0 || partsData->nAutoDispClear ) )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );

			/* NSV6:表示→非表示の場合にOFFｽｸﾘｰﾝ処理する */
			IPSSDispClip(pHandle,agsGS,&rectFrame);
			GsLockDctx( agsGS, 1, (short)((IPPI_DRAW_PARTS*)lParam)->r.left, (short)((IPPI_DRAW_PARTS*)lParam)->r.top,
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left ),
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top ) );

			IPSSDispBack( pHandle, &rBounds, &rectFrame);

			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	重なっている部分を再描画
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			partsData->nOverlap = 0;

			GsUnlockDctx( agsGS );	/* NSV6:OFFｽｸﾘｰﾝから実画面へ表示 */
		}
		// 次回は全体描画にする 2002.09.24 T.Shimizu
		partsData->nNotDisped = 1;
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	partsData->nDisp = 1;				//	表示中
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)partsData->szLibName,wParam);
	}

	// デフォルトの処理
	if( iRet == 1 ){
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}

		//	描画実行
		{
		PPANEL_LAMP_WORD_RUN pDat;
		PPANEL_CAPTION1 pCap;
		RECT *r;
		RECT Inside;			// 内接の矩形
		HWND hWnd;
		short nType;			// 描画タイプ 
		short nMainColor;		// メインカラー (-1:描画なし)
		short nMainColor1;		// メインカラー (-1:描画なし)
		short nSubColor;		// サブカラー (-1:描画なし)
		short nFrameSize;		// 枠の幅 
		short nUpperLeftColor;	// 左上描画色 (-1:描画なし)
		short nLowerRightColor;	// 右下描画色 (-1:描画なし)
		short nEdgeColor;		// 縁描画色 (-1:描画なし)
		short nCol;
		IPSS_CAPTION Caption;	// 文字属性
		int nCurLang;
		WORD wData,wColor;		// numrの値
		USHORT mask;			// 色1-9判定用

		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;

		pDat = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);

		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		nSubColor = -1;								// サブカラー (-1:描画なし)
		//ボタン形状描画
		switch(pDat->nType)	//ボタン種類
		{
		case LAMP_TYPE_OVAL_1:		//  丸型１重
			nType = IPSS_OVAL1;						// 描画丸型
			break;
		case LAMP_TYPE_OVAL_2 :		//  丸形２重 
			nType = IPSS_OVAL1;						// 描画丸型
			break;
		case LAMP_TYPE_RECT_1 :		//  矩形１重 
			nType = IPSS_RECT1;						// 標準矩形 
			break;
		case LAMP_TYPE_RECT_2 :		//  矩形２重 
			nType = IPSS_RECT1;						// 標準矩形 
			break;
		case LAMP_TYPE_IMAGE :		//  形状指定
			nType = IPSS_RECT1;						// 標準矩形
			nMainColor = 7;
			break;
		}

		// メインカラー間接指定
		// 0000000000000001:色１
		// 0000000000000010:色２
		//        ...
		// 0000001000000000:色３
		wData = partsData->numrDisp.data.wData;
		if( wData>=LAMP_COLORS ) wData=LAMP_COLORS-1;	// 0-9以外は9にする
		mask=LAMP_COLOR1;	// 色1
		mask <<= wData;		// 何番の色??		// 2000.3.3
		if( partsData->nColor & mask ) {
			IPSSIsNumrData( &partsData->numrColor[wData], (void*)&wColor );
			nMainColor = wColor;						// 間接指定
		}else {	nMainColor = pDat->cColor[wData];	}	// 通常の色

		nMainColor1 = (pDat->nType>=2)? 8:nMainColor;
		nUpperLeftColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
		nLowerRightColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 

		if(pDat->nEdge == TRUE)
			nEdgeColor =  pDat->bEdgeColor;			//  枠の縁取り色
		else
			nEdgeColor =  -1;
		/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
		if(wParam == IPPI_REFRESH_CHANGED && pDat->nNotDisped==0 && nChangeFactor == 1){
#ifdef MARU_NO_OFFSCREEN
			nType |= IPSS_INSIDE_ONLY;
#else
			/* NSV6:丸型の時は背景から書き直すので内側のみの描画としない */
			if( ((pDat->nType!=LAMP_TYPE_OVAL_1) && (pDat->nType!=LAMP_TYPE_OVAL_2)) ){
				nType |= IPSS_INSIDE_ONLY;
			}
#endif
		}
		pDat->nNotDisped = 0;
		if( pDat->nType == LAMP_TYPE_IMAGE ){
			nMainColor = 7;
			nMainColor1 = 7;
		}

		//Added by langxj 2006.12.30 --->
		if (partsData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
			partsData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			if (partsData->bFlickerIn == FLICKER_PARTS_HIDE) {
				return TRUE;
			}
		} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
			//背景色を指定色にする
			if(pDat->nType != LAMP_TYPE_IMAGE) {
				nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
			}
		}
		//Added by langxj 2006.12.30 <---

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( partsData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		/* NSV6:[形状指定＋枠無し＋変更以外]、[丸型]の場合はOFFｽｸﾘｰﾝを使用しない */
		/*      その他の場合はOFFｽｸﾘｰﾝを使用する */
		/*      [丸型]のちらつきを無くす場合は背景から描き直す必要がある(表示速度と引き換え) */
		if( (pDat->nType==LAMP_TYPE_IMAGE) && (nFrameSize==0) && (nEdgeColor<0) ){ bShapeNoframe = TRUE; }
#endif
#ifdef MARU_NO_OFFSCREEN
		if( ((pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2)) ||
			(bShapeNoframe && (wParam!=IPPI_REFRESH_CHANGED)) ){
#else
		if( ((pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2) || bShapeNoframe) &&
			(wParam!=IPPI_REFRESH_CHANGED) ){
#endif
			GsLockDctx( agsGS, 0, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );
		} else {
			if(nType & IPSS_INSIDE_ONLY){	// 00.11.22 K.Konomi 内側のみロック
				IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor1,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
				GsLockDctx( agsGS, 1, (short)Inside.left, (short)Inside.top, (short)(Inside.right-Inside.left+1), (short)(Inside.bottom-Inside.top+1) );
			} else {
				GsLockDctx( agsGS, 1, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );
			}
		}

#ifndef MARU_NO_OFFSCREEN
		if( (pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2) ){
			/* 丸型でちらつき対策をするので変更時は背景から描画する */
			if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				//	背景画を描画
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.right++;
//				rBounds.bottom++;
				//	重なっている部分を再描画
				partsData->nOverlap = 2;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				partsData->nOverlap = 0;
			}
			IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor1,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		} else
#endif
		if( bShapeNoframe ){
			// 形状指定で枠無しの時は背景塗りつぶしが必要
			if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				/* NSV5:透過色有無チェック処理追加 */
				dwBmpTrans = IPSSGetBmpTrans( pDat->pImageFile[wData].pszFileName );
				if ( dwBmpTrans!=0xFFFFFFFF ){		// 背景描画不要のBMPファイル
					//	背景画を描画
					IPSSDispBack( pHandle, &rBounds, &rectFrame);
					// 00.12.1 K.Konomi 補正はこちら
					/// todo . 2009/11/06 補正はしない！！！
//					rBounds.right++;
//					rBounds.bottom++;
					//	重なっている部分を再描画
					partsData->nOverlap = 2;
					IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
					partsData->nOverlap = 0;
				}
			}
			IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor1,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
#ifdef _LINUX
		} else if ( (nType & IPSS_INSIDE_ONLY) &&
					(pDat->nType <= LAMP_TYPE_RECT_2) ){
			IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor1,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
#endif
		} else {
			IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor1,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		}
#ifdef _LINUX
		if(	(pDat->nType<LAMP_TYPE_IMAGE) ||	// for Ver1 compatible mode
			(nType & IPSS_INSIDE_ONLY) && (pDat->nType<LAMP_TYPE_IMAGE) ){
#else //_LINUX
		if(	(pDat->nType>=0) && (pDat->nType<LAMP_TYPE_IMAGE) ||	// for Ver1 compatible mode
			(nType & IPSS_INSIDE_ONLY) && (pDat->nType<LAMP_TYPE_IMAGE) ){
#endif //_LINUX			
			rect rIn;
			rIn.Xmin = (short)Inside.left;
			rIn.Ymin = (short)Inside.top;
			rIn.Xmax = (short)Inside.right;
			rIn.Ymax = (short)Inside.bottom;
			if( (pDat->nType>=2) && (pDat->nType<LAMP_TYPE_IMAGE) ){
				if( pDat->nType==LAMP_TYPE_RECT_2 ){	// 矩形２重線
					draw_rect(agsGS,&rIn,nEdgeColor,8,8,0,agsREP);
				}
				rIn.Xmin   += 5;
				rIn.Ymin   += 5;
				rIn.Xmax   -= 5;
				rIn.Ymax   -= 5;
				Inside.left   = rIn.Xmin;
				Inside.top    = rIn.Ymin;
				Inside.right  = rIn.Xmax;
				Inside.bottom = rIn.Ymax;
				nEdgeColor  = 7;		/* 2重線の周りは必ず灰色 */
			}
			rect rClip;
			BOOL bClipped = IPSSStartClip(pHandle,agsGS,&Inside,&rClip);	// 2000.2.16

			if((pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2)){	// 円形
				draw_oval(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
			} else {	// 矩形
				draw_rect(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
			}
			if(bClipped) clip_rect(agsGS,&rClip);
		}
		if( pDat->nType == LAMP_TYPE_IMAGE ){
			if(pDat->pImageFile[wData].pszFileName != NULL ){
#ifdef _LINUX
				char	cFile[_MAX_PATH]		= {0};
				char	szImageFile[_MAX_PATH]	= {0};
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDat->pImageFile[wData].pszFileName, 
									-1, cFile, _MAX_PATH, NULL, NULL);
				sprintf( szImageFile, "%s", FromPathCheck( cFile, -1 ) );
				
				/* NSV5:透過色有りをパラメータで指定するように変更 */
				IPSSDispImageFile( pHandle, agsGS, szImageFile, &Inside, IMG_DRAW_TRANS, 0, 0 );
#else /*_LINUX*/
				IPSSDispImageFile( pHandle, agsGS, pDat->pImageFile[wData].pszFileName, &Inside, 0, 0, 0 );
#endif /*_LINUX*/
			}
		}

		//Added by langxj 2006.12.30 --->
		if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
		//Added by langxj 2006.12.30 <---		
		//銘板描画
		pCap = pDat->pCaption;		//銘板情報

		nCurLang = IPSSGetCurrentLanguage(pHandle);
		Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
		Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
		Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
		Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
		memcpy( &Caption.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );					//  フォント情報 
		if(IPSSGetCaptionMode(pHandle)){		//部品のdevice名付き表示
			TCHAR szText[SZ_ADD_STRING],szWork[SZ_ADD_STRING];
			szText[0]=0;
			IPSSChangeDeviceString(pHandle,&pDat->addressDisp,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			_tcscat(szText,szWork);
			Caption.nCaptionAttrH = 1;		//  銘板の位置 左端 

	 	//2001/07/26 t.baba 変更(アドレス表示改善) start 
#ifdef _LINUX
			GsUnlockDctx( agsGS );		/*アドレス表示のため描画制限をはずす*/
#endif
			IPSSDrawAddress(
							hWnd,				//	ウィンドウハンドル
							agsGS,				//	GENIFA描画ハンドル
							r,					//	描画矩形
							szText);			//	アドレス文字列

#ifdef _LINUX
			GsLockDctx( agsGS, 0, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );		/*部品の領域をロック*/
#endif
	 	//2001/07/26 t.baba 変更 end

		} else {
			// 文字色間接指定
			if( pDat->nLabelCol == 1 ) {
				if (IPSSIsNumrSet(&pDat->numrLabelCol)){
					IPSSIsNumrData(&pDat->numrLabelCol,&nCol);
					Caption.font.bFontColor = (unsigned char)nCol;
				}
			}

				//Added by langxj 2006.12.30 --->
				if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
					partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
				}
				//Added by langxj 2006.12.30 <---

			/* NSV5:ﾌｧｲﾙを指定して文字列表示対応 */
			if( pDat->nStringFile && (Caption.font.nFontPoint & 0x8000)){
				// todo 1.
				IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
								&Caption,		// 文字属性
								pDat->pszDisp[ nCurLang ], // 文字列
								&pDat->nFontNum[nCurLang], nMainColor );
			}
			/* NSV5:Windowsﾌｫﾝﾄ対応 */
			else if( pDat->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
				IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
								&Inside, pDat->pTTBitmap[nCurLang], pDat->nEdge );
			}
			/* 設定銘板文字をﾗｽﾀﾌｫﾝﾄで表示 */
			else {
				// todo 1.
				IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
								&Caption,		// 文字属性
								pCap[ nCurLang ].pszCaption, // 文字列
								&pDat->nFontNum[nCurLang], nMainColor );
			}
		}
		}

		//Added by langxj 2006.12.30 --->
		if ( partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1 ){	//  1:フリッカON
		//Added by langxj 2006.12.30 <---
			FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);
		}

		//	重なっている部分を再描画(自分より上層にいる部品のみ描画)
		if ( wParam == IPPI_REFRESH_CHANGED){	//	変更箇所描画
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,pidpDraw->lDispIndex);
			partsData->nOverlap = 0;
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		/* NSV6:上側の重なり再描画の後でUNLOCKする */
		GsUnlockDctx( agsGS );
#endif
		}

		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nNotDisped = 1;
			partsData->nChanged = 1;
		}
#endif

	}
	partsData->nDisp = 0;				//	表示中でない
	if ( wParam == IPPI_REFRESH_OVERLAP){	// 00.8.31 重なりの時はもう一度全部描き直すようにフラグをセットしておく
		partsData->nNotDisped = 1;
	}
	return TRUE;
}

#ifdef _LINUX
BOOL PLW_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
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
	PPANEL_LAMP_WORD_RUN partsData = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);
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
	PPANEL_LAMP_WORD_RUN partsData = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);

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
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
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
	PPANEL_LAMP_WORD_RUN partsData = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);
 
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
			DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
			partsData->bFlickerIn = FLICKER_NORMAL;
			pop_graphics( agsGS );
		}

		return;
	}

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}


