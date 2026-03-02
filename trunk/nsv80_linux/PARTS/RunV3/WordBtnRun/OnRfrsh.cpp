//	@(h) OnRfrsh.cpp

// @(s) 
//		Wordﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Wordﾎﾞﾀﾝ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructWordBtn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

long BcdGetNumrLong(int nType, WORD nDataType, NUM_NUM_RUN nnrVal, SHORT *fErr);

//Added by langxj 2006.12.28 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.28 <---




//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   ワードボタン部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PBW_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_BUTTON2_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;
	int iRet = 1;
	int nFlickerType= 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;
	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 &&
		IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1)
	{
		if(partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				(TCHAR *)partsData->szLibName,0);
		}
		if( iRet != 1 ){
			return TRUE;
		}
		
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox(pHandle,0,0,&rBounds,&rIn,0,-1,-1,partsData->nOutlineSize,-1,-1,(partsData->nOutline)? partsData->bOutlineCol[2]:-1);

		nFlickerType = IPSSGetFlickerType( pHandle, partsData->wFlickerIndex );
		partsData->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;

		switch( nFlickerType ){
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
* PBW_IsNumrValidの説明\n
*   ワードボタン部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PBW_IsNumrValid( PPANEL_BUTTON2_RUN partsData )
{
	if ( IPSSIsNumrValid(&partsData->numrCol1) == 0 )
		return FALSE;							//	色１間接指定データ値が無効
	if (partsData->nFrameOnOff && IPSSIsNumrValid(&partsData->numrFrame) == 0 )
		return FALSE;							//	高度な銘板切り換え用データ値が無効
	if (partsData->bIndirectFCol && IPSSIsNumrValid(&partsData->numrCol) == 0 )
		return FALSE;							//	文字色指定データ値が無効

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PBW_IsSecondRefreshの説明\n
*   ワードボタン部品の枠優先描画の2回目に更新描画を行うかを判定\n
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
void PBW_IsSecondRefresh( void* pHandle, PPANEL_BUTTON2_RUN partsData, short &nChanged  )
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
* PBW_CanDispの説明\n
*   ワードボタン部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.02.03 [NSV820]画面切換高速化
*/
BOOL PBW_CanDisp( void* pHandle, PPANEL_BUTTON2_RUN partsData, int wParam, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		PBW_IsSecondRefresh( pHandle, partsData, nChanged );
		break;
	}

	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		if( partsData->nAutoDispClear ){
			return FALSE;//描画しない。(自動復帰モードありで自動消去されている状態)
		}
	}

	if( !PBW_IsNumrValid( partsData ) ){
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

	partsData->nCommOK = 1;			//通信後にイベントを有効にするため
	partsData->nAutoDispClear = 0;
	
	return TRUE;//描画する
}

//////////////////////////////////////////////////////////////////////////////
/**
* PBW_IsDefaultの説明\n
*   ワードボタン部品の枠優先描画1回目のとき
*   一致/不一致の判定を行う。
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_BUTTON2_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.02.09 [NSV820]画面切換高速化
*/
BOOL PBW_IsDefault( void* pHandle, PPANEL_BUTTON2_RUN partsData )
{
	if( IPSSIsNumrValid(&partsData->numrWrite) ){
		return TRUE;
	}
	
	return FALSE;
}

/* XXX */
//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   ワードボタン部品の描画を行なう\n
*   NSV5:Windowsﾌｫﾝﾄ使用時はﾒﾓﾘに読み込んだBMPﾌｧｲﾙﾃﾞｰﾀを表示する\n
*        制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ(IPPI_DRAW_PARTS*)
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PBW_IPPIOnRefresh
*
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
*
* @note NSV5:Ver5.0以降のﾃﾞｰﾀ時、数値格納形式を考慮する。\n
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
	PPANEL_BUTTON2_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	DWORD dwBmpTrans;				/* BMP透過色 */
	BOOL  bShapeNoframe = FALSE;	/* 形状指定で枠無しフラグ */

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON2_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 

	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;

	nChanged = partsData->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.1 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		partsData->nChanged = 0;				//	変化フラグOFF
	}	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && partsData->nOverlap == 1 )
		return TRUE;

	if( !PBW_CanDisp( pHandle, partsData, wParam, nChanged ) ){
		return TRUE;
	}

	//	表示チェック
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ||
	     partsData->nAutoDispClear )
	{
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && ( nChanged == 1 || partsData->nAutoDispClear ))	//	変更箇所描画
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
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		ULONG ulData;
		NUM_NUM aNum,bNum;
		ulData = 0;	// メインカラー (-1:描画なし)
		if(partsData->nType==0){	// 直値書き込み時、書き込み値と一致していたときはbColor[1]の色
			memcpy(&aNum,&partsData->numrVal,sizeof(aNum));
			memcpy(&bNum,&partsData->numrWrite,sizeof(bNum));
			if(partsData->nAction == 0){	// 2bytes compare
				if(aNum.data.wData == bNum.data.wData)
					ulData = 1;
			} else {						// 4bytes compare
				if(aNum.data.lData == bNum.data.lData)
					ulData = 1;
			}
		}
		IPSSSetExtData( pHandle, 1, &ulData );
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(TCHAR *)partsData->szLibName,wParam);
	}

	// デフォルトの処理
	if( iRet >= 1 ){
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
		}

		//	描画実行
		{
		PPANEL_BUTTON2_RUN pDat;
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
		short OnOff,OnOff1;
		NUM_NUM aNum,bNum;
		short nBType;
		double	dVal1,dVal2;	// NSV5 比較用ﾜｰｸ変数
		short fErr;
		
		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;

		pDat = (PPANEL_BUTTON2_RUN)IPSSGetMyData(pHandle);

		//ボタン形状描画
		if (IPSSIsNumrSet(&pDat->numrCol1))
			IPSSIsNumrData(&pDat->numrCol1,&nMainColor);
		else
			nMainColor = pDat->bColor[0];	// メインカラー (-1:描画なし)
		if(pDat->nType==0){	// 直値書き込み時、書き込み値と一致していたときはbColor[1]の色
			// 2003.06.10 NSV5 V5ﾃﾞｰﾀは、格納形式が違うため別関数で検査する
			if (pDat->nBcdData && isnDataTypeBCD(pDat->nDataType) ) {
				// BCD
				dVal1=BcdGetNumrLong(0,pDat->nDataType,pDat->numrVal, &fErr);	// 書込み値を取り出す
				if (!fErr) {
					dVal2=BcdGetNumrLong(1,pDat->nDataType,pDat->numrWrite, &fErr);// モニタ値を取り出す
					if(!fErr && dVal1 == dVal2 && PBW_IsDefault( pHandle, pDat )  ) {			// 一致した場合は、一致色をセットする
						nMainColor = pDat->bColor[1];
					}
				}
			} else {
				// BCD以外
				memcpy(&aNum,&pDat->numrVal,sizeof(aNum));
				memcpy(&bNum,&pDat->numrWrite,sizeof(bNum));
				if(pDat->nAction == 0){	// 2bytes compare
					if ( (pDat->nDataType == IPSS_NUM_SEL_SINT) || (pDat->nDataType == IPSS_NUM_SEL_USINT) ){
						if (IPSSIsNumrDoubleByte(&pDat->numrVal, TYPE_NON) == IPSSIsNumrDoubleByte(&pDat->numrWrite, TYPE_NON) ){
							nMainColor = pDat->bColor[1];
						}
					}else{
						if(aNum.data.wData == bNum.data.wData && PBW_IsDefault( pHandle, pDat) )
							nMainColor = pDat->bColor[1];
					}
				} else {						// 4bytes compare
					if(aNum.data.lData == bNum.data.lData && PBW_IsDefault( pHandle, pDat) )
						nMainColor = pDat->bColor[1];
				}
			}
		}
		nType = IPSS_RECT1;					// 描画タイプ 
		nSubColor = -1;						// サブカラー (-1:描画なし)

		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		if(pDat->nFrameOnOff){	// 枠凹凸切り換え間接指定あり
			if (IPSSIsNumrSet(&pDat->numrFrame)){
				IPSSIsNumrData(&pDat->numrFrame,&OnOff);
			} else {
				OnOff = 0;
			}
			OnOff1 = pDat->nState;		// 00.10.19 K.Konomi 内の色・形のindexは別にしておく
		} else {
			// 左クリックされていないときは強制的にOFF状態
#ifndef _LINUX	/* WinEmuでも可能だが外部変数でステータス設定する必要あり */
			if ( ( GetKeyState(VK_LBUTTON) & 0x8000 ) == 0 ) pDat->nState=0;
#endif
/* NS_V11-06 直値の時にボタンにも凹状態にする 2001.06.14 T.Shimizu↓ */
			if ( pDat->nType==0 && wParam == IPPI_REFRESH_DRAW ){
				pDat->nState=0;							// 新規表示時はオフ表示にする
			}
			OnOff = pDat->nState;						// ボタン凸凹状態はタッチ状態による
			if(pDat->nType==0) OnOff1 = 0;				// 直値以外では内側の色と形はいつもオフ
			else			   OnOff1 = pDat->nState;
/* NS_V11-06 直値の時にボタンにも凹状態にする 2001.06.14 T.Shimizu↑ */
		}

		if( OnOff1 ){	// 00.10.19 K.Konomi 内の色・形のindexは別にしておく
			if (IPSSIsNumrSet(&pDat->numrCol2))
				IPSSIsNumrData(&pDat->numrCol2,&nMainColor);
			else
				nMainColor = pDat->bColor[2];	// メインカラー (-1:描画なし)
			if( pDat->nShape ){
				nBType = 0;
			}
		}else{
			if (IPSSIsNumrSet(&pDat->numrCol1))
				IPSSIsNumrData(&pDat->numrCol1,&nMainColor);
			else
				nMainColor = pDat->bColor[0];	// メインカラー (-1:描画なし)
			if( pDat->nShape ){
				nBType = 1;
			}
		}
		if(pDat->nType==0){	// 直値書き込み時、書き込み値と一致していたときはbColor[1]の色
			// 2003.06.10 NSV5 V5ﾃﾞｰﾀは、格納形式が違うため別関数で検査する
			if (pDat->nBcdData && isnDataTypeBCD(pDat->nDataType) ) {
				// BCD
				dVal1=BcdGetNumrLong(0,pDat->nDataType,pDat->numrVal, &fErr);	// 書込み値を取り出す
				if (!fErr) {
					dVal2=BcdGetNumrLong(1,pDat->nDataType,pDat->numrWrite, &fErr);// モニタ値を取り出す
					if(!fErr && dVal1 == dVal2 && PBW_IsDefault( pHandle, pDat) ) {			// 一致した場合は、一致色をセットする
						nMainColor = pDat->bColor[1];
						if( pDat->nShape ){	
							nBType = 2;
						}
					}
				}
			} else {
				// BCD以外
				memcpy(&aNum,&pDat->numrVal,sizeof(aNum));
				memcpy(&bNum,&pDat->numrWrite,sizeof(bNum));
				if(pDat->nAction == 0){// 1 byte or 2bytes compare
					if ( (pDat->nDataType == IPSS_NUM_SEL_SINT) || (pDat->nDataType == IPSS_NUM_SEL_USINT) ){
						// 1byte compare
						unsigned char	tmpType = (pDat->nDataType == IPSS_NUM_SEL_SINT) ? TYPE_CHAR : TYPE_BYTE;
						if (IPSSIsNumrDoubleByte(&pDat->numrVal, tmpType) == IPSSIsNumrDoubleByte(&pDat->numrWrite, tmpType) ){
							nMainColor = pDat->bColor[1];
							if( pDat->nShape ){
								nBType = 2;
							}
						}
					}else{
						// 2bytes compare
						if (aNum.data.wData == bNum.data.wData){
							nMainColor = pDat->bColor[1];
							if( pDat->nShape ){		// 2000.2.11 Bugfix
								nBType = 2;
							}
						}
					}	
				} else {						// 4bytes compare
					if(aNum.data.lData == bNum.data.lData && PBW_IsDefault( pHandle, pDat) ){
						nMainColor = pDat->bColor[1];
						if( pDat->nShape ){		// 2000.2.11 Bugfix
							nBType = 2;
						}
					}
				}
			}
		}
		if( pDat->nShape ){
			nMainColor = 7;
		}
		
		nType = IPSS_RECT1;					// 描画タイプ 
		nSubColor = -1;						// サブカラー (-1:描画なし)

		nFrameSize = pDat->nOutlineSize;			// 枠の幅 
		nUpperLeftColor =  pDat->bOutlineCol[(OnOff)? 1:0];	//  0:左と上 1:右と下 2:枠の縁取り色
		nLowerRightColor =  pDat->bOutlineCol[(OnOff)? 0:1];	//  0:左と上 1:右と下 2:枠の縁取り色
		if(pDat->nOutline == TRUE)
			nEdgeColor =  pDat->bOutlineCol[2];			//  0:左と上 1:右と下 2:枠の縁取り色
		else
			nEdgeColor =  -1;

		//add by langxj 2006.12.28 --->
		if (partsData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
			partsData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			if (partsData->bFlickerIn == FLICKER_PARTS_HIDE) {
				return TRUE;
			}
		} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
			//背景色を指定色にする
			if ( pDat->nShape ) {
				if( pDat->pImageFile[nBType].pszFileName == NULL )
					nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
			} else {
				nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
			}
		}
		//add by langxj 2006.12.28 <---	

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( partsData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		/* NSV5:形状指定のちらつき防止対策(形状指定枠無しで表示更新時はOFFｽｸﾘｰﾝ使用する) */
		/*      [形状指定枠無しで変更以外]の場合はOFFｽｸﾘｰﾝ使用しない */
		if( pDat->nShape && (nFrameSize==0) && (nEdgeColor<0) ){ bShapeNoframe = TRUE; }
		if( bShapeNoframe && (wParam!=IPPI_REFRESH_CHANGED) ){
			GsLockDctx( agsGS, 0, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );
		}else{
			GsLockDctx( agsGS, 1, (short)r->left, (short)r->top, (short)(r->right-r->left), (short)(r->bottom-r->top) );
		}
#endif
		if( bShapeNoframe ){
			// 形状指定で枠無しの時は背景塗りつぶしが必要
			if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				/* NSV5:透過色有無チェック処理追加 */
				dwBmpTrans = IPSSGetBmpTrans( pDat->pImageFile[nBType].pszFileName );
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
			IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		} else {
			if ( wParam==IPPI_REFRESH_CHANGED && nMainColor == -1 ){	//	変更箇所描画
				//	背景画を描画
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				// 00.12.1 K.Konomi 補正はこちら
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.right++;
//				rBounds.bottom++;
				//	重なっている部分を再描画
				partsData->nOverlap = 2;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				partsData->nOverlap = 0;
			}
			
			IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		}
		if( pDat->nShape ){
			if( pDat->pImageFile[nBType].pszFileName != NULL )
#ifdef _LINUX
			{
				char	cFile[_MAX_PATH]		= {0};
				char	szImageFile[_MAX_PATH]	= {0};
				
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pDat->pImageFile[nBType].pszFileName, 
									-1, cFile, _MAX_PATH, NULL, NULL);

				sprintf( szImageFile, "%s", FromPathCheck( cFile, -1 ) );
				/* NSV5:透過色有りをパラメータで指定するように変更 */
				IPSSDispImageFile( pHandle, agsGS, szImageFile, &Inside, IMG_DRAW_TRANS, 0, 0 );
			}
#else /*_LINUX*/
				IPSSDispImageFile( pHandle, agsGS, pDat->pImageFile[nBType].pszFileName, &Inside, 0, 0, 0 );
#endif /*_LINUX*/
		}
		if( iRet == 2 ){
			TCHAR szImageFile[_MAX_PATH+1]		= {0};
			TCHAR szImageFilePath[_MAX_PATH+1]	= {0};
			IPSSGetBackImageFile( pHandle,szImageFile );
#ifdef _LINUX
			char	cFile[_MAX_PATH] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szImageFile, 
								-1, cFile, _MAX_PATH, NULL, NULL);
			
			_stprintf( szImageFilePath, ("%s"), FromPathCheck( cFile, -1 ) );
			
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
		//add by langxj 2006.12.28 --->
		if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
		//add by langxj 2006.12.28 <---
		//銘板描画
		nCurLang = IPSSGetCurrentLanguage(pHandle);
		pCap = pDat->pCaption;		//OFFの銘板情報
		if(IPSSGetCaptionMode(pHandle)){
			TCHAR szDevCap[SZ_ADD_STRING],szWork[SZ_ADD_STRING];
			szDevCap[0]=0;
			IPSSChangeDeviceString(pHandle,&pDat->addressWrite,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			_tcscat(szDevCap,szWork);
			Caption.nCaptionAttrH = 1;		//  銘板の位置 左端 
			Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
			Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
			Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy(&Caption.font,&pCap[ nCurLang ].font,sizeof(PANEL_FONT));					//  フォント情報 
		
#ifdef _LINUX			
			GsUnlockDctx( agsGS );				/*アドレス表示のため描画制限をはずす*/	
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

		} else if(pCap[ nCurLang ].nStrlen > 0)	{
			Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
			Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
			Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
			Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy(&Caption.font,&pCap[ nCurLang ].font,sizeof(PANEL_FONT));		//  フォント情報 
			if(pDat->bIndirectFCol){	// 銘板文字色間接指定(アドレスは言語共通)
				if (IPSSIsNumrSet(&partsData->numrCol)){
					IPSSIsNumrData(&partsData->numrCol,&nCol);
					Caption.font.bFontColor = (unsigned char)nCol;
				}
			}

				//add by langxj 2006.12.28 --->
				if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
					 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
				}
				//add by langxj 2006.12.28 <---
				
			/* NSV5:Windowsﾌｫﾝﾄ対応 */
			if( pDat->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
				IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
								&Inside, pDat->pTTBitmap[nCurLang], pDat->nOutline );
			} else {
				// todo 1.
				IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
								&Caption,		// 文字属性
								pCap[ nCurLang ].pszCaption, // 文字列
								&pDat->nFontNum[nCurLang], nMainColor );
			}
		}
		}
		}	/* 描画処理ブロックの終了の括弧 */

		//add by langxj 2006.12.28 --->
		if (partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1)	//  1:フリッカON
		//add by langxj 2006.12.28 <---	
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
#endif

		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nChanged = 1;
		}
#endif

	}
	partsData->nDisp = 0;				//	表示中でない

	return TRUE;
}

#ifdef _LINUX
BOOL PBW_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

#ifdef DEBGPRN
	printf( "WORDBTN Call OnRefresh(%d)\n", wParam );
#endif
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
	PPANEL_BUTTON2_RUN partsData = (PPANEL_BUTTON2_RUN)IPSSGetMyData(pHandle);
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
	PPANEL_BUTTON2_RUN partsData = (PPANEL_BUTTON2_RUN)IPSSGetMyData(pHandle);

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
	PPANEL_BUTTON2_RUN partsData = (PPANEL_BUTTON2_RUN)IPSSGetMyData(pHandle);
 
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
