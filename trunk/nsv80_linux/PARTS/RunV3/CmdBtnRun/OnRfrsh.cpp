//	@(h) OnRfrsh.cpp

// @(s) 
//		Command ﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Commandﾎﾞﾀﾝ部品に関するOnRefresh関数群を集めたものである。
//

// 修正履歴
// 2001.07.30 T.Shimizu ビデオ制御用アドレス表示処理追加
//

#include "partscommoninclude.h"
#include "StructCmdBtn.h"
#include "RCDLLH.h"
#include <algorithm>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


// アドレス表示用の文字列取得
void GetVideoCaption( TCHAR *, PPANEL_BUTTON3_RUN );			/* ﾋﾞﾃﾞｵ制御 */
void GetDblkCaption ( void *, TCHAR *, PPANEL_BUTTON3_RUN );	/* ﾃﾞｰﾀﾌﾞﾛｯｸ操作 */

//Added by langxj 2006.12.29 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.29 <---
#ifdef _LINUX
static BOOL DrawParts( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   コマンドボタン部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PBC_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_BUTTON3_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;
	int iRet = 1;
	int nFlickerType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;
	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		if(partsData->szLibName[0]){
// Y.Tsuji 95対応 >>
			IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(TCHAR *)partsData->szLibName,0);
// << Y.Tsuji 95対応
		}
		if( iRet != 1 ) return TRUE;
		//Added by langxj 2007.01.26 --->
		nType = (partsData->nType == BUTTON_TYPE_OVAL) ? 1:0;

		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nOutline)? partsData->bOutlineCol[2]:-1);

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
* PBC_IsNumrValidの説明\n
*   コマンドボタン部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PBC_IsNumrValid( PPANEL_BUTTON3_RUN partsData )
{
	if ( IPSSIsNumrValid(&partsData->numrCol1) == 0 )
		return FALSE;							//	色１間接指定データ値が無効
	if (partsData->nFrameOnOff && IPSSIsNumrValid(&partsData->numrFrame) == 0 )  // 2000.2.17
		return FALSE;							//	高度な銘板切り換え用データ値が無効
	if (partsData->bIndirectFCol && IPSSIsNumrValid(&partsData->numrCol) == 0 )	// 2000.2.17
		return FALSE;							//	文字色指定データ値が無効

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PBC_IsSecondRefreshの説明\n
*   コマンドボタン部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	void
*
* @note 2009.02.03 [NSV820]画面切換高速化
*/
void PBC_IsSecondRefresh( void* pHandle, PPANEL_BUTTON3_RUN partsData, short &nChanged )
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
* PBC_CanDispの説明\n
*   コマンドボタン部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.02.03 [NSV820]画面切換高速化
*/
BOOL PBC_CanDisp( void* pHandle, PPANEL_BUTTON3_RUN partsData, int wParam, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		if( partsData->nAction==SPBUTTON_ACTION_PAGE || 
			partsData->nAction==SPBUTTON_ACTION_PREV ||
			partsData->nAction==SPBUTTON_ACTION_NEXT || 
			partsData->nAction==SPBUTTON_ACTION_SYSMENU ||
			partsData->nAction==SPBUTTON_ACTION_POPUP ){	
			partsData->nCommOK = 1;			//通信後にイベントを有効にするため
		}
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		PBC_IsSecondRefresh( pHandle, partsData, nChanged );
		break;
	}

	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		return TRUE;//描画する
	}

	if( !PBC_IsNumrValid( partsData ) ){
		return FALSE;//描画しない
	}

	partsData->nCommOK = 1;			//通信後にイベントを有効にするため
	
	return TRUE;//描画する
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   コマンドボタン部品の描画を行なう\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see PBC_IPPIOnRefresh()
* @todo 1.	2003.11.25 NSV6:ON残り対策(Ver4で一旦仕様削除したON/OFF色表示復活)
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*
* @note	NSV50:Windowsﾌｫﾝﾄ使用時はﾒﾓﾘに読み込んだBMPﾌｧｲﾙﾃﾞｰﾀを表示する\n
*			  制御フラグのA/B接点対応\n
* @note	NSV70:データブロック操作用のアドレス表示処理追加\n
*/
static BOOL DrawParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	short nChanged;
	short nCol;
	PPANEL_BUTTON3_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 
	BOOL  bShapeNoframe = FALSE;	/* 形状指定で枠無しフラグ */

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	nChanged = partsData->nChanged;			//	変化フラグ
	
	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.1 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
	}
	
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;
	
	if( !PBC_CanDisp( pHandle, partsData, wParam, nChanged ) ){
		return TRUE;
	}
	
	//	表示チェック
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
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
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			partsData->nOverlap = 0;
			
			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	partsData->nDisp = 1;				//	表示中
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );// Y.Tsuji 95対応
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(TCHAR *)partsData->szLibName,wParam);// Y.Tsuji 95対応
	}

	// デフォルトの処理
	if( iRet == 1 ){
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
		//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}

		//	描画実行
		{
		PPANEL_BUTTON3_RUN pDat;
		PPANEL_CAPTION1 pCap;
		RECT *r;
		RECT Inside;			// 内接の矩形
		HWND hWnd;
		short nType;			// 描画タイプ 
		short nMainColor;		// メインカラー (-1:描画なし)
		short nSubColor;		// サブカラー (-1:描画なし)
		short nFrameSize;		// 枠の幅 
		short nUpperLeftColor;	// 左上描画色 (-1:描画なし)
		short nLowerRightColor;	// 右下描画色 (-1:描画なし)
		short nEdgeColor;		// 縁描画色 (-1:描画なし)
		IPSS_CAPTION Caption;	// 文字属性
		int nCurLang;
		short OnOff;
		short nBType = 0;		// 形状指定ファイル指定用
		
		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;

		pDat = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);

		//ボタン形状描画
		// todo 1. Ver4 コマンドボタン押下時色替え 2002.12.09変更->2003.03.26元に(V4)->2003.05.25復活(V6)
		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		if(pDat->nFrameOnOff){	// 枠凹凸切り換え間接指定あり
			if (IPSSIsNumrSet(&partsData->numrFrame)){
				IPSSIsNumrData(&partsData->numrFrame,&OnOff);
			} else {
				OnOff = 0;
			}
		} else {
			OnOff = pDat->nState;
		}

		/* ON表示する場合はOnOffがONの時にbOnColで表示する VER4_CUT */
		if( OnOff && pDat->nOnColFlag ){				//押下状態で、押下時銘版色の指定有り
			nMainColor = pDat->bOnCol;
		}
		else if(IPSSIsNumrSet(&partsData->numrCol1)){	//銘版色間接指定有り
			IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
		}
		else{
			nMainColor = pDat->bColor;	// メインカラー (-1:描画なし)
		}
		//[S] <NSDV6> 形状指定を変更する 
		// nType = IPSS_RECT1;					// 描画タイプ 
		if( pDat->nType == BUTTON_TYPE_RECT || pDat->nType == BUTTON_TYPE_IMAGE ){
			nType = IPSS_RECT1;					// 描画タイプ (矩形)
		}
		else if ( pDat->nType == BUTTON_TYPE_OVAL ){
			nType = IPSS_OVAL1;					// 描画タイプ (標準丸型)
		}
		else {			// 該当しない形状が来たら矩形にする
			nType = IPSS_RECT1;					// 描画タイプ (矩形)
		}
		//[E] <NSDV6> 形状指定を変更する 
	
		nSubColor = -1;						// サブカラー (-1:描画なし)

		nUpperLeftColor =  pDat->bOutlineCol[(OnOff)? 1:0];	//  0:左と上 1:右と下 2:枠の縁取り色
		nLowerRightColor =  pDat->bOutlineCol[(OnOff)? 0:1];	//  0:左と上 1:右と下 2:枠の縁取り色
		if(pDat->nOutline == TRUE)
			nEdgeColor =  pDat->bOutlineCol[2];			//  0:左と上 1:右と下 2:枠の縁取り色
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
			if ( pDat->nType != BUTTON_TYPE_IMAGE ) {
				nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
			} 
		}
		//Added by langxj 2006.12.29 <---

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( partsData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if( (pDat->nType == BUTTON_TYPE_IMAGE) && (nFrameSize==0) && (nEdgeColor<0) ){ bShapeNoframe = TRUE; }
		if( ((nType==IPSS_OVAL1) || bShapeNoframe) && (wParam!=IPPI_REFRESH_CHANGED) ){
			GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );
		}else{
			GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
		}
#endif
		// [S] <NSDV6> T.Bessho 2004/03/24 形状指定追加
		if( pDat->nType == BUTTON_TYPE_IMAGE ){
			if ( nFrameSize==0 && nEdgeColor < 0){
				if( wParam==IPPI_REFRESH_CHANGED ){
					// 形状指定で枠無しの時は塗りつぶしは不要
					/// todo . 2009/11/06 補正はしない！！！
//					rBounds.right++;
//					rBounds.bottom++;
					//	背景画を描画
					IPSSDispBack( pHandle, &rBounds, &rectFrame);
					//	重なっている部分を再描画
					partsData->nOverlap = 1;
					IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame,0);
					partsData->nOverlap = 0;
				}
				IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor,
							nSubColor,
							nFrameSize, 
							nUpperLeftColor,
							nLowerRightColor,
							nEdgeColor );
			}
			else {
				// 形状指定で枠ありの時は背景色は標準色になる
				nMainColor = 7;
				// IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor,
				IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor,
							nSubColor,
							nFrameSize, 
							nUpperLeftColor,
							nLowerRightColor,
							nEdgeColor );
			}
		} else {
			/* APT04-160:丸型で変更描画の場合は背景の描画を行う */
			if( ( (nType==IPSS_OVAL1) || ( nType == IPSS_RECT1 && nMainColor == -1 ) )
				&& (wParam==IPPI_REFRESH_CHANGED) ){
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.right++;
//				rBounds.bottom++;
				//	背景画を描画
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				//	重なっている部分を再描画
				partsData->nOverlap = 1;
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
				partsData->nOverlap = 0;
			}
			IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		}
		if( iRet == 2 ){
			TCHAR szImageFile[_MAX_PATH+1]		= {0};
			TCHAR szImageFilePath[_MAX_PATH+1]	= {0};
			IPSSGetBackImageFile( pHandle,szImageFile );
#ifdef _LINUX
			char cImageFile[_MAX_PATH+1] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szImageFile,
								-1, cImageFile, _MAX_PATH, NULL, NULL);
			_stprintf(szImageFilePath, ("%s"), FromPathCheck( cImageFile, -1 ) );
#else /*_LINUX*/
			_stprintf( szImageFilePath,TEXT("%s\\%s"),IPSSGetProjectPath(pHandle),szImageFile );
#endif /*_LINUX*/
			rect rInside;
			// 2000.2.11
			rInside.Xmin = (short)Inside.left;
			rInside.Xmax = (short)Inside.right;
			rInside.Ymin = (short)Inside.top;
			rInside.Ymax = (short)Inside.bottom;
#ifdef _UNICODE
			GetBitMapFileVir2_unicode(agsGS, szImageFilePath, &rInside);
#else
			GetBitMapFileVir2(agsGS, szImageFilePath, &rInside);
#endif
                    }
		    // 形状指定の時
		    if( pDat->nType == BUTTON_TYPE_IMAGE ){
		   	    // ファイルの指定(ON状態/OFF状態)はボタン操作と逆
			    if ( OnOff == 1 ){
				nBType = 0;
			    } else {
				nBType = 1;
			    }
			    if( pDat->pImageFile[nBType].pszFileName != NULL ) {
				// 2003.08.08 画像ﾃﾞｰﾀをﾌﾘｯｶさせると右下1ﾄﾞｯﾄ残骸が残る対策
				if( nFrameSize==0 && nEdgeColor >= 0){
					// 枠つきのときのみ画像ﾃﾞｰﾀを１ﾄﾞｯﾄ大きくする
					Inside.right +=1;
					Inside.bottom +=1;
				}
#ifdef _LINUX
			char	cFilName[BUTTON_LIBNAME_LENGTH+1] = {0};
			char	szFullPath[_MAX_PATH] = {0};

			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDat->pImageFile[nBType].pszFileName,
									-1, cFilName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
			sprintf( szFullPath,"%s", FromPathCheck( cFilName, -1 ) );
			    	
			/* NSV5:透過色有りをパラメータで指定するように変更 */
			IPSSDispImageFile( pHandle, agsGS, szFullPath, &Inside, IMG_DRAW_TRANS, 0, 0 );
#else /*_LINUX*/
				IPSSDispImageFile( pHandle, agsGS, pDat->pImageFile[nBType].pszFileName, &Inside, IMG_DRAW_TRANS, 0, 0 );
#endif /*_LINUX*/

		    }
		}
		// [E] <NSDV6> T.Bessho 2004/03/24	形状指定追加
		if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
		//銘板描画
		nCurLang = IPSSGetCurrentLanguage(pHandle);
		pCap = pDat->pCaption;		//OFFの銘板情報
		Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
		Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
		Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
		Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
		memcpy(&Caption.font,&pCap[ nCurLang ].font,sizeof(PANEL_FONT));		//  フォント情報 
		if(IPSSGetCaptionMode(pHandle)){		//部品のdevice名付き表示
			TCHAR szDevCap[SZ_ADD_STRING],szWork[SZ_ADD_STRING];// Y.Tsuji 95対応
			szDevCap[0]=0x00;
			if( pDat->nAction2 != 0 ){
				if( (pDat->nAction2 >= SPBUTTON_ACTION_DBLK_DIRECT)  &&
					(pDat->nAction2 <= SPBUTTON_ACTION_DBLK_COMMENT) ){
					GetDblkCaption( pHandle, szDevCap, pDat );
				}
			}else{
				switch(pDat->nAction){
				case SPBUTTON_ACTION_PAGE:           //  ページ換え(固定/間接)
					IPSSChangeDeviceString(pHandle,&pDat->addressPage,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						_tcscpy(szDevCap,szWork);
					} else {
	#ifdef _LINUX
							_stprintf(szDevCap,("%d"),pDat->pnlButton3Data.nPage);
	#else /*_LINUX*/
						_stprintf(szDevCap,_T("%d"),pDat->pnlButton3Data.nPage);
	#endif /*_LINUX*/
					}
	#ifdef _LINUX
					WCHAR szWide[8];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(P)", 3, szWide, sizeof(szWide) );
					_tcscat(szDevCap,szWide);
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\n", 1, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
						_tcscat(szDevCap,szWork);
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(W)", 3, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
					}
	#else /*_LINUX*/
					_tcscat(szDevCap,_T("(P)"));
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						_tcscat(szDevCap,_T("\n"));
						_tcscat(szDevCap,szWork);
						_tcscat(szDevCap,_T("(W)"));
					}
	#endif /*_LINUX*/
					break;
				case SPBUTTON_ACTION_PANELEND:       //  PANEL終了 
	#ifdef _LINUX
					_stprintf(szDevCap,"PEND");
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("PEND"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_SYSEND:         //  システム終了 
	#ifdef _LINUX
					_stprintf(szDevCap,"SYSEND");
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("SYSEND"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_PREV:           //  操作画面戻す 
	#ifdef _LINUX
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"PAGE-", 5, szWide, sizeof(szWide) );
	//				_tcscat(szDevCap,szWide);
					_tcscpy(szDevCap,szWide);	// 00.12.20 K.Konomi 修正
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\n", 1, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
						_tcscat(szDevCap,szWork);
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(W)", 3, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
					}
	#else /*_LINUX*/
					_tcscpy(szDevCap,_T("PAGE-"));
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						_tcscat(szDevCap,_T("\n"));
						_tcscat(szDevCap,szWork);
						_tcscat(szDevCap,_T("(W)"));
					}
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_NEXT:           //  操作画面進める 
	#ifdef _LINUX
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"PAGE+", 5, szWide, sizeof(szWide) );
	//				_tcscat(szDevCap,szWide);
					_tcscpy(szDevCap,szWide);	// 00.12.20 K.Konomi 修正
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"\n", 1, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
						_tcscat(szDevCap,szWork);
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(W)", 3, szWide, sizeof(szWide) );
						_tcscat(szDevCap,szWide);
					}
	#else /*_LINUX*/
					_tcscpy(szDevCap,_T("PAGE+"));
					IPSSChangeDeviceString(pHandle,&pDat->addressPageNo,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if(szWork[0]){
						_tcscat(szDevCap,_T("\n"));
						_tcscat(szDevCap,szWork);
						_tcscat(szDevCap,_T("(W)"));
					}
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_PAGE_LIST:		 //ページ換え(ポップアップ)
	#ifdef _LINUX
					_stprintf(szDevCap,("(POPUP)"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("POPUP"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_HCOPY:		     //	ハードコピー
	#ifdef _LINUX
					_stprintf(szDevCap,("(HCOPY)"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("HCOPY"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_KEYBUTTON:
	#ifdef _LINUX
					_stprintf(szDevCap,("KEYBUTTON"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("KEYBUTTON"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_DATATRANS:
	#ifdef _LINUX
					_stprintf(szDevCap,("DATATRANS"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("DATATRANS"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_POPUP:
	#ifdef _LINUX
					_stprintf(szDevCap,("PCTRL"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("PCTRL"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_SYSMENU:
	#ifdef _LINUX
					_stprintf(szDevCap,("SYSMENU"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("SYSMENU"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_BUZZER:
	#ifdef _LINUX
					_stprintf(szDevCap,("BUZZER"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("BUZZER"));
	#endif /* _LINUX */
					break;
				case SPBUTTON_ACTION_NOP:
	#ifdef _LINUX
					_stprintf(szDevCap,("NOP"));
	#else /* _LINUX */
					_tcscpy(szDevCap,_T("NOP"));
	#endif /* _LINUX */
					break;
	// ビデオ制御 2001.07.30 T.Shimizu↓
				case SPBUTTON_ACTION_VIDEO_CAPTURE :	//  ビデオキャプチャー
				case SPBUTTON_ACTION_VIDEO_CONTROL :	//  ビデオ画質調整
				case SPBUTTON_ACTION_VIDEO_OUTPUT :		//  視覚ｾﾝｻｰｺﾝｿｰﾙ出力
					GetVideoCaption(szDevCap, pDat);
					break;
	// ビデオ制御 2001.07.30 T.Shimizu↑
				default :
					break;
				}
			}
			Caption.nCaptionAttrH = 1;		//  銘板の位置 左端 
#ifdef _LINUX
			GsUnlockDctx( agsGS );		/*アドレス表示のため描画制限をはずす*/
#endif

			IPSSDrawAddress(hWnd,				//	ウィンドウハンドル
							agsGS,				//	GENIFA描画ハンドル
							r,					//	描画矩形
							szDevCap);			//	アドレス文字列

#ifdef _LINUX
			GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );	/*部品の領域をロック*/
#endif

		} else if(pCap[ nCurLang ].nStrlen > 0){
			if(pDat->bIndirectFCol){	// 銘板文字色間接指定(アドレスは言語共通)
				if (IPSSIsNumrSet(&partsData->numrCol)){
					IPSSIsNumrData(&partsData->numrCol,&nCol);
					Caption.font.bFontColor = (unsigned char)nCol;
				}
			}

				//Added by langxj 2006.12.29 --->
				if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
					 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
				}
				//Added by langxj 2006.12.29 <---

			/* NSV5:Windowsﾌｫﾝﾄ対応 */
			if( pDat->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
				IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
								&Inside, pDat->pTTBitmap[nCurLang], pDat->nOutline );
			} else {
				IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
								&Caption,		// 文字属性
								pCap[ nCurLang ].pszCaption, // 文字列
								&pDat->nFontNum[nCurLang], nMainColor );
			}
		}
		}
		}

		//Modefied by langxj 2007.1.12 --->
		if ( partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1 )	//  1:フリッカON
		//Modefied by langxj 2007.1.12 <---	
			FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);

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

		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nChanged = 1;
		}
#endif
		//	フリッカ中ならフリッカ描画
		//Added by langxj 2006.12.29 --->
		//if ( partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1 )	//  1:フリッカON
		//Added by langxj 2006.12.29 <---	
		//	FlickerParts( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult);

	}
	partsData->nDisp = 0;				//	表示中でない
	if( agsGS != NULL ){
		//printf("AGSWINDOW FLUSH\n");
		Display* disp = agsGS->windev.get();
		//XFlush( disp );
	}
	return TRUE;
}

#ifdef _LINUX
BOOL PBC_IPPIOnRefresh(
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

//////////////////////////////////////////////////////////////////////////////
//	機能	: 	ビデオ制御用表示文字列取得
//	
//	返り値	: 	なし
//
//	機能説明: 	アドレス表示用文字列を取得する
//				
void GetVideoCaption(
	TCHAR				*pszCaption,	// 文字列ポインタ
	PPANEL_BUTTON3_RUN	pDat )			// 部品情報
{
	TCHAR	szType[32];
	TCHAR	szData[32];

	// 文字列クリア
	pszCaption[0] = '\0';

	// ビデオキャプチャー
	if ( pDat->nAction == SPBUTTON_ACTION_VIDEO_CAPTURE ){
		_stprintf(szType,("Capture"));
		_tcscpy( pszCaption, szType );
		return;
	}

	// 画質調整
	if ( pDat->nAction == SPBUTTON_ACTION_VIDEO_CONTROL ){
		// 調整項目設定
		switch( pDat->func.VideoCtrl.nOption1 ){
		case VIDEO_DISP_INTENCITY :
			_stprintf( szType, ("Intensity ") );
			break;
		case VIDEO_DISP_BRIGHT :
			_stprintf( szType, ("Brightness ") );
			break;
		case VIDEO_DISP_DENSITY :
			_stprintf( szType, ("Depth ") );
			break;
		case VIDEO_DISP_CLEARITY :
			_stprintf( szType, ("Shade ") );
			break;
		case VIDEO_DISP_OUTLINE :
			_stprintf( szType, ("Outline ") );
			break;
		default :
			return;
			break;
		}

		// 調整量設定
		switch( pDat->func.VideoCtrl.nOption2 ){
		case VIDEO_CHANGE_P10 :
			_stprintf( szData, ("+10") );
			break;
		case VIDEO_CHANGE_P1 :
			_stprintf( szData, ("+1" ));
			break;
		case VIDEO_CHANGE_M1 :
			_stprintf( szData, ("-1") );
			break;
		case VIDEO_CHANGE_M10 :
			_stprintf( szData, ("-10") );
			break;
		case VIDEO_CHANGE_ON :
			_stprintf( szData, ("ON") );
			break;
		case VIDEO_CHANGE_OFF :
			_stprintf( szData, ("OFF") );
			break;
		default :
			return;
			break;
		}

		// 表示文字列設定
		_tcscpy( pszCaption, szType );
		_tcscat( pszCaption, szData );
		return;
	}

	// 視覚ｾﾝｻｰｺﾝｿｰﾙ出力
	if ( pDat->nAction == SPBUTTON_ACTION_VIDEO_OUTPUT ){
		switch( pDat->func.VideoCtrl.nOption1 ){
		case VIDEO_CNS_ENT :
			_stprintf( szType, ("ENT") );
			break;
		case VIDEO_CNS_TRIG :
			_stprintf( szType,( "TRIG" ));
			break;
		case VIDEO_CNS_ESC :
			_stprintf( szType, ("ESC") );
			break;
		case VIDEO_CNS_RIGHT :
			_stprintf( szType, ("RIGHT" ));
			break;
		case VIDEO_CNS_UP :
			_stprintf( szType, ("UP") );
			break;
		case VIDEO_CNS_DOWN :
			_stprintf( szType, ("DOWN") );
			break;
		case VIDEO_CNS_LEFT :
			_stprintf( szType, ("LEFT") );
			break;
		case VIDEO_CNS_SHIFT :
			_stprintf( szType, ("SHIFT") );
			break;
		default :
			return;
			break;
		}

		// 表示文字列設定
		_tcscpy( pszCaption, szType );
		return;
	}

	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* GetDblkCaptionの説明（NSV7で新規作成）\n
*   データブロック操作関連のアドレス表示用文字列を取得する\n
*
* @param TCHAR					*pszCaption		O:文字列のポインタ
* @param PPANEL_BUTTON3_RUN		pDat			I:部品設定
*
* @return	なし
*
* @see DrawParts
*
*/
void GetDblkCaption(
	void				*pHandle,
	TCHAR				*pszCaption,	// 文字列ポインタ
	PPANEL_BUTTON3_RUN	pDat )			// 部品情報
{
	// 文字列クリア
	pszCaption[0] = '\0';

	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC間処理
	if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
		switch( pDat->func.DblkDirect.nFunc ){
		case DBLKCMD_DIRECT_CSV_PLC :
			IPSSLoadString( pHandle, IDS_CMDBTNR_CSV_PLC, pszCaption );
			break;
		case DBLKCMD_DIRECT_PLC_CSV :
			IPSSLoadString( pHandle, IDS_CMDBTNR_PLC_CSV, pszCaption );
			break;
		case DBLKCMD_DIRECT_DELETE :
			IPSSLoadString( pHandle, IDS_CMDBTNR_DELREC, pszCaption );
			break;
		default:
			break;
		}
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC間処理
	else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
		switch( pDat->func.DblkInDirect.nFunc ){
		case DBLKCMD_DIRECT_CSV_PT :
			IPSSLoadString( pHandle, IDS_CMDBTNR_CSV_PT, pszCaption );
			break;
		case DBLKCMD_DIRECT_PT_CSV :
			IPSSLoadString( pHandle, IDS_CMDBTNR_PT_CSV, pszCaption );
			break;
		case DBLKCMD_DIRECT_PT_PLC :
			IPSSLoadString( pHandle, IDS_CMDBTNR_PT_PLC, pszCaption );
			break;
		case DBLKCMD_DIRECT_PLC_PT :
			IPSSLoadString( pHandle, IDS_CMDBTNR_PLC_PT, pszCaption );
			break;
		default:
			break;
		}
	}
	// [ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - ﾚｺｰﾄﾞｺﾒﾝﾄ読出し処理
	else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
		IPSSLoadString( pHandle, IDS_CMDBTNR_COMMENT, pszCaption );
	}

	return;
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
	PPANEL_BUTTON3_RUN partsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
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
	PPANEL_BUTTON3_RUN partsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;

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
	PPANEL_BUTTON3_RUN partsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;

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
