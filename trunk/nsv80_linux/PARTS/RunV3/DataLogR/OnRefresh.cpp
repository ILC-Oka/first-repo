// @(h) OnRefresh.cpp   [SAKAUE_2000_09_18 ダブルワードへの代入で代入値のPLC形式データ変換が未実行であった]
// @(h) OnRefresh.cpp

/*
	データログ（トレンドグラフ）部品表示（RUN用）
*/

#include "partscommoninclude.h"
#include "StructDataLog.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   データログ部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	DTL_IPPIOnRefresh
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPARTS_STRUCT_RUN partsData;
	RECT rBounds, rectFrame,rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;

	/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
	if( IPSSGetFlickerType( pHandle, partsData->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
		return TRUE;
	}

	// 表示したときだけフリッカ
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsNumrDisp(&partsData->numrCtrlValid) == 1 &&
		IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
								NULL, &rBounds,
								&rInside, IPSS_RECT1, -1,	-1,
								partsData->nOutlineSize, -1, -1, partsData->nOutline-1);

		if( (wParam == IPPI_REFRESH_FLICKER_ON) || ( wParam == IPPI_REFRESH_FLICKER_OFF))
			IPSSDispFlicker(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType,partsData->wFlickerIndex); // フリッカタイプ

		if( wParam == IPPI_REFRESH_FLICKER_ON )
			partsData->nBlink = 1;
		else if( wParam == IPPI_REFRESH_FLICKER_OFF )
			partsData->nBlink = 0;
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DTL_IsSecondRefreshの説明\n
*   データログ部品の枠優先描画の2回目に更新描画を行うかを判定\n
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
void DTL_IsSecondRefresh( void* pHandle, PPARTS_STRUCT_RUN pMem, short &nChanged )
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
* DTL_CanDispの説明\n
*   データログ部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_BUTTON1_RUN		partsData	部品ハンドル(OnOffボタン)
* @param int					wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL DTL_CanDisp( void* pHandle, PPARTS_STRUCT_RUN pMem, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		DTL_IsSecondRefresh( pHandle, pMem, nChanged );
		break;
	}
	
	return TRUE;//描画する
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   データログ部品の描画を行なう\n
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
* @see DTL_IPPIOnRefresh()
*
*/
static BOOL DrawParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	RECT rBounds, rectFrame;
	short nChanged;
	PPARTS_STRUCT_RUN pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	rect rClip;
	BOOL bRet;		// 00.10.30 K.Konomi
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	nChanged = pMem->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}
	
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return TRUE;

	if( !DTL_CanDisp( pHandle, pMem, nChanged ) ){
		return TRUE;
	}
	
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlValid) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 非表示の時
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
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if( iRet == 1 ){
		// 2000.2.10 Bugfix
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSGetMyFrame ( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 2000.2.10 Bugfix
			if ( pMem->bBackCol == 0 ){
#ifdef _LINUX
				// OFFスクリーン設定 2000.10.13
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
						((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
						((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
#endif
				// 背景が無しの場合は背景から書き直す
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				pMem->nOverlap = 1;		// 00.11.15 K.Konomi 自分は描き直さない
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
			}
		}

		bRet = DrawTrend(  pHandle, wParam, lParam, pResult );

#ifdef _LINUX
		// 00.10.30 K.Konomi GsUnlockDctxもれ
		if(bRet && wParam==IPPI_REFRESH_CHANGED && pMem->bBackCol==0){
			GsUnlockDctx( agsGS );
		}
#endif
		/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
		if(!bRet && wParam!=IPPI_REFRESH_OVERLAP){
			// 00.10.30 K.Konomi ちゃんと描いてからDraw All flagを落とす
			pMem->nDrawAll = 0;		// OnEventにてセットされて再表示要求する時１がセットされる。この時は全部描く
		}
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			// 2000.2.9 Bugfix
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
			pMem->nOverlap = 0;
		}
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pMem->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
			pMem->nChanged = 1;
		}
#endif
		if( pMem->nBlink ){
			FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
		}
	}

	pMem->nDisp = 0;				//	表示中

/* V200: ポップアップ上に置くと立体枠が表示されない  2002.01.22 木村　(S) */
	if ( wParam != IPPI_REFRESH_OVERLAP && bRet==FALSE ){
		pMem->nDispAll = 0;
	}
/* V200: ポップアップ上に置くと立体枠が表示されない  2002.01.22 木村　(E) */
		
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DTL_IPPIOnRefresh(部品描画要求処理)\n
* 変化、全体、重なり、フリッカの各種別毎の描画処理を実行する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号\n
*									  (0:変化, 1:全体, 2:重なり, 3:F_ON, 4:F_OFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 処理実施\n
*			FALSE : 処理未実施\n
*
* @note NSV60で新規作成
*/
#ifdef _LINUX
BOOL DTL_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
			void*	pHandle,	//(i)部品ハンドル
			int 	wParam,		//(i)メッセージ番号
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

	return 0;
}
