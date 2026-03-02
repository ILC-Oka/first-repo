//	@(h) OnRefresh.cpp

// @(s) 
//		ON/OFFﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ON/OFFﾎﾞﾀﾝ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "StructOnOffBtn.h"
#include <stdio.h>
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA* wincmn;
#define MARU_NO_OFFSCREEN	/* NSV6:丸型部品をOFFｽｸﾘｰﾝ処理しない場合は定義する */0

//Added by langxj 2006.12.28 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.28 <---

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   ON/OFFボタン部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PB_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_BUTTON1_RUN partsData;
	RECT rBounds, rectFrame,rIn;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType;	// 矩形か丸型か
	int iRet=1;
	int nFlickerType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;
	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		if(partsData->szLibName[0]){
			IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
			iRet = IPSSCallUserDllFunc(pHandle,
				(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
				partsData->szLibName,0);
		}
		if( iRet != 1 ) return TRUE;
		if(partsData->nType==BUTTON_TYPE_SIMPLEO1 || partsData->nType==BUTTON_TYPE_SIMPLEO2 || 
			partsData->nType==BUTTON_TYPE_SIMPLEO3){
			nType = 1;
		} else {
			nType = 0;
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
* PB_IsNumrValidの説明\n
*   OnOffボタン部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_BUTTON1_RUN		partsData	部品ハンドル(OnOffボタン)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PB_IsNumrValid( PPANEL_BUTTON1_RUN partsData )
{
	if ( IPSSIsNumrValid(&partsData->numrWrite) == 0 )
		return FALSE;							//	書き込み用データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrDisp) == 0 )
		return FALSE;							//	表示アドレス1用データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrDisp2) == 0 )
		return FALSE;							//	表示アドレス2用データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrCol1) == 0 )
		return FALSE;							//	色１間接指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrCol2) == 0 )
		return FALSE;							//	色２間接指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrCol3) == 0 )
		return FALSE;							//	色３間接指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrCol4) == 0 )
		return FALSE;							//	色４間接指定データ値が無効
	if ( IPSSIsNumrValid(&partsData->numrCapSel) == 0 )
		return FALSE;							//	銘板切り換え用データ値が無効
	if ( partsData->nFrameOnOff && IPSSIsNumrValid(&partsData->numrFrame) == 0 )
		return FALSE;							//	高度な銘板切り換え用データ値が無効
	if (partsData->bIndirectFCol && IPSSIsNumrValid(&partsData->numrCol) == 0 )
		return FALSE;							//	文字色用データ値が無効

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PB_IsSecondRefreshの説明\n
*   ONOFFボタン部品の枠優先描画の2回目に更新描画を行うかを判定\n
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
void PB_IsSecondRefresh( void* pHandle, PPANEL_BUTTON1_RUN partsData, short &nChanged )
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
*   OnOffボタン部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_BUTTON1_RUN		partsData	部品ハンドル(OnOffボタン)
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL PB_CanDisp( void* pHandle, PPANEL_BUTTON1_RUN partsData, int wParam, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		PB_IsSecondRefresh( pHandle, partsData, nChanged );
		break;
	}
	
	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		if( partsData->nAutoDispClear ){
			return FALSE;//描画しない。(自動復帰モードありで自動消去されている状態)
		}
	}

	if( !PB_IsNumrValid( partsData ) ){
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
* DrawPartsの説明\n
*   ONOFFボタン部品の描画を行なう\n
*   NSV5:Windowsﾌｫﾝﾄ使用時はﾒﾓﾘに読み込んだBMPﾌｧｲﾙﾃﾞｰﾀを表示する\n
*        制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PB_IPPIOnRefresh
* @note [NSV5]IPSSDispImageFileのパラメータに透過色有りを指定する
*
* @todo 1.	2007.04.28 [NSV700] コンテンツ機能不具合NO.15
*								ON/OFFボタンの1024文字列の表示エラー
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
	short nChanged;
	short nCol;
	PPANEL_BUTTON1_RUN partsData;
	RECT rBounds, rectFrame;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON1_RUN)pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	PIPPI_DRAW_PARTS pidpDraw; 
	TCHAR szDispFile[_MAX_PATH+1]={0};
	short nBmpNo;
	DWORD dwBmpTrans;				/* BMP透過色 */
	BOOL  bShapeNoframe = FALSE;	/* 形状指定で枠無しフラグ */
	TCHAR szWork[64];
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

#ifdef DBPRN
	printf( "OnOff Btn Disp (DrawParts wParam=%d)\n", wParam );
#endif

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

	if( !PB_CanDisp( pHandle, partsData, wParam, nChanged ) ){
		return TRUE;
	}

	//	表示チェック
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0
	  || IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0
	  || partsData->nAutoDispClear ){
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && ( nChanged == 1 || partsData->nAutoDispClear ) )	//	変更箇所描画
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

	if( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 ){	//	変更箇所描画
		return TRUE;							//	変更なし
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );

	partsData->nDisp = 1;				//	表示中
	
	// 	ユーザ部品描画
	if(partsData->szLibName[0]){
		ULONG ulData[4];
		switch(partsData->nType)	//ボタン種類
		{
		case BUTTON_TYPE_SIMPLE :	//  矩形シンプル(Type1) 
		case BUTTON_TYPE_SIMPLEO1 :	//  丸型シンプル(Type1)
			if(partsData->numrWrite.data.wData){	//書き込みdata
				ulData[0] = 1;
			} else {
				ulData[0] = 0;
			}
			break;
		case BUTTON_TYPE_SIMPLE2 :	//  矩形シンプル(Type2)
		case BUTTON_TYPE_SIMPLEO2 :	//  丸型シンプル(Type2)
			if(partsData->numrDisp.data.wData){	//表示用data
				ulData[0] = 1;
			} else {
				ulData[0] = 0;
			}
			break;
		case BUTTON_TYPE_SIMPLE3 :	//  矩形シンプル(Type3)
		case BUTTON_TYPE_SIMPLEO3 :	//  丸型シンプル(Type3)
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				ulData[0] = 1;
			else
				ulData[0] = 0;
			if(partsData->numrDisp2.data.wData)	//表示ｱﾄﾞﾚｽ2data
				ulData[1] = 1;
			else
				ulData[1] = 0;
			break;
		case BUTTON_TYPE_TYPE1 :	//  2照光(Type1) 矩形上下２分
		case BUTTON_TYPE_TYPE3 :	//  2照光(Type3) 矩形＋左上丸
			if(partsData->numrWrite.data.wData)	//書き込みｱﾄﾞﾚｽdata
				ulData[0] = 1;
			else
				ulData[0] = 0;
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				ulData[1] = 1;
			else
				ulData[1] = 0;
			break;
		case BUTTON_TYPE_TYPE2 :	//  2照光(Type2) 矩形上下２分
		case BUTTON_TYPE_TYPE4 :	//  2照光(Type4) 矩形＋左上丸
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				ulData[0] = 1;
			else
				ulData[0] = 0;
			if(partsData->numrDisp2.data.wData)	//表示ｱﾄﾞﾚｽ2data
				ulData[1] = 1;
			else
				ulData[1] = 0;
			break;
		}
		IPSSSetExtData( pHandle, 2, ulData );
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,partsData->szLibName,wParam);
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
		int nCurLang,nLangSize;
		short OnOff=0,OnOff1,OnOff2;
/*2004/04/26 Simple(Type2-2)の押下色設定↓　*/
		short nTouchOn = 0;
/*2004/04/26 Simple(Type2-2)の押下色設定↑　*/
		
		hWnd = ((PIPPI_DRAW_PARTS)lParam)->hWnd;
		r = &((PIPPI_DRAW_PARTS)lParam)->r;

		//ボタン形状描画
		switch(partsData->nType)	//ボタン種類
		{
		case BUTTON_TYPE_SIMPLE :	//  矩形シンプル(Type1) 
		case BUTTON_TYPE_SIMPLEO1 :	//  丸型シンプル(Type1)
			if(partsData->numrWrite.data.wData){	//書き込みdata
				OnOff = 1;
				if (IPSSIsNumrSet(&partsData->numrCol2))
					IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
				else
					nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
			} else {
				OnOff = 0;
				if (IPSSIsNumrSet(&partsData->numrCol1))
					IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
				else
					nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
			}
			nType = (partsData->nType==BUTTON_TYPE_SIMPLE)? IPSS_RECT1:IPSS_OVAL1;		// 描画タイプ 
			nSubColor = -1;						// サブカラー (-1:描画なし)
			break;
		case BUTTON_TYPE_SIMPLE2 :	//  矩形シンプル(Type2)
		case BUTTON_TYPE_SIMPLEO2 :	//  丸型シンプル(Type2)
/*2004/04/26 Simple(Type2-2)の押下色設定↓　*/
			if(partsData->nTouchColorSel == 1){		//	Simple(Type2-2)
				if(partsData->nTouchOn != 0){			//ボタン押下、ON色で表示する
					nTouchOn = 1;
					if (IPSSIsNumrSet(&partsData->numrCol2)){
						IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
					}else{
						nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
					}
				}else{					//通常状態、表示用アドレスと連動して表示する
					if(partsData->numrDisp.data.wData){	//表示用data
						OnOff = 1;
						if (IPSSIsNumrSet(&partsData->numrCol2))
							IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
						else
							nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
					} else {
						OnOff = 0;
						if (IPSSIsNumrSet(&partsData->numrCol1))
							IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
						else
							nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
					}
				}
			}else{										//	Simple(Type2-1)
				if(partsData->numrDisp.data.wData){	//表示用data
					OnOff = 1;
					if (IPSSIsNumrSet(&partsData->numrCol2))
						IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
					else
						nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
				} else {
					OnOff = 0;
					if (IPSSIsNumrSet(&partsData->numrCol1))
						IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
					else
						nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
				}
			}
/*2004/04/26 Simple(Type2-2)の押下色設定↑　*/
			nType = (partsData->nType==BUTTON_TYPE_SIMPLE2)? IPSS_RECT1:IPSS_OVAL1;		// 描画タイプ 
			nSubColor = -1;						// サブカラー (-1:描画なし)
			break;
		case BUTTON_TYPE_SIMPLE3 :	//  矩形シンプル(Type3)
		case BUTTON_TYPE_SIMPLEO3 :	//  丸型シンプル(Type3)
			OnOff = 0;
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				OnOff |= 1;
			if(partsData->numrDisp2.data.wData)	//表示ｱﾄﾞﾚｽ2data
				OnOff |= 2;
			if(OnOff==0){
				if (IPSSIsNumrSet(&partsData->numrCol1))
					IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
				else
					nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
			} else if(OnOff==1){
				if (IPSSIsNumrSet(&partsData->numrCol2))
					IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
				else
					nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
			} else if(OnOff==2){
				if (IPSSIsNumrSet(&partsData->numrCol3))
					IPSSIsNumrData(&partsData->numrCol3,&nMainColor);
				else
					nMainColor = partsData->bColor[3];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol4))
					IPSSIsNumrData(&partsData->numrCol4,&nMainColor);
				else
					nMainColor = partsData->bColor[2];	// メインカラー (-1:描画なし)
			}
			nType = (partsData->nType==BUTTON_TYPE_SIMPLE3)? IPSS_RECT1:IPSS_OVAL1;		// 描画タイプ 
			nSubColor = -1;						// サブカラー (-1:描画なし)
			break;
		case BUTTON_TYPE_TYPE1 :	//  2照光(Type1) 矩形上下２分
			if(partsData->numrWrite.data.wData)	//書き込みｱﾄﾞﾚｽdata
				OnOff1 = 1;
			else
				OnOff1 = 0;
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				OnOff2 = 1;
			else
				OnOff2 = 0;
			nType = (partsData->nType==BUTTON_TYPE_TYPE1)? IPSS_RECT2:IPSS_RECT3;		// 矩形内部2色:左上円形
			if(OnOff1==0){
				if (IPSSIsNumrSet(&partsData->numrCol1))
					IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
				else
					nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol2))
					IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
				else
					nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
			}
			if(OnOff2==0){
				if (IPSSIsNumrSet(&partsData->numrCol3))
					IPSSIsNumrData(&partsData->numrCol3,&nSubColor);
				else
					nSubColor = partsData->bColor[3];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol4))
					IPSSIsNumrData(&partsData->numrCol4,&nSubColor);
				else
					nSubColor = partsData->bColor[2];	// メインカラー (-1:描画なし)
			}
			break;
		case BUTTON_TYPE_TYPE3 :	//  2照光(Type3) 矩形＋左上丸
			if(partsData->numrWrite.data.wData)	//書き込みｱﾄﾞﾚｽdata
				OnOff2 = 1;
			else
				OnOff2 = 0;
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data  こちらが小丸(nMainColor)
				OnOff1 = 1;
			else
				OnOff1 = 0;
			nType = (partsData->nType==BUTTON_TYPE_TYPE1)? IPSS_RECT2:IPSS_RECT3;		// 矩形内部2色:左上円形
			if(OnOff1==0){
				if (IPSSIsNumrSet(&partsData->numrCol1))
					IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
				else
					nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol2))
					IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
				else
					nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
			}
			if(OnOff2==0){
				if (IPSSIsNumrSet(&partsData->numrCol3))
					IPSSIsNumrData(&partsData->numrCol3,&nSubColor);
				else
					nSubColor = partsData->bColor[3];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol4))
					IPSSIsNumrData(&partsData->numrCol4,&nSubColor);
				else
					nSubColor = partsData->bColor[2];	// メインカラー (-1:描画なし)
			}
			break;
		case BUTTON_TYPE_TYPE2 :	//  2照光(Type2) 矩形上下２分
		case BUTTON_TYPE_TYPE4 :	//  2照光(Type4) 矩形＋左上丸
			if(partsData->numrDisp.data.wData)	//表示ｱﾄﾞﾚｽ1data
				OnOff1 = 1;
			else
				OnOff1 = 0;
			if(partsData->numrDisp2.data.wData)	//表示ｱﾄﾞﾚｽ2data
				OnOff2 = 1;
			else
				OnOff2 = 0;
			nType = (partsData->nType==BUTTON_TYPE_TYPE2)? IPSS_RECT2:IPSS_RECT3;		// 矩形内部2色:左上円形
			if(OnOff1==0){
				if (IPSSIsNumrSet(&partsData->numrCol1))
					IPSSIsNumrData(&partsData->numrCol1,&nMainColor);
				else
					nMainColor = partsData->bColor[1];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol2))
					IPSSIsNumrData(&partsData->numrCol2,&nMainColor);
				else
					nMainColor = partsData->bColor[0];	// メインカラー (-1:描画なし)
			}
			if(OnOff2==0){
				if (IPSSIsNumrSet(&partsData->numrCol3))
					IPSSIsNumrData(&partsData->numrCol3,&nSubColor);
				else
					nSubColor = partsData->bColor[3];	// メインカラー (-1:描画なし)
			} else {
				if (IPSSIsNumrSet(&partsData->numrCol4))
					IPSSIsNumrData(&partsData->numrCol4,&nSubColor);
				else
					nSubColor = partsData->bColor[2];	// メインカラー (-1:描画なし)
			}
			break;
		case BUTTON_TYPE_IMAGE1:
			if(partsData->numrWrite.data.wData){	//書き込みｱﾄﾞﾚｽdata
				if( partsData->pImageFile[0].pszFileName != NULL )
					_tcscpy( szDispFile, partsData->pImageFile[0].pszFileName );
			}else{
				if( partsData->pImageFile[1].pszFileName != NULL )
					_tcscpy( szDispFile, partsData->pImageFile[1].pszFileName );
			}
			nType = IPSS_RECT1;		// 描画タイプ 
			nMainColor = 7;
			nSubColor = -1;			// サブカラー (-1:描画なし)
			break;
		case BUTTON_TYPE_IMAGE2:
			///2004.06.03 形状指定Type2-2を追加
			if(partsData->nTouchColorSel == 1){		//	Type2-2
				if(partsData->nTouchOn != 0){			//ボタン押下、ON色で表示する
					nTouchOn = 1;
					if( partsData->pImageFile[0].pszFileName != NULL )
							_tcscpy( szDispFile, partsData->pImageFile[0].pszFileName );
				}else{					//通常状態、表示用アドレスと連動して表示する
					if(partsData->numrDisp.data.wData){	//表示用data
						OnOff = 1;
						if( partsData->pImageFile[0].pszFileName != NULL )
							_tcscpy( szDispFile, partsData->pImageFile[0].pszFileName );					
					} else {
						OnOff = 0;
						if( partsData->pImageFile[1].pszFileName != NULL )
							_tcscpy( szDispFile, partsData->pImageFile[1].pszFileName );
					}
				}
			}else{
				if(partsData->numrDisp.data.wData){	//表示ｱﾄﾞﾚｽdata
					if( partsData->pImageFile[0].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[0].pszFileName );
				}else{
					if( partsData->pImageFile[1].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[1].pszFileName );
				}				
			}
			nType = IPSS_RECT1;		// 描画タイプ
			nMainColor = 7;
			nSubColor = -1;			// サブカラー (-1:描画なし)
			break;
		case BUTTON_TYPE_IMAGE3:
			// 2000.2.11 Bugfix
			if(partsData->numrDisp2.data.wData){	//表示2ｱﾄﾞﾚｽdata
				if(partsData->numrDisp.data.wData){	//表示1ｱﾄﾞﾚｽdata
					if( partsData->pImageFile[2].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[2].pszFileName );
				} else {
					if( partsData->pImageFile[3].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[3].pszFileName );
				}
			}else{
				if(partsData->numrDisp.data.wData){	//表示1ｱﾄﾞﾚｽdata
					if( partsData->pImageFile[0].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[0].pszFileName );
				} else {
					if( partsData->pImageFile[1].pszFileName != NULL )
						_tcscpy( szDispFile, partsData->pImageFile[1].pszFileName );
				}
			}
			nType = IPSS_RECT1;		// 描画タイプ 
			nMainColor = 7;
			nSubColor = -1;			// サブカラー (-1:描画なし)
			break;
		}
		if( iRet == 2 ){
			nMainColor = -1;
			nSubColor = -1;
		}
		nFrameSize = partsData->nOutlineSize;			// 枠の幅 
		if(partsData->nFrameOnOff){	// 枠凹凸切り換え間接指定あり
			if (IPSSIsNumrSet(&partsData->numrFrame)){
				IPSSIsNumrData(&partsData->numrFrame,&OnOff);
			} else {
				OnOff = 0;
			}
		} else {
			if(partsData->nAction == BUTTON_ACTION_ALTERNATE)
				IPSSIsNumrData(&partsData->numrWrite,&OnOff);
			else
				OnOff = partsData->nState;
		}
		nUpperLeftColor =  partsData->bOutlineCol[(OnOff)? 1:0];	//  0:左と上 1:右と下 2:枠の縁取り色
		nLowerRightColor =  partsData->bOutlineCol[(OnOff)? 0:1];	//  0:左と上 1:右と下 2:枠の縁取り色
		if(partsData->nOutline == TRUE)
			nEdgeColor =  partsData->bOutlineCol[2];			//  0:左と上 1:右と下 2:枠の縁取り色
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
			if( szDispFile[0] == 0 )
			    nMainColor = IPSSGetFlickerColor(pHandle, partsData->wFlickerIndex);
		}
		//add by langxj 2006.12.28 <---

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( partsData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		/* NSV5:形状指定のちらつき防止対策(形状指定枠無しで表示更新時はOFFｽｸﾘｰﾝ使用する) */
		/*      [丸型]または[形状指定枠無しで変更以外]の場合はOFFｽｸﾘｰﾝ使用しない */
		if( (szDispFile[0]!=0) && (nFrameSize==0) && (nEdgeColor<0) ){ bShapeNoframe = TRUE; }
#ifdef MARU_NO_OFFSCREEN
		if( (nType==IPSS_OVAL1) || (bShapeNoframe && (wParam!=IPPI_REFRESH_CHANGED)) ){
#else
		if( ((nType==IPSS_OVAL1) || bShapeNoframe) && (wParam!=IPPI_REFRESH_CHANGED) ){
#endif
			GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );
		}else{
			GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
		}
#endif

#ifndef MARU_NO_OFFSCREEN
		if( nType==IPSS_OVAL1 ){
			/* 丸型でちらつき対策をするので変更時は背景から描画する */
			if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				//	背景画を描画
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.right++;// 補正
//				rBounds.bottom++;// 補正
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
		} else
#endif
		if( bShapeNoframe ){
			if ( wParam==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
				/* NSV5:透過色有無チェック処理追加 */
				dwBmpTrans = IPSSGetBmpTrans( szDispFile );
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
			// 形状指定で枠無しの時は立体枠描画不要
			IPSSDrawBox(pHandle, hWnd, NULL, r, &Inside, nType, nMainColor,
						nSubColor,
						nFrameSize, 
						nUpperLeftColor,
						nLowerRightColor,
						nEdgeColor );
		} else {
			if ( wParam == IPPI_REFRESH_CHANGED && nMainColor == -1 ){	//	変更箇所描画
				//	背景画を描画
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.right++;// 補正
//				rBounds.bottom++;// 補正
				//	重なっている部分を再描画
				partsData->nOverlap = 2;
				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				partsData->nOverlap = 0;
			}
			
			//add by langxj 2006.12.28 --->
			if ((partsData->bFlickerIn == FLICKER_PARTSCOLOR_SPECIFICATION ||
				 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) &&
				(partsData->nType == BUTTON_TYPE_TYPE1 ||
			     partsData->nType == BUTTON_TYPE_TYPE2 ||
				 partsData->nType == BUTTON_TYPE_TYPE3 ||
				 partsData->nType == BUTTON_TYPE_TYPE4)) {
				IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, IPSS_RECT1, nMainColor,
							nSubColor,
							nFrameSize, 
							nUpperLeftColor,
							nLowerRightColor,
							nEdgeColor );
			} else {
				//add by langxj 2006.12.28 <---
				IPSSDrawBox(pHandle, hWnd, agsGS, r, &Inside, nType, nMainColor,
							nSubColor,
							nFrameSize, 
							nUpperLeftColor,
							nLowerRightColor,
							nEdgeColor );
			}
		}

		if( iRet == 2 ){
			TCHAR szImageFile[_MAX_PATH+1]		 = {0};
			TCHAR szImageFilePath[_MAX_PATH+1]	 = {0};
			IPSSGetBackImageFile( pHandle,szImageFile );
#ifdef _LINUX
			char cImageFile[_MAX_PATH+1] = {0};;
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szImageFile,
								-1, cImageFile, _MAX_PATH, NULL, NULL);

			_stprintf( szImageFilePath, ("%s"), FromPathCheck( cImageFile, -1 ) );
			
#else /*_LINUX*/
			_stprintf( szImageFilePath,TEXT("%s\\%s"),IPSSGetProjectPath(pHandle),szImageFile );
#endif /*_LINUX*/
			rect rInside;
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
		if( szDispFile[0] != 0 )
#ifdef _LINUX
		{
			char	cFilName[BUTTON_LIBNAME_LENGTH+1] = {0};
			char	szFullPath[_MAX_PATH] = {0};
			
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szDispFile,
									-1, cFilName, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
			sprintf( szFullPath,"%s", FromPathCheck( cFilName, -1 ) );
			
			/* NSV5:透過色有りをパラメータで指定するように変更 */
			IPSSDispImageFile( pHandle, agsGS, szFullPath, &Inside, IMG_DRAW_TRANS, 0, 0 );
		}
#else /*_LINUX*/
			IPSSDispImageFile( pHandle, agsGS, szDispFile, &Inside, 0, 0, 0 );
#endif /*_LINUX*/

		//add by langxj 2006.12.28 --->
		if (partsData->bFlickerIn != FLICKER_LABEL_HIDE) {
		//add by langxj 2006.12.28 <---
		//銘板描画
		nCurLang = IPSSGetCurrentLanguage(pHandle);
		nLangSize = IPSSGetLanguageNum(pHandle);
		if(IPSSGetCaptionMode(pHandle)){
			TCHAR szDevCap[SZ_ADD_STRING*3],szWork[SZ_ADD_STRING]; //アドレス文字列のサイズを変更 2008.01.28
			pCap = partsData->pCaption;		//OFFの銘板情報
			szDevCap[0]=0;
			IPSSChangeDeviceString(pHandle,&partsData->addressWrite,szWork, sizeof(szWork) ); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			_tcscat(szDevCap,szWork);
#ifdef _LINUX
			WCHAR szWide[8];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(W)\n", 4, szWide, sizeof(szWide) );
			szWide[wcslen(szWide)] = L'\0';
			_tcscat(szDevCap,szWide);
#else /* _LINUX*/
			_tcscat(szDevCap,_T("(W)\n"));
#endif /* _LINUX*/
			IPSSChangeDeviceString(pHandle,&partsData->addressDisp,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			if(szWork[0]){
				_tcscat(szDevCap,szWork);
#ifdef _LINUX
				WCHAR szWide[8];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(R1)\n", 5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide)] = L'\0';
				_tcscat(szDevCap,szWide);
#else /* _LINUX*/
				_tcscat(szDevCap,_T("(R1)\n"));
#endif /* _LINUX*/
			}
			IPSSChangeDeviceString(pHandle,&partsData->addressDisp2,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			if(szWork[0]){
				_tcscat(szDevCap,szWork);
#ifdef _LINUX
				WCHAR szWide[8];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(R2)", 4, szWide, sizeof(szWide) );
				szWide[wcslen(szWide)] = L'\0';
				_tcscat(szDevCap,szWide);
#else /* _LINUX*/
				_tcscat(szDevCap,_T("(R2)"));
#endif /* _LINUX*/
			}

#ifdef _LINUX
			// lock-unlockは部品単位で行う
			GsUnlockDctx( agsGS );		/*アドレス表示のため描画制限をはずす*/

			//2001/07/24 t.baba 追加 (アドレス表示改善) start 
			
			IPSSDrawAddress(
							hWnd,				//	ウィンドウハンドル
							agsGS,				//	GENIFA描画ハンドル
							r,					//	描画矩形
							szDevCap);			//	アドレス文字列

			//2001/07/24 t.baba 追加 end 

			GsLockDctx( agsGS, 0, r->left, r->top, r->right-r->left, r->bottom-r->top );	/*部品の領域をロック*/

#else
			Caption.nCaptionAttrH = 1;		//  銘板の位置 左端 
			Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
			Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
			Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
			memcpy(&Caption.font,&pCap[ nCurLang ].font,sizeof(PANEL_FONT));					//  フォント情報 
				
				//add by langxj 2006.12.28 ↓
				if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
					 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
				}
				//add by langxj 2006.12.28 ↑
			// todo 2.
			IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
						&Caption,		// 文字属性
						szDevCap,		// 文字列
						&partsData->nFontNum[nCurLang], nMainColor );
#endif
		} else {
			if (partsData->bCapChange){		// ON/OFF銘板切換あり
				if(partsData->addressCapSel.nType > TYPE_WORD){	// 銘板切り換え間接指定あり
					if (IPSSIsNumrSet(&partsData->numrCapSel))
						IPSSIsNumrData(&partsData->numrCapSel,&OnOff);
				} else {
					///2004.06.03 表示ｱﾄﾞﾚｽに連動を追加
					//IPSSIsNumrData(&partsData->numrWrite,&OnOff);
					WCHAR szWK[1+1];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"2", -1, szWK, sizeof(szWK) );
					IPSSChangeDeviceString( pHandle, &partsData->addressCapSel, szWork, sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
					if( _tcsicmp( szWork, szWK ) == 0 ){		/// 表示ｱﾄﾞﾚｽに連動
						IPSSIsNumrData( &partsData->numrDisp, &OnOff );
					}else{										/// 書込みｱﾄﾞﾚｽに連動
						IPSSIsNumrData( &partsData->numrWrite, &OnOff );
					}
				}
			}

/*2004/04/26 Simple(Type2-2)の押下時にON銘板を表示↓　*/
			if((OnOff == 0 && !nTouchOn) || !partsData->bCapChange ){	//0:OFF 1:ON  もしくは固定銘板の時
/*2004/04/26 Simple(Type2-2)の押下時にON銘板を表示↑　*/
				pCap = partsData->pCaption;		//OFFの銘板情報
				if( partsData->bCapChange ){
					nBmpNo = nCurLang * 2;
				}else{
					nBmpNo = nCurLang;
				}
			}else{
				pCap = partsData->pCaptionOn;	//ONの銘板情報
				nBmpNo = nCurLang * 2 + 1;
			}
			// @todo 1. 2007.03.28 [NSV700]コンテンツ機能
			if ((OnOff == 0 && !nTouchOn) || !partsData->bCapChange) {
				//@todo 5. 2007.04.28 [NSV700] コンテンツ機能不具合NO.15↓
				if (partsData->pOption && partsData->pOption->nTxtTableOff && partsData->pOption->nSetTxtTableOff) {// 文字列テーブル使用有
					IPSSReleaseContents(pHandle, (void**)&pCap[nCurLang].pszCaption);
					pCap[nCurLang].pszCaption = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
									partsData->pOption->wTxtIndexOff, 0/*番号(未使用)*/, nCurLang, -1);
					
					if (pCap[nCurLang].pszCaption != NULL) {
							pCap[nCurLang].nStrlen = (WORD)_tcslen(pCap[nCurLang].pszCaption);
					} else {
						pCap[nCurLang].nStrlen = 0;
					}
				}
			} else {
				if (partsData->pOption && partsData->pOption->nTxtTableOn && partsData->pOption->nSetTxtTableOn) {// 文字列テーブル使用有
					IPSSReleaseContents(pHandle, (void**)&pCap[nCurLang].pszCaption);
					pCap[nCurLang].pszCaption = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
									partsData->pOption->wTxtIndexOn, 0/*番号(未使用)*/, nCurLang, -1);
					
					if (pCap[nCurLang].pszCaption != NULL) {
							pCap[nCurLang].nStrlen = (WORD)_tcslen(pCap[nCurLang].pszCaption);
					} else {
						pCap[nCurLang].nStrlen = 0;
					}
				}				
				//@todo 5. 2007.04.28 [NSV700] コンテンツ機能不具合NO.15↑
			}

			if(pCap[ nCurLang ].nStrlen > 0){
				Caption.nCaptionAttrH = pCap[ nCurLang ].nCaptionAttrH;	//  銘板の位置 横 
				Caption.nCaptionOfstH = pCap[ nCurLang ].nCaptionOfstH;	//  銘板の位置 横オフセット 
				Caption.nCaptionAttrV = pCap[ nCurLang ].nCaptionAttrV;	//  銘板の位置 縦 
				Caption.nCaptionOfstV = pCap[ nCurLang ].nCaptionOfstV;	//  銘板の位置 縦オフセット 
				memcpy(&Caption.font,&pCap[ nCurLang ].font,sizeof(PANEL_FONT));		//  フォント情報 
					
					//add by langxj 2006.12.28 --->
					if ( partsData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
						 partsData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
						 Caption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, partsData->wFlickerIndex);
					} else {
					//add by langxj 2006.12.28 <---
						if(partsData->bIndirectFCol){	// 銘板文字色間接指定(アドレスは言語共通)
							if (IPSSIsNumrSet(&partsData->numrCol)){
								IPSSIsNumrData(&partsData->numrCol,&nCol);
								Caption.font.bFontColor = (unsigned char)nCol;
							}
						}
					}
				/* NSV5:Windowsﾌｫﾝﾄ対応 */
				if( partsData->nBmpData && !(Caption.font.nFontPoint & 0x8000) ){
					IPSSDispStrBmp( pHandle, agsGS, Caption.font.bFontColor,
									&Inside, partsData->pTTBitmap[nBmpNo], partsData->nOutline );
				} else {
					// On,Offそれぞれに nFontNumを使用する
					// todo 2.
					IPSSDrawCaptionEx(pHandle, hWnd, agsGS, &Inside,
									&Caption,		// 文字属性
									pCap[ nCurLang ].pszCaption, // 文字列
									(pCap==partsData->pCaptionOn)? &partsData->nFontNum[nCurLang+nLangSize]:&partsData->nFontNum[nCurLang], nMainColor );
				}
			}
		}
		}
		}

		//add by langxj 2006.09.25 ↓
		if (partsData->bFlickerIn == FLICKER_NORMAL && partsData->nBlink == 1) {
		//add by langxj 2006.09.25 ↑
			//	フリッカ中ならフリッカ描画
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

		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(partsData->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) == 1){
			partsData->nChanged = 1;
		}
#endif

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
BOOL PB_IPPIOnRefresh(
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
	PPANEL_BUTTON1_RUN partsData = (PPANEL_BUTTON1_RUN)IPSSGetMyData(pHandle);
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
	PPANEL_BUTTON1_RUN partsData = (PPANEL_BUTTON1_RUN)IPSSGetMyData(pHandle);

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
	PPANEL_BUTTON1_RUN partsData = (PPANEL_BUTTON1_RUN)IPSSGetMyData(pHandle);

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
			// 再帰呼び出しで無限ループに陥る。現状はこのままとしておく。
			// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
			//partsData->nBlink = 0; 
			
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
