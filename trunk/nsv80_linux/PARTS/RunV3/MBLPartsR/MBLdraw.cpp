// @(h) MBLdraw.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランからの要求(描画要求)に対応する関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif /* LINUX */

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

BOOL MBLDrawGetCaptionInfo( void* pHandle, PPANEL_MULTI_DRAWCAPTIONINFO pInfo );
void WINAPI IPSSDispFlickerSafty( void *pHandle, AGSWINDOW_SYS *agsGS,RECT *rBounds,RECT *pInside,RECT *prectFrame,int nType); 
void WINAPI IPSSDispShapeSafty(void* pHandle, RECT *rBounds,WORD wShapeType,PPANEL_SHAPE pPnl, RECT* prectFrame );
BOOL MBLGetColor( PNUM_NUM_RUN pnumrV, void *pvData );

//////////////////////////////////////////////////////////////////////////////
/**
* MBLSaftyDrawFlicker\n
*   2度押し中フリッカ表示を行なう\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	PB_IPPIOnRefresh
*/
BOOL MBLSaftyDrawFlicker(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{

	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	RECT						rBounds		= { 0 };
	RECT						rectFrame	= { 0 };
	RECT						rIn			= { 0 };
	AGSWINDOW_SYS*				agsGS		= NULL;
	int							nType		= 0;	
	PANEL_MULTI_DRAWBASEINFO    baseInfo	= { 0 };

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );	

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	// 周辺枠内部の矩形を計算
	IPSSDrawBox( pHandle, 0, 0, &rBounds, &rIn, 0, -1, -1, pData->nOutlineSize, -1, -1, ( pData->nOutline ) ? pData->wOutlineCol[2] : -1 );

	MBLDrawGetBaseInfo( pHandle, &baseInfo );
	/* 部品形状TYPEを指定する。*/
	nType = baseInfo.nState == PANEL_DRAWBASE_OVAL ? 1 : 0;

	if ( baseInfo.nState != PANEL_DRAWBASE_SHAPE) {
		/// 矩形か円弧フリッカ
		IPSSDispFlickerSafty (pHandle, agsGS, &rBounds, &rIn, &rectFrame, nType );
	} else {
		/// 図形フリッカ
		IPSSDispShapeSafty( pHandle, &rBounds, baseInfo.pShape->para.wType, baseInfo.pShape, &rectFrame);
	}
		
	return TRUE;

}

//////////////////////////////////////////////////////////////////////////////
/**
* MBL_IsDispNumrValidの説明\n
*   マルチファンクション部品の表示用のアドレスが有効/無効の判定\n
*
* @param PPANEL_MULTIFUNC_PARTS_RUN		partsData	部品ハンドル(マルチファンクション)
*
* @return	BOOL	TRUE:有効/FALSE:無効
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL MBL_IsDispNumrValid( PPANEL_MULTIFUNC_PARTS_RUN pData )
{
	if( IPSSIsNumrValid( &pData->numrDisp1 ) == 0 ){
		return FALSE;
	}
	
	if( IPSSIsNumrValid( &pData->numrDisp2 ) == 0 ){
		return FALSE;
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PB_IsSecondRefreshの説明\n
*   マルチファンクションボタン部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PPANEL_MULTIFUNC_PARTS_RUN		partsData	部品ハンドル(ワードボタン)
*
* @return	void
*
* @note 2009.02.03 [NSV820]画面切換高速化
*/
void MBL_IsSecondRefresh( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN partsData, short &nChanged )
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
* MBL_CanDispの説明\n
*   マルチファンクション部品の表示が可能/不可能の判定\n
*
* @param void						*pHandle	I:部品ハンドル
* @param PPANEL_MULTIFUNC_PARTS_RUN	partsData	部品ハンドル(マルチファンクション)
* @param int						wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.01.22 [NSV820]画面切換高速化
*/
BOOL MBL_CanDisp( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData, int wParam, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		MBL_IsSecondRefresh( pHandle, pData, nChanged );
		break;
	}

	if( IPSSGetDrawPreference(pHandle) && wParam == IPPI_REFRESH_DRAW ){
		if( pData->nAutoDispClear ){
			return FALSE;//描画しない。(自動復帰モードありで自動消去されている状態)
		}
	}

	if( !MBL_IsDispNumrValid( pData ) ){
		if( IPSSGetDrawPreference(pHandle)
		 && wincmn->getfAutoRevert()
		 && pData->nAutoDispClear == 0
		 && IPSSGetDrawStatus(pHandle) == DRAWSTATUS_PREFERENCEDRAW_2ND
		 && IPSSGetSignalError(pHandle) != 0 ){
			pData->nAutoDispClear = 1;
			return TRUE;//描画する。(自動復帰モードありで自動消去する)
		}else{
			return FALSE;//描画しない
		}
	}
	
	pData->nAutoDispClear = 0;
	
	return TRUE;//描画する
}

/**
 * MBLDrawNormalの説明 \n
 * 部品全体の描画を行う\n
 * 表示更新では無いので部品の重ね合わせ描画の考慮は不要 \n
 *
 * @param void*					pHandle \n
 *									I : 部品ハンドル \n
 * @param int					wParam \n
 *									I : メッセージ番号 \n
 * @param void*					lParam \n
 *									I : メッセージのパラメータ \n
 * @param void*					pResult \n
 *									I : 結果 \n
 *
 * @return	TRUE  : 描画処理実施 \n
 * @return	FALSE : 描画処理未実施 \n
 *
 * @see	MBL_IPPIOnRefresh \n
 * @todo 1. 2009/01/22 [NSV820]画面切換高速化
 */
BOOL MBLDrawNormal( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	PIPPI_DRAW_PARTS			pidpDraw	= NULL; 
	AGSWINDOW_SYS					*agsGS = NULL;

	pidpDraw	= ( IPPI_DRAW_PARTS* )lParam;
	pData		= ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 再描画フラグクリア */
	if( IPSSCheckMyRectClipped( pHandle, &pidpDraw->r ) < 1 ){
		pData->nChanged = 0;
	}

	/* 表示／非表示確認 */
	if( IPSSIsNumrValid( &pData->numrDisp ) == 0 ||
		IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp ) == 0 ){
		return FALSE;
	}

	short nChanged = 0;
	if( !MBL_CanDisp( pHandle, pData, wParam, nChanged ) ){
		return FALSE;
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );
	GsLockDctx( agsGS, 0, (short)((IPPI_DRAW_PARTS*)lParam)->r.left, (short)((IPPI_DRAW_PARTS*)lParam)->r.top,
		(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left),
		(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );

	/* 描画 */
	MBLDrawParts( pHandle, lParam, pData );

	GsUnlockDctx( agsGS );	

	return TRUE;
}

/**
 * MBLDrawChangeの説明 \n
 * 部品状態変更により描画を行う\n
 * 表示更新なので背景から再描画を行う必要がある \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 * @param int					wParam \n
 *									I : メッセージ番号 \n
 * @param void*					lParam \n
 *									I : メッセージのパラメータ \n
 * @param void*					pResult	\n
 *									I : 結果 \n
 *
 * @return	TRUE  : 描画処理実施 \n
 * @return	FALSE : 描画処理未実施 \n
 *
 * @see	MBL_IPPIOnRefresh \n
 *
 * @todo 1.	2007.12.06	[NSV701]表示/非表示の間接指定が効かない件対応 \n
 * @todo 2.	2008.02.01	[NSV702]todo 1の二次バグ修正（非表示のとき、正しく表示されない）
 * @todo 3. 2009/01/22 [NSV820]画面切換高速化
 */
BOOL MBLDrawChange( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	PIPPI_DRAW_PARTS			pidpDraw	= NULL; 
	short						nChanged	= 0;
	short						nType		= 0;
	AGSWINDOW_SYS*				agsGS		= NULL;
	RECT						rBounds		= { 0 };
	RECT						rectFrame	= { 0 };
	RECT						rIn			= { 0 };
	BOOL						bBack		= FALSE;
	rect						rLock		= { 0 };	
	PANEL_MULTI_DRAWBASEINFO baseInfo = {0};
	
	pidpDraw	= ( IPPI_DRAW_PARTS* )lParam;
	pData		= ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 更新フラグ保持 */
	nChanged = pData->nChanged;

	// 更新フラグをリセット
	pData->nChanged = 0;

	if( !MBL_CanDisp( pHandle, pData, wParam, nChanged ) ){
		return FALSE;
	}
	
	/* 色形状：表示／非表示確認 */
	if( IPSSIsNumrValid( &pData->numrDisp ) == 0 || 
		IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp ) == 0 ||
	    pData->nAutoDispClear ){
		/*@todo 1. 2007.12.06 [NSV701]対応*/
		/* @todo 2. 2008.02.01 [NSV701]再修正 */
		// 無効 もしくは 非表示の時
		if ( nChanged == 1 || pData->nAutoDispClear ) {	//	変更箇所描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			/* ロック */
			MBLDrawGetBaseInfo( pHandle, &baseInfo );		// 描画設定情報取得
			MBLRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			if (baseInfo.nState == PANEL_DRAWBASE_SHAPE) {	// 形状が図形の場合、矩形情報補正する
				/// todo . 2009/11/06 補正はしない！！！
//				rLock.Xmin--;	rLock.Ymin--;
//				rLock.Xmax++;	rLock.Ymax++;
//				rBounds.left--;		rBounds.top--;
//				rBounds.right++;	rBounds.bottom++;
			}
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
			IPSSDispBack( pHandle, &rBounds, &rectFrame );
			/// 重なっている部分を再描画(IPSSDispAllPageRectのINDEXは0にしておき、下から上まですべて描画させる)
			/// nOverlap(重なり描画)	=0:他部品  1:自部品描画しない 2:自部品で重なり描画終了
			pData->nOverlap = 1; 
			IPSSDispAllPageRect( pHandle,  &rBounds, &rectFrame, 0 );
			pData->nOverlap = 0;
			GsUnlockDctx( agsGS );
			/// 描画処理実施させずに抜ける(二度押し処理は、非表示の場合処理しなくてよい)
		}
		return TRUE;
	}
	
	if( pData->ppnlTouch ){
		/* 二度押し経過時間確認 */
		if(( pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINSTART ||
			pData->nDelayStatus == MBL_SAFETY_TOUCHAGAINEND ) ){

			/* 入力許可を確認 */
			if( IPSSIsCtrlFlag( &pData->numrInput, pData->ppnlTouch->nIndirectAction ) ){
#ifdef _LINUX
				if( MBLCheckSpendTime( pData->tsBlink.time, pData->tsBlink.tick, MBL_TOUCH_AGAIN_FLICKER_RELAY ) &&
					( pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_XOR)) {
					MBLGetTime( &pData->tsBlink.time, (WORD*)&pData->tsBlink.tick );
#else
				if( MBLCheckSpendTime( pData->ftBlink.dwHighDateTime, pData->ftBlink.dwLowDateTime, MBL_TOUCH_AGAIN_FLICKER_RELAY ) &&
					( pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_XOR)) {
					MBLGetTime( (long*)&pData->ftBlink.dwHighDateTime, (unsigned short*)&pData->ftBlink.dwLowDateTime );
#endif
					/// XORフリッカ
					MBLSaftyDrawFlicker( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, NULL);
					pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_REP;	// 次回元の画像で描画
					pData->nChanged = 1;
					return TRUE;
#ifdef _LINUX
				} else if ( MBLCheckSpendTime( pData->tsBlink.time, pData->tsBlink.tick, MBL_TOUCH_AGAIN_FLICKER_RELAY ) &&
							( pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_REP)) {
					MBLGetTime( &pData->tsBlink.time, (WORD*)&pData->tsBlink.tick );
#else
				} else if ( MBLCheckSpendTime( pData->ftBlink.dwHighDateTime, pData->ftBlink.dwLowDateTime, MBL_TOUCH_AGAIN_FLICKER_RELAY ) &&
							( pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_REP)) {
					MBLGetTime( (long*)&pData->ftBlink.dwHighDateTime, (unsigned short*)&pData->ftBlink.dwLowDateTime );
#endif
					/// 元の画像で描画
					pData->nTouchAgainFlicker = MBL_TOUCH_AGAIN_FLICKER_XOR;	// 次回XORで描画
					pData->nChanged = 1;
					nChanged = 1;
				} else {
					/// 元の画像／XOR描画中
					return TRUE;
				}
			}
		}
	}

	if( !nChanged ){
		return FALSE;
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );

	/* 矩形情報取得 */
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );

	/* 部品領域でクリップをかける */
	IPSSDispClip( pHandle, agsGS, &rectFrame );

	/* 透過領域有無確認 */
	bBack = MBLDrawCheckBack( pHandle, pData );
	
	/* ロック */
	MBLRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
	MBLDrawGetBaseInfo( pHandle, &baseInfo );
	if (baseInfo.nState == PANEL_DRAWBASE_SHAPE) {
		/// todo . 2009/11/06 補正はしない！！！
//		rLock.Xmin--;
//		rLock.Ymin--;
//		rLock.Xmax++;
//		rLock.Ymax++;
	}

//===========================================================================================================
// NSV3 Porting : changes for polygon MBL button right and bottom 1 pixel adjustment
//==============================================================================================================
#ifdef _LINUX
	if(baseInfo.pShape != NULL){
		if(baseInfo.pShape->para.wType==104 && baseInfo.pShape->para.nFill > -1 && baseInfo.pShape->para.nPenColor < 0){
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin+1, rLock.Ymax - rLock.Ymin+1 );
		}
	}else{
	GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin ); 
	}
#else
	GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
#endif

	/* 透過部分がある場合，または非表示の場合背景から描画 */
	if( bBack ){
		if (baseInfo.nState == PANEL_DRAWBASE_SHAPE) {
			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
		
//===========================================================================================================
// NSV3 Porting : changes for polygon MBL button right and bottom 1 pixel adjustment
//==============================================================================================================

#ifdef _LINUX
	if(baseInfo.pShape != NULL){
		if(baseInfo.pShape->para.wType==104 && baseInfo.pShape->para.nFill > -1 && baseInfo.pShape->para.nPenColor < 0){
				rBounds.right++;
				rBounds.bottom++;
			}
	}
				
#endif		
		}		
		IPSSDispBack( pHandle, &rBounds, &rectFrame );

		/* 重なっている部分を再描画(自分自身で重なり描画終了) */
		pData->nOverlap = 2;
		IPSSDispAllPageRect( pHandle,  &rBounds, &rectFrame, 0 );
		pData->nOverlap = 0;
	}

	/* 描画 */
	MBLDrawParts( pHandle, lParam, pData );

	/* 重なっている部分を再描画(自分以外の重なり部品描画) */
	pData->nOverlap = 1;
	IPSSDispAllPageRect( pHandle, &rBounds, &rectFrame, pidpDraw->lDispIndex );
	pData->nOverlap = 0;
	
	/* アンロック */
	GsUnlockDctx( agsGS );

	return TRUE;
}

/**
 * MBLDrawOverlapの説明 \n
 * 他部品の表示更新により影響がある場合に呼び出される\n
 * 再描画が必要な矩形範囲がクリップされている状態なので再描画のみ行う \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 * @param int					wParam \n
 *									I : メッセージ番号 \n
 * @param void*					lParam \n
 *									I : メッセージのパラメータ \n
 * @param void*					pResult	\n
 *									I : 結果 \n
 *
 * @return	TRUE  : 描画処理実施 \n
 * @return	FALSE : 描画処理未実施 \n
 *
 * @see	MBL_IPPIOnRefresh \n
 * @todo 1. 2009/01/22 [NSV820]画面切換高速化
 */
BOOL MBLDrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult )
{
	PPANEL_MULTIFUNC_PARTS_RUN		pData = NULL;
	long*							plRet = NULL;
	
	plRet = ( long* )pResult;
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 自部品まで再描画を実施したため、抜ける */
	if( pData->nOverlap == 2 ){
		*plRet = RET_UNDER_DISP; 
		return FALSE;
	}
	if( pData->nOverlap == 1 ){
		return FALSE;
	}

	/* 表示／非表示確認 */
	if( IPSSIsNumrValid( &pData->numrDisp ) == 0 || 
		IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp ) == 0 ){
		return FALSE;
	}
	
	short nChanged = 0;
	if( !MBL_CanDisp( pHandle, pData, wParam, nChanged ) ){
		return FALSE;
	}
	
	rect rLock;
	AGSWINDOW_SYS*				agsGS		= NULL;
	IPSSGenifaGetAgs( pHandle, &agsGS );
	/* ロック */
	MBLRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
	GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
	/* 描画 */
	BOOL bRet = MBLDrawParts( pHandle, lParam, pData );
	/* アンロック */
	GsUnlockDctx( agsGS );
	return bRet;
}

/**
 * MBLDrawParts \n
 * 描画設定とモニタ結果に従い描画を行う\n
 *
 * @param void*							pHandle	\n
 *											I : 部品ハンドル \n
 * @param int							wParam \n
 *											I : メッセージ番号 \n
 * @param void*							lParam \n
 *											I : メッセージのパラメータ \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I : 部品情報 \n
 *
 * @return	TRUE  : 描画処理実施 \n
 *			FALSE : 描画処理未実施 \n
 *
 * @see	MBLDrawNormal,MBLDrwaChange,MBLDrawOverlap \n
 * @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
 */
BOOL MBLDrawParts( void* pHandle, void* lParam, PPANEL_MULTIFUNC_PARTS_RUN pData )
{
	AGSWINDOW_SYS*				agsGS					= NULL;
	PANEL_MULTI_DRAWBASEINFO	baseInfo				= { 0 };
	PANEL_MULTI_DRAWCAPTIONINFO capInfo					= { 0 };
	HWND						hWnd					= NULL;
	rect						rIn						= { 0 };
	RECT						*r						= NULL;
	RECT						rInside					= { 0 };
	TCHAR						szDispFile[MAX_PATH +1] = { 0 };
	TCHAR						szNone[1]				= { 0 };
	short						nLang					= 0;
	BOOL						bRet					= FALSE;
	
	IPSSGenifaGetAgs( pHandle, &agsGS );
	nLang = IPSSGetLanguageNum( pHandle );
	
	r		= &( ( PIPPI_DRAW_PARTS )lParam )->r;
	hWnd	= ( ( PIPPI_DRAW_PARTS )lParam )->hWnd;

	/* 描画する色／形状情報を取得 */
	bRet = MBLDrawGetBaseInfo( pHandle, &baseInfo );
	if( bRet == FALSE ){
		return bRet;
	}
	/* 描画する銘板情報を取得 */
	bRet = MBLDrawGetCaptionInfo( pHandle, &capInfo );
	if( bRet == FALSE ){
		// コンテンツの破棄
		if( pData->nTxtTable ){
			IPSSReleaseContents( pHandle, ( void** )( &capInfo.pszCaption ) );
		}
		return bRet;
	}

	if( pData->bFlickerIn != FLICKER_PARTS_HIDE ){
		if((pData->bFlickerIn == FLICKER_PARTSCOLOR_SPECIFICATION ||
			pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) &&
			baseInfo.nState != PANEL_DRAWBASE_SHAPE){
			baseInfo.nMainColor = IPSSGetFlickerColor( pHandle, pData->wFlickerIndex );			
		}

		/* 色／形状描画情報をもとに色／形状を描画する */
		if( pData->wShapeType == PANEL_SHAPETYPE_OVAL2 || pData->wShapeType == PANEL_SHAPETYPE_RECT2 ){
			IPSSDrawBox( pHandle, hWnd, agsGS, r, &rInside,
						 baseInfo.nType,
						 8,
		   				 baseInfo.nSubColor,
						 baseInfo.nFrameSize,
						 baseInfo.nUpperLeftColor,
						 baseInfo.nLowewRightColor,
						 baseInfo.nEdgeColor );

			rIn.Xmin = ( short )rInside.left	 + 3;
			rIn.Ymin = ( short )rInside.top		 + 3;
			rIn.Xmax = ( short )rInside.right	 - 4;
			rIn.Ymax = ( short )rInside.bottom	 - 4;

			rInside.left   = rIn.Xmin;
			rInside.top    = rIn.Ymin;
			rInside.right  = rIn.Xmax;
			rInside.bottom = rIn.Ymax;

			/* 円形2重線 */
			if( pData->wShapeType == PANEL_SHAPETYPE_OVAL2 ){	// 円形２重線
				draw_oval( agsGS, &rIn, 7, baseInfo.nMainColor, baseInfo.nMainColor, 0, agsREP );
			/* 矩形2重線 */
			}else{
				draw_rect( agsGS, &rIn, 7, baseInfo.nMainColor, baseInfo.nMainColor, 0, agsREP );
			}
		}else{
#if 0	/// 2007/05/01:以下処理すると、ﾏﾙﾁﾌｧﾝｸｼｮﾝの後から描画する部品が表示されなくなる※要確認
            //langxj 不具合004修正 2007.04.23 -->
			RECT rectFrame, rBounds;
			if ( pData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
				 pData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION  &&
				 pData->wShapeType == PANEL_SHAPETYPE_FILE) {
				IPSSGetMyRect( pHandle, &rBounds );
				IPSSGetMyFrame( pHandle, &rectFrame );
				IPSSDispBack( pHandle, &rBounds, &rectFrame );
 			}
#endif
	        //langxj 不具合004修正 2007.04.23 <--
			if(pData->bFlickerIn == FLICKER_PARTSCOLOR_SPECIFICATION ||
				pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION ) {
				baseInfo.nSubColor = -1;
			}
			IPSSDrawBox( pHandle, hWnd, agsGS, r, &rInside,
						 baseInfo.nType,
						 baseInfo.nMainColor,
		   				 baseInfo.nSubColor,
						 baseInfo.nFrameSize,
						 baseInfo.nUpperLeftColor,
						 baseInfo.nLowewRightColor,
						 baseInfo.nEdgeColor );
		}

		/* 形状ファイルを表示する */
		if( baseInfo.nState == PANEL_DRAWBASE_FILE ){
#ifdef _LINUX
			if( baseInfo.pszFileName ){
				char	cFile[_MAX_PATH] = {0};			
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, baseInfo.pszFileName, -1, cFile, _MAX_PATH, NULL, NULL );
				_stprintf( szDispFile, "%s", FromPathCheck( cFile, -1 ) );
				
			}		
#else /*OS9000*/
			if( baseInfo.pszFileName ){
				_tcscpy( szDispFile, baseInfo.pszFileName );
			}		
#endif /*OS9000*/
			IPSSDispImageFile( pHandle, agsGS, szDispFile, &rInside, IMG_DRAW_TRANS, 0, 0 );		
		}

		/* 多角形／扇形形状を描画する */
		if( baseInfo.nState == PANEL_DRAWBASE_SHAPE ){
			if( baseInfo.pShape ){
				baseInfo.pShape->para.wFgColor	= baseInfo.nShapeColor;
				baseInfo.pShape->para.wBkColor	= baseInfo.nShapeColor;
//==============================================================
// [NSV3 Porting]  : change for polygon 1 pixel right and bottom
//==============================================================
#ifdef _LINUX
				if(baseInfo.pShape != NULL)
				{
					if( baseInfo.pShape->para.wType==104 && baseInfo.pShape->para.nFill > -1 && baseInfo.pShape->para.nPenColor < 0){
						baseInfo.pShape->shape_data.data.is_poly.pts[2].Y++;
						baseInfo.pShape->shape_data.data.is_poly.pts[3].Y++;
						baseInfo.pShape->shape_data.data.is_poly.pts[3].X++;
						baseInfo.pShape->shape_data.data.is_poly.pts[4].X++;
					}
				}
#endif

				if ( (pData->bFlickerIn == FLICKER_NORMAL) &&
					 (pData->nBlink == 1)				   &&
					 (pData->nFlickerOnOff == 0)		   &&
					 (IPSSGetFlickerType( pHandle, pData->wFlickerIndex ) != FLICKER_REVERSECOLOR &&
					 (pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_NORMAL)) ) {
					IPSSDispShape( pHandle, r, baseInfo.pShape->para.wType, baseInfo.pShape, agsXOR );
				} else {
					int nBlink = IPSSGetpdDataBlink( pHandle );
					if ((pData->nFlickerOnOff && nBlink == 1) && (pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_NORMAL)) {
						IPSSSetpdDataBlink( pHandle, 0);
					}
					IPSSDispShape( pHandle, r, baseInfo.pShape->para.wType, baseInfo.pShape, agsREP );
					if ((pData->nFlickerOnOff) && (pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_NORMAL) ) {
						IPSSSetpdDataBlink( pHandle, nBlink);
					}					
				}

//==============================================================
// [NSV3 Porting]  : change for polygon 1 pixel right and bottom
//==============================================================

#ifdef _LINUX
				if(baseInfo.pShape != NULL)
				{
					if( baseInfo.pShape->para.wType==104 && baseInfo.pShape->para.nFill > -1 && baseInfo.pShape->para.nPenColor < 0){
													baseInfo.pShape->shape_data.data.is_poly.pts[2].Y--;
													baseInfo.pShape->shape_data.data.is_poly.pts[3].Y--;
													baseInfo.pShape->shape_data.data.is_poly.pts[3].X--;
													baseInfo.pShape->shape_data.data.is_poly.pts[4].X--;
					}
				}
#endif
			}
		}
		
		if (pData->bFlickerIn != FLICKER_LABEL_HIDE) {
			if ( pData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
				 pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
				 capInfo.stCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pData->wFlickerIndex);
			}
#ifdef _SAFETY_DEBUG_
			IPSS_CAPTION caption = { 0 };
			caption.font.nFontPoint = 0x8101;
			_stprintf( caption.font.szFontName, "Standard" );

			IPSSDrawCaptionEx( pHandle,
							   hWnd,
							   agsGS,
							   &rInside,
							   &caption,
							   pData->szDebug,
					   &pData->nDebug,
					   baseInfo.nMainColor);
			return TRUE;
#endif

			/* ラスタフォント */
			if( capInfo.nState == PANEL_DRAWCAPTION_RASTER ){
		// todo 1.
				IPSSDrawCaptionEx( pHandle, hWnd, agsGS, &rInside,
								&capInfo.stCaption,									// 文字属性
								capInfo.pszCaption ? capInfo.pszCaption : szNone,	// 文字列
						&capInfo.nIndex, baseInfo.nMainColor);				// フォントインデックス,背景色
			/* Windowsフォント */	
			}else{
				// 2007.07.18 Windowsフォントの場合、下記の補正は不要なので戻しておく
				if( pData->wShapeType == PANEL_SHAPETYPE_OVAL2 || pData->wShapeType == PANEL_SHAPETYPE_RECT2 ){
					rInside.left   -= 3;
					rInside.top    -= 3;
					rInside.right  += 4;
					rInside.bottom += 4;
				}
				
				IPSSDispStrBmp( pHandle, agsGS, capInfo.stCaption.font.bFontColor,
								&rInside, capInfo.pBitmap, pData->nOutline );		
			}
		}
	}

	/* 2007.04.25 langxj 多角形と扇形の場合で、フリッカの方法を変更する。 */
	if ((pData->bFlickerIn == FLICKER_NORMAL)			&&
		(pData->nBlink == 1)							&&
		(pData->nFlickerOnOff == 0)				  &&
		( pData->nTouchAgainFlicker == MBL_TOUCH_AGAIN_FLICKER_NORMAL )) {
		if ( ( baseInfo.nState == PANEL_DRAWBASE_SHAPE ) &&
			 (IPSSGetFlickerType( pHandle, pData->wFlickerIndex ) == FLICKER_REVERSECOLOR)) {
			IPSSDispShape( pHandle, r, baseInfo.pShape->para.wType, baseInfo.pShape, agsXOR );			
		} else if (baseInfo.nState != PANEL_DRAWBASE_SHAPE) {
			MBLDrawFlicker( pHandle, IPPI_REFRESH_FLICKER_ON, lParam, NULL);
		}
 	}

	// コンテンツの破棄
	if( pData->nTxtTable ){
		IPSSReleaseContents( pHandle, ( void** )( &capInfo.pszCaption ) );
	}

	return TRUE;
}

/**
 * MBLDrawCheckBack \n
 * 透過領域があるか確認する \n
 *
 * @param void*							pHandle \n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I : 部品情報 \n
 *
 * @return	TRUE  : 有り \n
 *			FALSE : 無し \n
 *
 * @see	MBLDrawChange \n
 */
BOOL MBLDrawCheckBack( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData )
{	
	short nMainIndex = 0;
	short nSubIndex = 0;	
	BOOL bRet = FALSE;
	int i = 0;
	TCHAR* pPos;

	switch( pData->wShapeType ){
	case PANEL_SHAPETYPE_OVAL1:
	case PANEL_SHAPETYPE_OVAL2:
		bRet = TRUE;
		break;
	case PANEL_SHAPETYPE_RECT1:
	case PANEL_SHAPETYPE_RECT2:
	case PANEL_SHAPETYPE_COMBINE1:
	case PANEL_SHAPETYPE_COMBINE2:
		{
			bRet = MBLDrawGetIndex( pHandle, &nMainIndex, &nSubIndex );
			if( bRet == FALSE || nMainIndex == -1 ){
				bRet = TRUE;
				break;
			}

			short nMainColor = -1;
			BOOL bColorRef = TRUE;
			for( i= 0; i < pData->wColorNum; i++ ){
				if( pData->ppnlColor[i].wIndex == nMainIndex ){
					bColorRef = MBLGetColor( &pData->ppnlColor[i].numrColor, ( void* )&nMainColor );
					break;
				}
			}
			if( nMainColor == -1 && bColorRef == TRUE ){
				bRet = TRUE;
			}else{
				bRet = FALSE;
			}
		}
		break;
	case PANEL_SHAPETYPE_POLY:
	case PANEL_SHAPETYPE_PIE:
		if( pData->nFrameOnOff == 0 && pData->nOutline == 0 ){
			bRet = TRUE;
		}
		break;
	case PANEL_SHAPETYPE_FILE:
		if( pData->nFrameOnOff == 0 && pData->nOutline == 0 ){
			bRet = MBLDrawGetIndex( pHandle, &nMainIndex, &nSubIndex );
			if( bRet == FALSE ){
				return bRet;
			}
			for( i = 0; i < pData->wShapeFileNum; i++ ){
				if( pData->ppnlShapeFile[i].wIndex == nMainIndex ){
					/* 拡張子チェック */
					pPos = pData->ppnlShapeFile[i].pnlFile.pszFileName;
					for( pPos += pData->ppnlShapeFile[i].pnlFile.nStrlen; pPos != pData->ppnlShapeFile[i].pnlFile.pszFileName; pPos-- ){
						if( *pPos == '.' ){
							break;
						}
					}
					if( pPos == pData->ppnlShapeFile[i].pnlFile.pszFileName ){
						break;
					}

					TCHAR szVEC[_MAX_EXT + 1] = { 0 };
					TCHAR szBMP[_MAX_EXT + 1] = { 0 };
#ifdef _UNICODE
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, ".vec", 4, szVEC, _MAX_EXT );
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, ".bmp", 4, szBMP, _MAX_EXT );
#else
					_tcscpy( szVEC, _T(".vec") );
					_tcscpy( szBMP, _T(".bmp") );
#endif
					if( _tcsicmp( pPos, szVEC ) == 0 ){
						bRet = TRUE;						
					}else if( _tcsicmp( pPos, szBMP ) == 0 ){
#ifdef _LINUX
		  				if ( IPSSGetBmpTrans( pData->ppnlShapeFile[i].pnlFile.pszFileName ) != 0xFFFFFFFF ) {
#else /* _LINUX */
		  				if ( IPSSGetTransColor( pHandle, pData->ppnlShapeFile[i].pnlFile.pszFileName ) != 0xFFFFFFFF ) {
#endif /* _LINUX */
							bRet = TRUE;
						}
					}else{
						;
					}
					break;
				}
			}
		}
		break;
	default:
		break;
	}
	
	return bRet;
}

/**
 * MBLDrawGetBase \n
 * 描画のベース情報(矩形／円／形状ファイル／図形)を取得する \n
 *
 * @param void*							pHandle \n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTI_DRAWBASEINFO	pData \n
 *											O : 描画情報 \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 */
BOOL MBLDrawGetBase( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	int							i		= NULL;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	pInfo->nState = pData->wShapeType;

	switch( pData->wShapeType ){
	case PANEL_SHAPETYPE_RECT1:
	case PANEL_SHAPETYPE_RECT2:
		pInfo->nState	= PANEL_DRAWBASE_RECT;
		pInfo->nType	= IPSS_RECT1;
		break;
	case PANEL_SHAPETYPE_OVAL1:
	case PANEL_SHAPETYPE_OVAL2:
		pInfo->nState	= PANEL_DRAWBASE_OVAL;
		pInfo->nType	= IPSS_OVAL1;
		break;
	case PANEL_SHAPETYPE_COMBINE1:
		pInfo->nState	= PANEL_DRAWBASE_RECT;
		pInfo->nType	= pInfo->nType = IPSS_RECT2;
		break;
	case PANEL_SHAPETYPE_COMBINE2:
		pInfo->nState	= PANEL_DRAWBASE_RECT;
		pInfo->nType	= pInfo->nType = IPSS_RECT3;
		break;
	case PANEL_SHAPETYPE_FILE:
		pInfo->nState	= PANEL_DRAWBASE_FILE;
		pInfo->nType	= pInfo->nType = IPSS_RECT1;
		break;
	case PANEL_SHAPETYPE_POLY:
	case PANEL_SHAPETYPE_PIE:
		pInfo->nState	= PANEL_DRAWBASE_SHAPE;
		pInfo->nType	= pInfo->nType = IPSS_RECT1;
		break;
	default:
		pInfo->nState	= PANEL_DRAWBASE_RECT;
		pInfo->nType	= IPSS_RECT1;
		break;
	}
	
	return TRUE;
}

/**
 * MBLDrawGetFrame \n
 * 周辺枠／縁取りを取得する \n
 *
 * @param void*							pHandle \n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTI_DRAWBASEINFO	pData \n
 *											O : 描画情報 \n
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 */
BOOL MBLDrawGetFrame( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData	= NULL;
	BOOL						bRet	= FALSE;
	short						nOnOff	= 0;
	int							i		= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 周辺枠のサイズ＆色 */
	pInfo->nFrameSize = pData->nOutlineSize;
	if( pData->nOutlineSize ){
		/* アドレスON/OFFに連動 */
		if( pData->nFrameOnOff ){
			if( IPSSIsNumrValid( &pData->numrFrame ) == 0 ){
				return FALSE;
			}
			if( IPSSIsNumrSet( &pData->numrFrame ) ){
				IPSSIsNumrData( &pData->numrFrame, ( void* )&nOnOff );
			}
		/* タッチ操作に連動 */
		}else if( pData->nTouch ){
			nOnOff = pData->nTouchOn;
		}
		pInfo->nUpperLeftColor	= pData->wOutlineCol[nOnOff];
		pInfo->nLowewRightColor = pData->wOutlineCol[!nOnOff];
	}

	/* 縁取り */
	if( pData->nOutline ){
		pInfo->nEdgeColor = pData->wOutlineCol[2];
	}else{
		pInfo->nEdgeColor = -1;
	}

	bRet = TRUE;

	return bRet;
}

/**
 * MBLDrawGetIndex \n
 * 表示方法とタッチON/OFF、アドレスの値から表示する色情報のインデックスを取得する \n
 *
 * @param void*						pHandle \n
 *										I : 部品ハンドル \n
 * @param short*					pnMainIndex \n
 *										O : メインカラーのインデックス \n
 * @param short*					pnSubIndex \n
 *										O : サブカラーのインデックス \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 * @todo 1. 2007.04.23 [NSV700] No.15不具合修正
 *                              表示アドレス1の値0～15に応じて、形状1～16が表示されること。
 *								0～15以外の値が格納されている場合は、形状16が表示されること
 * @todo 2. 2007.04.23 [NSV700] No.16不具合修正
 *								表示アドレス1の値が、設定値と一致するときは、一致形状が表示されること。
 *								設定値と異なる場合は、通常形状が表示されること。
 */
BOOL MBLDrawGetIndex( void* pHandle, short* pnMainIndex, short* pnSubIndex )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	BOOL						bRet		= FALSE;
	WORD						wMainFunc	= 0;
	WORD						wIndex		= 0;
	short						nOnOff1		= 0;
	short						nOnOff2		= 0;	
	double						d1			= 0;
	double						d2			= 0;
	short						fErr1		= 0;
	short						fErr2		= 0;
	int							i			= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	if( !pnMainIndex || !pnSubIndex ){
		return bRet;
	}

	switch( pData->wDispType ){
	case DISP_TYPE_SIMPLE:
		*pnMainIndex	= 0;
		*pnSubIndex		= 0;
		break;
	case DISP_TYPE_TOUCH:
		*pnMainIndex	= pData->nTouchOn;
		*pnSubIndex		= 0;
		break;
	case DISP_TYPE_BITADDRESS_TOUCHON:
		IPSSIsNumrData( &pData->numrDisp1, ( void* )pnMainIndex );
		if( pData->nTouchOn ){
			*pnMainIndex = 1;
		}
		*pnSubIndex		= 0;
		break;
	case DISP_TYPE_BITADDRESS:
		IPSSIsNumrData( &pData->numrDisp1, ( void* )pnMainIndex );		
		*pnSubIndex		= 0;
		break;
	case DISP_TYPE_BITADDRESS_COMBAINE:
		IPSSIsNumrData( &pData->numrDisp1, ( void* )&nOnOff1 );
		IPSSIsNumrData( &pData->numrDisp2, ( void* )&nOnOff2 );
		*pnMainIndex	= nOnOff2 * 2 + nOnOff1;
		*pnSubIndex		= -1;
		break;
	case DISP_TYPE_WORDADDRESS_SAME:
		if( IPSSGetDrawStatus(pHandle) == DRAWSTATUS_PREFERENCEDRAW_1ST ){
			//枠優先描画で1回目の描画時のインデックスを取得
			if( IPSSIsNumrValid(&pData->numrDisp1) ){
				//アドレスが割り付けられている状態
				*pnMainIndex	= 1;
				*pnSubIndex		= -1;			
			}else{
				//空欄
				*pnMainIndex	= 0;
				*pnSubIndex		= -1;			
			}
		}else if( MBL_IS_BCD( pData->wType ) ){
			d1 = MBLBcdGetNumrLong( MBL_IS_ADDRESS( pData->addrDisp1.nType ), pData->wType, pData->numrDisp1,	&fErr1 );
			d2 = MBLBcdGetNumrLong( MBL_IS_ADDRESS( pData->addrCompare.nType ), pData->wType, pData->numrCompare, &fErr2 );
			*pnMainIndex	= ( !fErr1 && !fErr2 && ( d1 == d2 ) ) ? 1 : 0;
			*pnSubIndex		= -1;			
		}else{
			*pnMainIndex	= 0;
			*pnSubIndex		= -1;
			if( MBL_IS_2WORD( pData->wType ) ){
				//@todo 2. 2007.04.23 不具合NO.16 ↓
				if (pData->wType == MBL_FORMAT_REAL) {
					float fOnOff1 = 0;
					float fData = 0;
					IPSSIsNumrData( &pData->numrDisp1, ( void* )&fOnOff1 );
					IPSSIsNumrData( &pData->numrCompare, ( void* )&fData );
					if (fOnOff1 == fData) {
						*pnMainIndex = 1;
					}
				//@todo 2. 2007.04.23 不具合NO.16 ↑
				} else {
					/// 2ﾜｰﾄﾞ比較
					if( pData->numrDisp1.data.lData == pData->numrCompare.data.lData ){
						*pnMainIndex = 1;
					}
				}
			}else if( MBL_IS_BYTE( pData->wType ) ){
				unsigned char	nType = ( pData->wType == MBL_FORMAT_SINT ) ? TYPE_CHAR : TYPE_BYTE;
				if( IPSSIsNumrDoubleByte(&pData->numrDisp1, nType) == IPSSIsNumrDoubleByte(&pData->numrCompare, nType) ){
					*pnMainIndex = 1;
				}
			}else{
				/// 1ﾜｰﾄﾞ比較
				if( pData->numrDisp1.data.wData == pData->numrCompare.data.wData ){
					*pnMainIndex = 1;
				}
			}			
		}
		break;
	case DISP_TYPE_WORDADDRESS_VALUE:
		IPSSIsNumrData( &pData->numrDisp1, ( void* )pnMainIndex );
		//@todo 1. 2007.04.23 不具合NO.15 ↓
		if( *pnMainIndex > 15 || *pnMainIndex < 0){ *pnMainIndex = 15; }
		//@todo 1. 2007.04.23 不具合NO.15 ↑
		*pnSubIndex = -1;
		break;
	case DISP_TYPE_BITADDRESS_DIVISION1:
	case DISP_TYPE_BITADDRESS_DIVISION2:
		IPSSIsNumrData( &pData->numrDisp1, ( void* )&nOnOff1 );
		IPSSIsNumrData( &pData->numrDisp2, ( void* )&nOnOff2 );
		*pnMainIndex	= nOnOff1;
		*pnSubIndex		= 2 + nOnOff2;
		break;
	default:
		*pnMainIndex	= -1;
		*pnSubIndex		= -1;
		break;
	}

	bRet = TRUE;

	return bRet;
}


/**
 * MBLGetColor \n
 * 色を取得する \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 */
BOOL MBLGetColor( PNUM_NUM_RUN pnumrV, void *pvData )
{
	if( IPSSIsNumrValid( pnumrV ) == 0 ){
		return FALSE;
	}
	if( !IPSSIsNumrSet( pnumrV ) ){
		return FALSE;
	}
	IPSSIsNumrData( pnumrV, pvData );
	
	return TRUE;
}


/**
 * MBLDrawGetColor \n
 * 色(メインカラー／サブカラー／図形色)を取得する \n
 *
 * @param void*						pHandle \n
 *										I : 部品ハンドル \n
 * @param PPANEL_MULTI_DRAWBASEINFO	pData \n
 *											O : 描画情報 \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 * @todo 1. 2008/05/08 [APT08-007] ON色・OFF色を交互に表示する設定時不具合対応
 */
BOOL MBLDrawGetColor( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData			= NULL;
	BOOL						bRet			= FALSE;
	WORD						wColor			= 0;
	short						nMainIndex		= 0;
	short						nSubIndex		= 0;
	BOOL						bColor			= FALSE;
	int							i				= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	
	bRet = MBLDrawGetIndex( pHandle, &nMainIndex, &nSubIndex );
	if( bRet == FALSE ){
		return bRet;
	}

	/* todo 1. フリッカ開始かどうか確認しON/OFF色を取得するかどうか判断するように修正 */
	WORD wData=0;
	IPSSIsNumrData( &pData->numrFlicker, ( void* )&wData );
	if( wData & 1 ){
		if( pData->nFlickerOnOff && pData->nBlink ){
			nMainIndex = 1;
		} else if ( pData->nFlickerOnOff && (pData->nBlink == 0) ) {
			// ON/OFF色の交互表示がフリッカする時に、部品を押下する時に、色が正しくない不具合対応
			nMainIndex = 0;
		}
	}
	// 2007.07.03 nMainColorを0で初期化しておくと黒（No.0）の場合透過しない。
	pInfo->nMainColor = -1;

	for( i= 0; i < pData->wColorNum; i++ ){
		if( pData->ppnlColor[i].wIndex == nMainIndex ){
			BOOL bRef = MBLGetColor( &pData->ppnlColor[i].numrColor,  ( void* )&pInfo->nMainColor );
			if( bRef == FALSE ){
				return FALSE;
			}
			bColor = TRUE;
			break;
		}
	}

	pInfo->nSubColor = -1;

	for( i= 0; i < pData->wColorNum; i++ ){
		if( pData->ppnlColor[i].wIndex == nSubIndex ){
			BOOL bRef = MBLGetColor( &pData->ppnlColor[i].numrColor,  ( void* )&pInfo->nSubColor );
			if( bRef == FALSE ){
				return FALSE;
			}
			break;
		}
	}
	
	// 2007.07.03 図形塗りつぶし無しの場合
	if( pInfo->nMainColor == -1 ){				// 透過
		if( pInfo->pShape ){
			pInfo->pShape->para.nFill = -1;
		}
	}else{										// 塗りつぶしあり
		if( pInfo->pShape ){
			pInfo->pShape->para.nFill = 0;
		}		
	}

	/* 形状指定、多角形指定、扇形指定の場合							*/
	/* 周辺枠、縁取りがなければ背景色なし、あれば背景色はグレー		*/
	if( pData->wShapeType == PANEL_SHAPETYPE_FILE ){
		if( pData->nOutlineSize || pInfo->nEdgeColor != -1 ){
			pInfo->nMainColor	= 7;
			pInfo->nSubColor	= -1;
		}else{
			pInfo->nMainColor	= -1;
			pInfo->nSubColor	= -1;
		}
	}
	if( pData->wShapeType == PANEL_SHAPETYPE_POLY	||
		pData->wShapeType == PANEL_SHAPETYPE_PIE	){
		pInfo->nShapeColor = bColor ? pInfo->nMainColor : -1;
		if( pData->nOutlineSize || pInfo->nEdgeColor != -1 ){
			pInfo->nMainColor	= 7;
			pInfo->nSubColor	= -1;
		}else{
			pInfo->nMainColor	= -1;
			pInfo->nSubColor	= -1;
		}		
	}

	bRet = TRUE;

	return bRet;

}

/**
 * MBLDrawGetFile \n
 * 形状ファイルを取得する \n
 *
 * @param void*						pHandle \n
 *										I : 部品ハンドル \n
 * @param PPANEL_MULTI_DRAWBASEINFO	pData \n
 *										O : 描画情報 \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 */
BOOL MBLDrawGetFile( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	BOOL						bRet		= FALSE;
	short						nMainIndex	= 0;
	short						nSubIndex	= 0;
	int							i			= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	bRet = MBLDrawGetIndex( pHandle, &nMainIndex, &nSubIndex );
	if( bRet == FALSE ){
		return bRet;
	}

	/* 形状指定 */
	if( pData->wShapeType == PANEL_SHAPETYPE_FILE ){
		for( i = 0; i < pData->wShapeFileNum; i++ ){ 
			if( pData->ppnlShapeFile[i].wIndex == nMainIndex ){
				pInfo->pszFileName = pData->ppnlShapeFile[i].pnlFile.pszFileName;
				break;
			}			
		}
	}
	
	bRet = TRUE;

	return bRet;
}

/**
 * MBLDrawGetShape \n
 * 図形を取得する \n
 *
 * @param void*						pHandle \n
 *										I : 部品ハンドル \n
 * @param PPANEL_MULTI_DRAWBASEINFO	pData \n
 *										O : 描画情報 \n
 *
 * @return	TRUE  : 正常終了 \n
 *			FALSE : 異常終了 \n
 *
 * @see	MBLDrawParts \n
 */
BOOL MBLDrawGetShape( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	BOOL						bRet		= FALSE;
	short						nMainIndex	= 0;
	short						nSubIndex	= 0;
	int							i			= 0;

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	/* 多角形、扇形 */
	if( pData->wShapeType == PANEL_SHAPETYPE_POLY	||
		pData->wShapeType == PANEL_SHAPETYPE_PIE	){
		if( pData->ppnlShape ){
			pInfo->pShape = &pData->ppnlShape[0].pnlShape;
		}
	}
	bRet = TRUE;

	return bRet;

}

/**
 * MBLDrawGetBaseInfo \n
 * 描画情報を取得する \n
 *
 * @param void*						pHandle \n
 *										I : 部品ハンドル \n
 * @param PPNAEL_MULTI_DRAWBASEINFO	pInfo \n
 *										O : 描画情報 \n
 *
 * @return	NONE \n
 *
 * @see	MBLDarwParts \n
 */
BOOL MBLDrawGetBaseInfo( void* pHandle, PPANEL_MULTI_DRAWBASEINFO pInfo )
{
	ASSERT(pInfo != NULL);
	
	PPANEL_MULTIFUNC_PARTS_RUN pMem	= NULL;
	DWORD dwResult = 0;
	BOOL bRet = FALSE;

	pMem = (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData( pHandle );

	short nOnOff = 0;
	WORD wColor = 0;

	/* ベース情報 */
	bRet = MBLDrawGetBase( pHandle, pInfo );
	if( bRet == FALSE ){
		return bRet;
	}
	/* 周辺枠＆縁取り情報 */
	bRet = MBLDrawGetFrame( pHandle, pInfo );
	if( bRet == FALSE ){
		return bRet;
	}
	/* 形状ファイル情報 */
	bRet = MBLDrawGetFile( pHandle, pInfo );
	if( bRet == FALSE ){
		return bRet;
	}
	/* 図形情報 */
	bRet = MBLDrawGetShape( pHandle, pInfo );
	if( bRet == FALSE ){
		return bRet;
	}
	/* 色情報 */
	bRet = MBLDrawGetColor( pHandle, pInfo );
	if( bRet == FALSE ){
		return bRet;
	}	

	return bRet;
}


/**
 * MBLDrawGetCaptionInfo \n
 * 銘板描画情報を取得する \n
 *
 * @param void*							pHandle		I:部品ハンドル \n
 * @param PPNAEL_MULTI_DRAWCAPTIONINFO	pInfo		O:銘板描画情報 \n
 *
 * @return	NONE \n
 *
 * @see	MBLDarwParts \n
 * @todo 1. 2007.05.25 [仕様追加] タッチON/OFF/アドレスに連動機能追加
 * @todo 2. 2008.09.02 [APT08-033] 銘板の切換方法を、”文字列格納ﾌｧｲﾙで銘板を切り換える”にするとロックする件修正
 * 
 * @note	※※文字列テーブル参照時（pMem->nTxtTable == 1）にこの関数を使用する場合、\n
 *				コンテンツの開放処理が必要※※ \n
 */
BOOL MBLDrawGetCaptionInfo( void* pHandle, PPANEL_MULTI_DRAWCAPTIONINFO pInfo )
{
	PPANEL_MULTIFUNC_PARTS_RUN 	pMem 		= NULL;
	PPANEL_CAPTION1 			pCaption 	= NULL;
	short 						nOnOff 		= 0;
	TCHAR						*pszCaption = NULL;
	short 						nIndex		= 0;
	BOOL 						bRet 		= TRUE;
	int 						nMaxLang 	= 0;
	int 						i			= 0;
	
	pMem = (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);
	nMaxLang = IPSSGetLanguageNum(pHandle);
	int nCurLang = IPSSGetCurrentLanguage(pHandle);

	/* 直接指定 */
	if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_NONE ){
		nIndex	= 0;

	/* タッチON/OFFに連動 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH ){
		nIndex	= pMem->nTouchOn;

	/* ビットアドレスのON/OFFに連動 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_BIT ){
		if( IPSSIsNumrValid( &pMem->numrChangeCaption ) == 0 ){
			return FALSE;
		}
		IPSSIsNumrData( &pMem->numrChangeCaption, ( void* )&nIndex );
		
	/* ワードアドレスの値に連動 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_WORD ){
		if( IPSSIsNumrValid( &pMem->numrChangeCaption ) == 0 ){
			return FALSE;
		}
		IPSSIsNumrData( &pMem->numrChangeCaption, ( void* )&nIndex );
		if( nIndex < 0  ){ nIndex = 0;  }
		if( nIndex > 15 ){ nIndex = 15; }
	
	/* ファイル参照 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE ){
		/// todo 2. [APT08-033]不具合修正「直接指定同様0にしておく必要がある」
		nIndex	= 0;
		
	/* todo 1. 2007.05.25 仕様追加 : タッチ/ビットアドレスのON/OFFに連動 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH_AND_BIT ){
		nIndex	= pMem->nTouchOn;
		if( IPSSIsNumrValid( &pMem->numrChangeCaption ) == 0 ){
			return FALSE;
		}
		IPSSIsNumrData( &pMem->numrChangeCaption, ( void* )&nIndex );
		/// タッチONを優先させる
		if(	pMem->nTouchOn ) {
			nIndex	= pMem->nTouchOn;
		}

	}else{
		return FALSE;
	}

	pCaption		= &pMem->ppnlCaption[nIndex * nMaxLang + nCurLang];
	pInfo->nIndex	= nIndex * nMaxLang + nCurLang;

	/* フォント情報コピー */
	pInfo->stCaption.nCaptionAttrH = pCaption->nCaptionAttrH;				//  銘板の位置 左端 
	pInfo->stCaption.nCaptionOfstH = pCaption->nCaptionOfstH;				//  銘板の位置 横オフセット 
	pInfo->stCaption.nCaptionAttrV = pCaption->nCaptionAttrV;				//  銘板の位置 縦 
	pInfo->stCaption.nCaptionOfstV = pCaption->nCaptionOfstV;				//  銘板の位置 縦オフセット 
	memcpy( &pInfo->stCaption.font, &pCaption->font, sizeof( PANEL_FONT ) );//  フォント情報
	
	/* 文字列テーブル使用 */
	if( pMem->nTxtTable ){
		for( i = 0; i < pMem->wTxtIndexNum; i++ ){
			if( i == nIndex ){
				IPSSReleaseContents(pHandle, (void**)&pInfo->pszCaption );
				pInfo->pszCaption = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
								pMem->ppnlTxtIndex[i].wData, 0/*番号(未使用)*/, nCurLang, (WORD)-1);		//[NSV3 Porting]
			}
		}

	/* ファイル参照 */
	}else if( pMem->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE ){
		pInfo->pszCaption = pMem->pszDisp[nCurLang];

	/* 直接指定 */
	}else{
		pInfo->pszCaption = pCaption->pszCaption;
	}


	/* 文字色間接指定 */
	if( pMem->nIndirectCaptionColor ){
		if( IPSSIsNumrValid( &pMem->numrCaptionColor ) == 0 ){
			return FALSE;
		}
#ifdef _LINUX
		WORD wData = 0;
#else
		BYTE wData = 0;
#endif
		IPSSIsNumrData( &pMem->numrCaptionColor, ( void* )&wData );
		pInfo->stCaption.font.bFontColor = wData;
	}


	/* ラスタフォント */
	if( pInfo->stCaption.font.nFontPoint & 0x8000 ){
		pInfo->nState = PANEL_DRAWCAPTION_RASTER;
	/* Windowsフォント */
	}else{
		// 2007.06.02 m.sato データがない場合の回避
		if( pInfo->stCaption.font.nFontPoint == 0 || _tcslen( pInfo->stCaption.font.szFontName ) == 0 ){
			pInfo->nState = PANEL_DRAWCAPTION_RASTER;
			pInfo->pszCaption = NULL;
		}else{
		if( pInfo->pszCaption && _tcslen( pInfo->pszCaption ) ){
			pInfo->nState = PANEL_DRAWCAPTION_TRUE;
			// インデックス（ワードアドレスなど）×最大銘板数に現在の銘板番号の値を加えてBMPデータを取り出す
			pInfo->pBitmap = pMem->pTTBitmap[nIndex * nMaxLang + nCurLang];
		}else{
			pInfo->nState = PANEL_DRAWCAPTION_RASTER;
			pInfo->pszCaption = NULL;
		}
	}
	}

	return bRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
* MBLDrawFlickerの説明\n
*   フリッカ表示を行なう\n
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
BOOL MBLDrawFlicker(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{

	PPANEL_MULTIFUNC_PARTS_RUN	pData		= NULL;
	RECT						rBounds		= { 0 };
	RECT						rectFrame	= { 0 };
	RECT						rIn			= { 0 };
	AGSWINDOW_SYS*				agsGS		= NULL;
	int							nType		= 0;	
	int							nFlickerType= 0;
	int							iRet		= 1;
	PANEL_MULTI_DRAWBASEINFO    baseInfo	= { 0 };

	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );	
	
	if ( pData->nTouchAgainFlicker != MBL_TOUCH_AGAIN_FLICKER_NORMAL ) {
		pData->nBlink = 0;
		pData->bFlickerIn = FLICKER_NORMAL;
		return TRUE;
	}

	if( IPSSIsCtrlFlag( &pData->numrDisp, pData->nIndirectDisp ) == 1 ){
		if( pData->szLibName[0] ){
			IPSSSetMyExUsrData( pHandle , pData->dwUserDataSize , pData->pvUserData );
			iRet = IPSSCallUserDllFunc( pHandle,
										( wParam == IPPI_REFRESH_FLICKER_ON ) ? IPPI_DLL_FLICKER_ON : IPPI_DLL_FLICKER_OFF,
										( TCHAR* )pData->szLibName,
										0 );
		}

		if( iRet != 1 ){
			return TRUE;
		}

		IPSSGenifaGetAgs( pHandle, &agsGS );
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		// 周辺枠内部の矩形を計算
		IPSSDrawBox( pHandle, 0, 0, &rBounds, &rIn, 0, -1, -1, pData->nOutlineSize, -1, -1, ( pData->nOutline ) ? pData->wOutlineCol[2] : -1 );


		MBLDrawGetBaseInfo( pHandle, &baseInfo );
		/* 2007.04.25 langxj 部品形状TYPEを指定する。*/
		nType = baseInfo.nState == PANEL_DRAWBASE_OVAL ? 1 : 0;

		nFlickerType = IPSSGetFlickerType( pHandle, pData->wFlickerIndex );
		pData->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;

		if( pData->nFlickerOnOff ){
			pData->nChanged = 1;
			MBLDrawParts( pHandle, lParam, pData );
			
		}else{
			switch( nFlickerType ) {
			case FLICKER_REVERSECOLOR:	//色を反転して表示
				if ( baseInfo.nState != PANEL_DRAWBASE_SHAPE) {
					MBLFlickerReverseColor( pHandle, agsGS, &rBounds, &rIn, &rectFrame, nType) ;
				} else {
					pData->nChanged = 1;
					MBLDrawParts( pHandle, lParam, pData );
				}
				break;
			case FLICKER_DISPLAYPARTS:	//表示/非表示でフリッカ
				pData->nChanged = 1;
				MBLFlickerDisplayParts( pHandle, lParam, pResult, agsGS, &rBounds, &rIn, &rectFrame, nType );
				break;
			case FLICKER_SPECIFYCOLOR:	// 指定色でフリッカ
				MBLFlickerSpecifyColor( pHandle, lParam, pResult, agsGS, &rectFrame);
				break;
			default:
				break;
			}
		}
		// todo 1 
		if( ( nFlickerType != FLICKER_REVERSECOLOR &&
		( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
				pData->nOverlap = 1;
				PIPPI_DRAW_PARTS pidpDraw = ( IPPI_DRAW_PARTS* )lParam;
				IPSSDispAllPageRect( pHandle,  &rBounds, &rectFrame, pidpDraw->lDispIndex );
				pData->nOverlap = 0;
		}
	}

	return TRUE;

}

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
 * @return  BOOL \n
 *				常にTRUE \n
 */
BOOL MBLFlickerReverseColor( void* pHandle, AGSWINDOW_SYS *agsGS, RECT* rBounds, RECT* rIn, RECT* rectFrame, int nType )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData = NULL;
	
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );	
	IPSSDispFlicker (pHandle, agsGS, rBounds, rIn, rectFrame, nType, pData->wFlickerIndex );

	return TRUE;
}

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
 * @return  BOOL \n
 *				常にTRUE \n
 */
BOOL MBLFlickerSpecifyColor( void* pHandle, void* lParam, void* pResult, AGSWINDOW_SYS *agsGS, RECT* rectFrame )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData = NULL;
	
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );	
	if( pData->nBlink == 1 ){
		if( IPSSGetBackColorPartsFlag( pHandle, pData->wFlickerIndex )	&&
			IPSSGetLabelColorPartsFlag( pHandle, pData->wFlickerIndex )	){
			pData->bFlickerIn = FLICKER_BOTHCOLOR_SPECIFICATION;

		}else if( IPSSGetBackColorPartsFlag( pHandle, pData->wFlickerIndex ) ){
			pData->bFlickerIn = FLICKER_PARTSCOLOR_SPECIFICATION;

		} else if ( IPSSGetLabelColorPartsFlag( pHandle, pData->wFlickerIndex ) ){
			pData->bFlickerIn = FLICKER_LABELCOLOR_SPECIFICATION;
		} else {
			return TRUE;
 		}

		push_graphics( agsGS );
		IPSSDispClip( pHandle, agsGS, rectFrame );
		MBLDrawParts( pHandle, lParam, pData );
		pop_graphics( agsGS );
		pData->bFlickerIn = FLICKER_NORMAL;       // CB/350 修正　
		return TRUE;
	}	

	pData->bFlickerIn = FLICKER_NORMAL;
	push_graphics( agsGS );
	IPSSDispClip( pHandle, agsGS, rectFrame );
	MBLDrawParts( pHandle, lParam, pData );
	pop_graphics( agsGS );

	return TRUE;
}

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
 * @return  BOOL \n
 *				常にTRUE \n
 * @todo1.	2007.12.03 [NSV700E] 表示・非表示フリッカを重ねて配置した部品に設定するとロックしたように見える。\n
 */
BOOL MBLFlickerDisplayParts( void* pHandle, void* lParam, void* pResult, AGSWINDOW_SYS *agsGS, RECT* rBounds, RECT* rIn, RECT* rectFrame, int nType )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData 		= NULL;
	PANEL_MULTI_DRAWBASEINFO    baseInfo	= { 0 };
	MBLDrawGetBaseInfo( pHandle, &baseInfo );
	
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle ); 
	if( pData->nBlink == 1 ){
		if( IPSSGetDispType( pHandle, pData->wFlickerIndex ) == 0 ){
			// CB191 修正：※部品図形を描画させるためには、IPSSDispShape関数をここから呼び出し描画させる必要がある。
			if ( baseInfo.nState == PANEL_DRAWBASE_SHAPE) {
				pData->bFlickerIn = FLICKER_PARTS_HIDE;
				IPSSDispShape( pHandle, rBounds, baseInfo.pShape->para.wType, baseInfo.pShape, agsREP );
			} else {
				IPSSGetMyRect( pHandle, rBounds );
				IPSSGetMyFrame( pHandle, rectFrame );

				push_graphics( agsGS );
			
				IPSSDispBack( pHandle, rBounds, rectFrame );
				pData->nOverlap = 1;
				IPSSDispAllPageRect( pHandle, rBounds, rectFrame, 0 );
				pData->nOverlap = 0;
				pop_graphics( agsGS );
				
				// todo 1. フリッカ描画は完了しているのでここでパラメータをリセットしておかないと、
				// 再帰呼び出しで無限ループに陥る。
				// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
				// pData->nBlink = 0;
				
			}
			
		} else {	//銘板非表示
			push_graphics( agsGS );
			pData->bFlickerIn = FLICKER_LABEL_HIDE;
			MBLDrawParts( pHandle, lParam, pData );
			pop_graphics( agsGS );
		}

		return TRUE;
	}

	pData->bFlickerIn = FLICKER_NORMAL;
	push_graphics( agsGS);
	IPSSDispClip( pHandle,agsGS,rectFrame );
	MBLDrawParts( pHandle, lParam, pData );
	pop_graphics( agsGS );

	return TRUE;
}

