//	@(h) OnRfrsh.cpp
//	@(s) 
//		ビットランプ部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnCommand関数群を集めたものである。
//

#include "partscommoninclude.h"
#include "_BitLamp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MARU_NO_OFFSCREEN	/* NSV6:丸型部品をOFFｽｸﾘｰﾝ処理しない場合は定義する */

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール


// 2006.12.29 [NSV700] フリッカ機能改善  Added by langxj
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);

//////////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsONOFFの説明\n
*   ビットランプ部品のON色/OFF色反転描画を行なう\n
*   NSV5:制御フラグのA/B接点対応・ON/OFF色反転機能対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	FlickerParts()
*
* @note 	日産北米対応時に作成、NSV5 ﾎﾞﾀﾝﾗﾝﾌﾟ改善で正式対応する \n
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*/
static BOOL FlickerPartsONOFF(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_BIT_RUN partsData;
	RECT rBounds;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 
	short nBmpNo;

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	//	表示チェック
	if ( IPSSIsNumrValid(&partsData->numrDisp) == 0 ){
		return TRUE;			//  表示用が無効のとき
	}
	if ( IPSSIsNumrValid(&partsData->numrColorOn) == 0 ){
		return TRUE;			//  色間接指定ONが無効のとき
	}
	if ( IPSSIsNumrValid(&partsData->numrColorOff) == 0 ){
		return TRUE;			//  色間接指定OFFが無効のとき
	}
	if(partsData->nLabelCol){	// 2000.2.19
		if ( IPSSIsNumrValid(&partsData->numrLabelCol) == 0 ){
			return TRUE;			//  文字色間接指定が無効のとき
		}
	}
	// 値が無効か、値が非表示(0)の時に非表示
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrValid(&partsData->numrCtrlDisp) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 )
	{
		return TRUE;							//	非表示
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );

	partsData->nDisp = 1;				//	表示中

	//	描画実行
	{
		PPANEL_LAMP_BIT_RUN pDat;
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
		IPSS_CAPTION Caption;	// 文字属性
		int nCurLang;
		WORD wData;
		rect rIn;
		rect rClip;

		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;
		pDat = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);

		nFrameSize = partsData->nOutlineSize;		// 枠の幅 
		nSubColor = -1;								// サブカラー (-1:描画なし)
		// メインカラー間接指定
		if(wParam == IPPI_REFRESH_FLICKER_ON) {	// ON
			if( partsData->nOnType == 1 ) {
				IPSSIsNumrData( &partsData->numrColorOn, (void*)&wData );
				nMainColor = wData;
			}
			else {
				nMainColor = partsData->cColor[0];
			}
		}
		else {
			if( partsData->nOffType == 1 ) {	// OFF
				IPSSIsNumrData( &partsData->numrColorOff, (void*)&wData );
				nMainColor = wData;
			}
			else {
				nMainColor = partsData->cColor[1];
			}
		}

		//ボタン形状描画
		switch(partsData->nType)	//ボタン種類
		{
		case LAMP_TYPE_OVAL_1:	//  丸型1重
			nType = IPSS_OVAL1;								// 描画タイプ 
			nMainColor1 = nMainColor;
			break;
		case LAMP_TYPE_OVAL_2 :		//  丸形２重 
			nType = IPSS_OVAL1;								// 描画タイプ 
			nMainColor1 = 8;
			break;
		case LAMP_TYPE_RECT_1 :	//  矩形１重 
			nType = IPSS_RECT1;								// 標準円形 
			nMainColor1 = nMainColor;
			break;
		case LAMP_TYPE_RECT_2 :		//  矩形２重 
			nType = IPSS_RECT1;								// 標準円形 
			nMainColor1 = 8;
			break;
		default :											// 処理不要
			return( TRUE );
			break;
		}

		nUpperLeftColor =  partsData->bOutlineCol[0];	//  0:左と上 1:右と下 
		nLowerRightColor =  partsData->bOutlineCol[1];	//  0:左と上 1:右と下 

		if(partsData->nEdge == TRUE){
			nEdgeColor =  partsData->bEdgeColor;	//  枠の縁取り色
		}else{
			nEdgeColor =  -1;
		}

		/* 枠内側のみ描画 */
		nType |= IPSS_INSIDE_ONLY;

		// 内側矩形サイズを求める
		IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor1,
					nSubColor,
					nFrameSize, 
					nUpperLeftColor,
					nLowerRightColor,
					nEdgeColor );

		// ２重線の場合はサイズを補正する
		if( (partsData->nType >= LAMP_TYPE_OVAL_2) &&
			(partsData->nType <  LAMP_TYPE_IMAGE ) ){
			Inside.left += 3;
			Inside.top += 3;
			Inside.right -= 4;
			Inside.bottom -= 4;
		}

		// フリッカ範囲算出
		rIn.Xmin = (short)Inside.left;
		rIn.Ymin = (short)Inside.top;
		rIn.Xmax = (short)Inside.right;
		rIn.Ymax = (short)Inside.bottom;

		// フリッカ描画開始
		GsLockDctx( agsGS, 0, rIn.Xmin, rIn.Ymin, rIn.Xmax-rIn.Xmin+1, rIn.Ymax-rIn.Ymin+1 );
		push_graphics( agsGS );
		// 2003.07.16 元のｸﾘｯﾌﾟを保持する
		BOOL bClipped = IPSSStartClip(pHandle,agsGS,&Inside,&rClip);
		clip_rect( agsGS, &rIn );

		/* NSV5.01(2003.11.17):縁線色対応 */
		if( (partsData->nType == LAMP_TYPE_OVAL_1 ) ||
		    (partsData->nType == LAMP_TYPE_OVAL_2 ) ){	// 丸型
			draw_oval(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
		} else {	// 矩形
			draw_rect(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
		}

		// 銘板描画 ///////////////////////////////////////////////////////////		
		nCurLang = IPSSGetCurrentLanguage(pHandle);

		/* [APT05-001] ON/OFF時銘板に対応 2006.02.24					*/
		/*			   設定に従いBMPデータの番号と銘板情報を設定する	*/
		//pCap = partsData->pCaption;		//銘板情報
		if( pDat->nOption && pDat->pOption->nCapChange ){
			if( pDat->numrDisp.data.wData ){
				nBmpNo = nCurLang*2 + 1;
				pCap = pDat->pCaptionOn;	// ON時銘板情報
			}else{
				nBmpNo = nCurLang*2;
				pCap = pDat->pCaption;		// OFF時銘板情報
			}
		}else{
			nBmpNo = nCurLang;
			pCap = pDat->pCaption;			// ON/OFF共通銘板情報
		}

		Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
		Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
		Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
		Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
		memcpy( &Caption.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );					//  フォント情報 
		if(pCap[ nCurLang ].nStrlen > 0)	{
			// 文字色間接指定
			if( partsData->nLabelCol == 1 ) {
				IPSSIsNumrData( &partsData->numrLabelCol, (void*)&wData );
				Caption.font.bFontColor = (BYTE)wData;
			}
			/* NSV5.01(2003.11.17):Windowsﾌｫﾝﾄ対応 */
			if( partsData->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
				if(partsData->nType >= 2 && partsData->nType < LAMP_TYPE_IMAGE){	/* 2重線の時     */
					Inside.left += 1;	/* BitLampは元々1ﾄﾞｯﾄずれがあったのでBMP時は補正 */
					Inside.top  += 1;	/* ﾗｽﾀﾌｫﾝﾄ時は前Verとの整合のためそのままとする  */
				}
				IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
								&Inside, partsData->pTTBitmap[nBmpNo], partsData->nEdge );
			} else {
				// todo 1.
				IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
								&Caption,		// 文字属性
								pCap[ nCurLang ].pszCaption , // 文字列
								&partsData->nFontNum[nCurLang], nMainColor );
			}
		}

		// 2003.07.16 元のｸﾘｯﾌﾟに戻す
		if(bClipped) clip_rect(agsGS,&rClip);
		
		// フリッカ描画終了
		pop_graphics( agsGS );
		GsUnlockDctx( agsGS );
		
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   ビットランプ部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PL_IPPIOnRefresh
*
* @note NSV5より、ON/OFF色でフリッカする機能追加 \n
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_LAMP_BIT_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType;
	int iRet = 1;
	int nFlickerType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;

	switch(partsData->nType)	//ボタン種類
	{
	case LAMP_TYPE_OVAL_1:	//  丸型1重
	case LAMP_TYPE_OVAL_2 :	//  丸形２重 
		nType = 1; 
		break;
	case LAMP_TYPE_RECT_1 :	//  矩形１重 
	case LAMP_TYPE_RECT_2 :	//  矩形２重 
	case LAMP_TYPE_IMAGE :
		nType = 0; 
		break;
	}

	// 表示したときだけフリッカ
	// NSV5:制御フラグＢ接対応
	if( IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		if(partsData->szLibName[0]){
// Y.Tsuji 95対応 >>
			IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(LPTSTR)partsData->szLibName,0);
// << Y.Tsuji 95対応
		}
		if( iRet != 1 ) return TRUE;
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nEdge)? partsData->bEdgeColor:-1);

		// NSV5 ON/OFF色反転対応(フリッカ動作(0:通常のフリッカ動作　1:ON/OFF反転のフリッカ動作))
		partsData->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;	
		
		if ( !partsData->nOnOffFlicker ){
			nFlickerType = IPSSGetFlickerType( pHandle, partsData->wFlickerIndex );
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
					PIPPI_DRAW_PARTS pidpDraw = (IPPI_DRAW_PARTS*)lParam;
					IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame, pidpDraw->lDispIndex);
					partsData->nOverlap = 0;
				}
			}else{
				FlickerPartsONOFF( pHandle, wParam, lParam, pResult );
		}
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PL_IsNumrValidの説明\n
*   ビットランプ部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_LAMP_BIT_RUN		partsData	部品ハンドル(ビットランプ)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PL_IsNumrValid( PPANEL_LAMP_BIT_RUN partsData )
{
	if ( IPSSIsNumrValid(&partsData->numrDisp) == 0 ){
		return FALSE;			//  表示用が無効のとき
	}
	if ( IPSSIsNumrValid(&partsData->numrColorOn) == 0 ){
		return FALSE;			//  色間接指定ONが無効のとき
	}
	if ( IPSSIsNumrValid(&partsData->numrColorOff) == 0 ){
		return FALSE;			//  色間接指定OFFが無効のとき
	}
	if(partsData->nLabelCol && IPSSIsNumrValid(&partsData->numrLabelCol) == 0 ){
		return FALSE;			//  文字色間接指定が無効のとき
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
void PL_IsSecondRefresh( void* pHandle, PPANEL_LAMP_BIT_RUN partsData )
{
	if( partsData->nChanged ){
		//更新描画をおこなう
		return;
	}

	if( !IPSSGetAtDraw(pHandle) ){
		partsData->nChanged = 1;
	}
}
//////////////////////////////////////////////////////////////////////////////
/**
* PL_CanDispの説明\n
*   ビットランプ部品の表示が可能/不可能の判定\n
*
* @param void						*pHandle	I:部品ハンドル
* @param PPANEL_LAMP_BIT_RUN		partsData	部品ハンドル(ビットランプ)
* @param int						wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PL_CanDisp( void* pHandle, PPANEL_LAMP_BIT_RUN partsData, int wParam )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		PL_IsSecondRefresh( pHandle, partsData );
		break;
	}

	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		if( partsData->nAutoDispClear ){
			return FALSE;//描画しない。(自動復帰モードありで自動消去されている状態)
		}
	}

	if( !PL_IsNumrValid( partsData ) ){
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
*   ビットランプ部品の描画を行なう\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see PL_IPPIOnRefresh()
*
* @note NSV50:Windowsﾌｫﾝﾄ使用時はﾒﾓﾘに読み込んだBMPﾌｧｲﾙﾃﾞｰﾀを表示する\n
*			  Windowsﾌｫﾝﾄは常に背景無しとすることで丸型にも対応させる\n
*			  制御フラグのA/B接点対応
* @note NSV62:ON時銘板設定時はON時銘板を描画する処理を追加する
* @todo 1.	2007.03.29 [NSV700]コンテンツ機能 \n
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 3.	2009.01.22 [NSV820]画面切換高速化
*/
static BOOL DrawParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	short nChanged,nChangeFactor;
	PPANEL_LAMP_BIT_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	short nBmpNo;
	DWORD dwBmpTrans;				/* BMP透過色 */
	BOOL  bShapeNoframe = FALSE;	/* 形状指定で枠無しフラグ */

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_BIT_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 

	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	nChanged = partsData->nChanged;			//	変化フラグ
	nChangeFactor = partsData->nChangeFactor;

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.1 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
		partsData->nChangeFactor = 0;
	}
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;

	if( !PL_CanDisp( pHandle, partsData, wParam ) ){ 
		return TRUE;
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );

	// 値が無効か、値が非表示(0)の時に非表示
	// NSV5:制御フラグＢ接対応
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
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left),
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );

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
		/// 2002.09.20 制御フラグがONなのにランプがつかない
		/// 不具合について対策 add by S.Nakata
		partsData->nNotDisped = 1;
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	partsData->nDisp = 1;				//	表示中
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)partsData->szLibName,wParam);// Y.Tsuji 95対応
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
			PPANEL_LAMP_BIT_RUN pDat;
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
			IPSS_CAPTION Caption;	// 文字属性
			int nCurLang;
			WORD wData;

			hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
			r = &((PIPPI_DRAW_PARTS)lParam)->r;

			pDat = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);

			nFrameSize = pDat->nOutlineSize;			// 枠の幅 
			nSubColor = -1;									// サブカラー (-1:描画なし)
			// メインカラー間接指定
			if(partsData->numrDisp.data.wData) {	// ON
				if( partsData->nOnType == 1 ) {
					IPSSIsNumrData( &partsData->numrColorOn, (void*)&wData );
					nMainColor = wData;
				}
				else {
					nMainColor = pDat->cColor[0];
				}
			}
			else {
				if( partsData->nOffType == 1 ) {	// 2000.2.15
					IPSSIsNumrData( &partsData->numrColorOff, (void*)&wData );
					nMainColor = wData;
				}
				else {
					nMainColor = pDat->cColor[1];
				}
			}
			//ボタン形状描画
			switch(pDat->nType)	//ボタン種類
			{
			case LAMP_TYPE_OVAL_1:		// 丸型1重
				nType = IPSS_OVAL1;		// 標準円形 
				nMainColor1 = nMainColor;
				break;
			case LAMP_TYPE_OVAL_2 :		// 丸形２重 
				nType = IPSS_OVAL1;		// 標準円形 
				nMainColor1 = 8;
				break;
			case LAMP_TYPE_RECT_1 :		// 矩形１重 
				nType = IPSS_RECT1;		// 標準矩形
				nMainColor1 = nMainColor;
				break;
			case LAMP_TYPE_RECT_2 :		// 矩形２重 
				nType = IPSS_RECT1;		// 標準矩形
				nMainColor1 = 8;
				break;
			case LAMP_TYPE_IMAGE :		// 形状指定 
				nType = IPSS_RECT1;		// 標準矩形
				nMainColor1 = 7;
				break;
			}

			nUpperLeftColor =  pDat->bOutlineCol[0];	//  0:左と上 1:右と下 
			nLowerRightColor =  pDat->bOutlineCol[1];	//  0:左と上 1:右と下 

			if(pDat->nEdge == TRUE)
				nEdgeColor =  pDat->bEdgeColor;			//  枠の縁取り色
			else
				nEdgeColor =  -1;

			//Added by langxj 2006.12.29 --->
			if (partsData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
				partsData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
				if (partsData->bFlickerIn == FLICKER_PARTS_HIDE) {
					return TRUE;
				}
			} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
				//背景色を指定色にする
				if(pDat->nType >= LAMP_TYPE_OVAL_2 && pDat->nType < LAMP_TYPE_IMAGE) {
					nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
				} else if ( pDat->nType != LAMP_TYPE_IMAGE ){
					nMainColor1 = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
				}
			}
			//Added by langxj 2006.12.29 <---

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
			pDat->nNotDisped=0;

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
#ifdef MARU_NO_OFFSCREEN
			if( ((pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2)) ||
				(bShapeNoframe && (wParam!=IPPI_REFRESH_CHANGED)) ){
				GsLockDctx( agsGS, 0, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );
#else
			if( ((pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2) || bShapeNoframe) &&
				(wParam!=IPPI_REFRESH_CHANGED) ){
				GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );
#endif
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
#endif

#ifndef MARU_NO_OFFSCREEN
			if( (pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2) ){
				/* 丸型でちらつき対策をするので変更時は背景から描画する */
				if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
					//	背景画を描画
					IPSSDispBack( pHandle, &rBounds, &rectFrame);
					/// todo . 2009/11/06 補正はしない！！！
//					rBounds.right++;// 補正
//					rBounds.bottom++;// 補正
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
					dwBmpTrans = IPSSGetBmpTrans( pDat->pImageFile[1-partsData->numrDisp.data.wData].pszFileName );
					if ( dwBmpTrans!=0xFFFFFFFF ){		// 背景描画不要のBMPファイル
						//	背景画を描画
						IPSSDispBack( pHandle, &rBounds, &rectFrame);
						/// todo . 2009/11/06 補正はしない！！！
//						rBounds.right++;// 補正
//						rBounds.bottom++;// 補正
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
			if( (pDat->nType>=2) && (pDat->nType<LAMP_TYPE_IMAGE) ||		// for Ver1 compatible mode
				(nType & IPSS_INSIDE_ONLY) && (pDat->nType<LAMP_TYPE_IMAGE) ){
				rect rIn;
				rIn.Xmin = (short)Inside.left;
				rIn.Ymin = (short)Inside.top;
				rIn.Xmax = (short)Inside.right;
				rIn.Ymax = (short)Inside.bottom;
				if( (pDat->nType>=2) && (pDat->nType<LAMP_TYPE_IMAGE) ){
					if( pDat->nType==LAMP_TYPE_RECT_2 ){	// 矩形２重線
						draw_rect(agsGS,&rIn,nEdgeColor,8,8,0,agsREP);
					}
					rIn.Xmin   += 3;
					rIn.Ymin   += 3;
					rIn.Xmax   -= 4;
					rIn.Ymax   -= 4;
					Inside.left   = rIn.Xmin;
					Inside.top    = rIn.Ymin;
					Inside.right  = rIn.Xmax;
					Inside.bottom = rIn.Ymax;
					nEdgeColor  = 7;		/* 2重線の周りは必ず灰色 */
				}
				rect rClip;
				BOOL bClipped = IPSSStartClip(pHandle,agsGS,&Inside,&rClip);	// 2000.2.16

				if( (pDat->nType==LAMP_TYPE_OVAL_1) || (pDat->nType==LAMP_TYPE_OVAL_2) ){	// 円形
					draw_oval(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
				}else{	// 矩形
					draw_rect(agsGS,&rIn,nEdgeColor,nMainColor,nMainColor,0,agsREP);
				}
				if(bClipped) clip_rect(agsGS,&rClip);	// 2000.2.16
			}
			if( pDat->nType == LAMP_TYPE_IMAGE ){
				if( pDat->pImageFile[1-partsData->numrDisp.data.wData].pszFileName != NULL )			
#ifdef _LINUX
				{
					char	cFile[_MAX_PATH] = {0};
					char	szImageFile[_MAX_PATH] = {0};
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDat->pImageFile[1-partsData->numrDisp.data.wData].pszFileName, 
										-1, cFile, _MAX_PATH, NULL, NULL);
					sprintf(szImageFile, "%s", FromPathCheck( cFile, -1 ) );
					
					/* NSV5:透過色有りをパラメータで指定するように変更 */
					IPSSDispImageFile( pHandle, agsGS, szImageFile, &Inside, IMG_DRAW_TRANS, 0, 0 );
				}
#else /*_LINUX*/
					IPSSDispImageFile( pHandle, agsGS, pDat->pImageFile[1-partsData->numrDisp.data.wData].pszFileName, &Inside, 0, 0, 0 );
#endif /*_LINUX*/
			}
			//Added by langxj 2006.12.29 --->
			if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
				//Added by langxj 2006.12.29 <---
				// 銘板描画
				nCurLang = IPSSGetCurrentLanguage(pHandle);

				// NSV62:設定に従いBMPデータの番号と銘板情報を設定する
				if( pDat->nOption && pDat->pOption->nCapChange ){
					if( pDat->numrDisp.data.wData ){
						nBmpNo = nCurLang*2 + 1;
						pCap = pDat->pCaptionOn;	// ON時銘板情報
					}else{
						nBmpNo = nCurLang*2;
						pCap = pDat->pCaption;		// OFF時銘板情報
					}
				}else{
					nBmpNo = nCurLang;
					pCap = pDat->pCaption;			// ON/OFF共通銘板情報
				}

				// @todo 1. 2007.03.29 [NSV700]コンテンツ機能
				if (partsData->pOption && partsData->pOption->nTxtTableOff) {// 文字列テーブル使用有		
					if( pDat->numrDisp.data.wData && pDat->pOption->nCapChange && pDat->pOption->nSetTxtTableOn){ // ON時銘板情報
						IPSSReleaseContents(pHandle, (void**)&pCap[nCurLang].pszCaption);
						pCap[nCurLang].pszCaption = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
									partsData->pOption->wTxtIndexOn, 0/*番号(未使用)*/, nCurLang, -1);
					
						if (pCap[nCurLang].pszCaption != NULL) {
							pCap[nCurLang].nStrlen = _tcslen(pCap[nCurLang].pszCaption);
						} else {
							pCap[nCurLang].nStrlen = 0;
						}
					} else {
						if (pDat->pOption->nSetTxtTableOff) {
						IPSSReleaseContents(pHandle, (void**)&pCap[nCurLang].pszCaption);
						pCap[nCurLang].pszCaption = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
									partsData->pOption->wTxtIndexOff, 0/*番号(未使用)*/, nCurLang, -1);
					
						if (pCap[nCurLang].pszCaption != NULL) {
							pCap[nCurLang].nStrlen = (WORD)_tcslen(pCap[nCurLang].pszCaption);
						} else {
							pCap[nCurLang].nStrlen = 0;
						}					
					}
				}
			}

			Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
			Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
			Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
			Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy( &Caption.font, &pCap[ nCurLang ].font, sizeof( PANEL_FONT ) );					//  フォント情報 
			if(IPSSGetCaptionMode(pHandle)){		//部品のdevice名付き表示
				TCHAR szText[SZ_ADD_STRING],szWork[SZ_ADD_STRING];// Y.Tsuji 95対応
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
						szWork);			//	アドレス文字列
#ifdef _LINUX
				GsLockDctx( agsGS, 0, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );	/*部品の領域をロック*/
#endif
				//2001/07/26 t.baba 変更 end

			} else if(pCap[ nCurLang ].nStrlen > 0){
				// 文字色間接指定
				if( pDat->nLabelCol == 1 ) {	// 2000.2.19
					IPSSIsNumrData( &pDat->numrLabelCol, (void*)&wData );
					Caption.font.bFontColor = (BYTE)wData;
				}

					//Added by langxj 2006.12.29 --->
					if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
						 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
						Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
					}
					//Added by langxj 2006.12.29 <---

				/* NSV5:Windowsﾌｫﾝﾄ対応 */
				if( pDat->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
					if(pDat->nType >= 2 && pDat->nType < LAMP_TYPE_IMAGE){	/* 2重線の時     */
						Inside.left += 1;	/* BitLampは元々1ﾄﾞｯﾄずれがあったのでBMP時は補正 */
						Inside.top  += 1;	/* ﾗｽﾀﾌｫﾝﾄ時は前Verとの整合のためそのままとする  */
					}
					IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
									&Inside, pDat->pTTBitmap[nBmpNo], pDat->nEdge );
				} else {
					// todo 2.
					IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
									&Caption,		// 文字属性
									pCap[ nCurLang ].pszCaption , // 文字列
									&pDat->nFontNum[nCurLang], nMainColor );
				}
			}
			}

			//	フリッカ中ならフリッカ描画
			//Added by langxj 2006.12.29 --->
			if ( (partsData->bFlickerIn == FLICKER_NORMAL) && (partsData->nBlink == 1) ) {	//  1:フリッカON
			//Added by langxj 2006.12.29 <---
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

#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nNotDisped = 1;
			partsData->nChanged = 1;
		}
#endif

	}	
	partsData->nDisp = 0;				//	表示中でない
	if ( wParam == IPPI_REFRESH_OVERLAP)	// 00.8.31 重なりの時はもう一度全部描き直すようにフラグをセットしておく
		partsData->nNotDisped = 1;
	if( agsGS != NULL ){
		//printf("AGSWINDOW FLUSH\n");
		Display* disp = agsGS->windev.get();
		//XFlush( disp );
	}
	return TRUE;
}

#ifdef _LINUX
BOOL PL_IPPIOnRefresh(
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
	PPANEL_LAMP_BIT_RUN partsData = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);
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
	PPANEL_LAMP_BIT_RUN partsData = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);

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
	PPANEL_LAMP_BIT_RUN partsData = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);
 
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

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}
