#include <stdlib.h>
#include <string.h>
#include <gframeanimationframe.h>
#include <gframeanimationscreen.h>
#include <gscreen.h>
#include <gprivate.h>

extern void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize);

/*
 *	<summary>		:	GFrameAnimationFrame用関数テーブル
 *
 *	<description>	:	GFrameAnimationFrameおよびその親クラスで定義している関数
 *						テーブル構造体である。GFrameAnimationFrameおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GFrameAnimationFrame_VMT vmt=
{
	/* GBaseWindow	>> */
	GFrameAnimationFrame_MessageProcedure,
	GFrameAnimationFrame_CallBackMessageProcedure,
	GFrameAnimationFrame_GetType,
	GFrameAnimationFrame_GetID,
	GFrameAnimationFrame_GetXPosition,
	GFrameAnimationFrame_GetYPosition,
	GFrameAnimationFrame_GetPosition,
	GFrameAnimationFrame_GetWidth,
	GFrameAnimationFrame_GetHeight,
	GFrameAnimationFrame_GetSize,
	GFrameAnimationFrame_SetBounds,
	GFrameAnimationFrame_GetBounds,
	GFrameAnimationFrame_CalcClientRect,
	GFrameAnimationFrame_GetClientRect,
	GFrameAnimationFrame_ClientToScreen,
	GFrameAnimationFrame_GetStyle,
	GFrameAnimationFrame_SetVisibleStatus,
	GFrameAnimationFrame_GetVisibleStatus,
	GFrameAnimationFrame_SetEnableStatus,
	GFrameAnimationFrame_GetEnableStatus,
	GFrameAnimationFrame_SetConsumableStatus,
	GFrameAnimationFrame_GetConsumableStatus,
	GFrameAnimationFrame_SetCaptionStatus,
	GFrameAnimationFrame_GetCaptionStatus,
	GFrameAnimationFrame_SetFocusStatus,
	GFrameAnimationFrame_GetFocusStatus,
	GFrameAnimationFrame_SetStyleStatus,
	GFrameAnimationFrame_GetStyleStatus,
	GFrameAnimationFrame_SetParent,
	GFrameAnimationFrame_GetParent,
	GFrameAnimationFrame_SetFocusInformation,
	GFrameAnimationFrame_GetFocusInformation,
	GFrameAnimationFrame_Create,
	GFrameAnimationFrame_Delete,
	GFrameAnimationFrame_ImportProperty,
	GFrameAnimationFrame_ExportProperty,
	GFrameAnimationFrame_Paint,
	GFrameAnimationFrame_OnDraw,
	GFrameAnimationFrame_OnNcDraw,
	GFrameAnimationFrame_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GFrameAnimationFrame_MouseMove,
	GFrameAnimationFrame_OnMouseMove,
	GFrameAnimationFrame_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GFrameAnimationFrame_LButtonPress,
	GFrameAnimationFrame_OnLButtonPress,
	GFrameAnimationFrame_OnNcLButtonPress,
	GFrameAnimationFrame_LButtonRelease,
	GFrameAnimationFrame_OnLButtonRelease,
	GFrameAnimationFrame_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GFrameAnimationFrame_RButtonPress,
	GFrameAnimationFrame_OnRButtonPress,
	GFrameAnimationFrame_OnNcRButtonPress,
	GFrameAnimationFrame_RButtonRelease,
	GFrameAnimationFrame_OnRButtonRelease,
	GFrameAnimationFrame_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrameAnimationFrame_KeyPress,
	GFrameAnimationFrame_KeyRelease,
	GFrameAnimationFrame_SetFocus,
	GFrameAnimationFrame_KillFocus,
	GFrameAnimationFrame_Timer,
	GFrameAnimationFrame_User,
	GFrameAnimationFrame_Char,
	GFrameAnimationFrame_Close,
	GFrameAnimationFrame_DeleteChild,
	GFrameAnimationFrame_SetMemorySpace,
	GFrameAnimationFrame_GetMemorySpace,
	GFrameAnimationFrame_SetDrawForceStatus,
	GFrameAnimationFrame_GetDrawForceStatus,
	GFrameAnimationFrame_SetRedrawStatus,
	GFrameAnimationFrame_GetRedrawStatus,
	GFrameAnimationFrame_ClearDrawStatus,
	GFrameAnimationFrame_AddDirtyRect,
	GFrameAnimationFrame_SetPrevTimerObject,
	GFrameAnimationFrame_GetPrevTimerObject,
	GFrameAnimationFrame_SetNextTimerObject,
	GFrameAnimationFrame_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GFrameAnimationFrame_AddDirtyRectLayer,
	GFrameAnimationFrame_SetDrawForceStatusLayer,
	GFrameAnimationFrame_GetDrawForceStatusLayer,
	GFrameAnimationFrame_SetRedrawStatusLayer,
	GFrameAnimationFrame_GetRedrawStatusLayer,
	GFrameAnimationFrame_SetLayerID,
	GFrameAnimationFrame_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GFrameAnimationFrame_HoldImageData,
	GFrameAnimationFrame_GetImageData,
	GFrameAnimationFrame_CleanImageData,
	GFrameAnimationFrame_Active,
	GFrameAnimationFrame_OnActive,
	GFrameAnimationFrame_SetActiveStatus,
	GFrameAnimationFrame_GetActiveStatus,

	GFrameAnimationFrame_OnCreate,
	GFrameAnimationFrame_PreDelete,
	GFrameAnimationFrame_PreKeyPress,
	GFrameAnimationFrame_PreKeyRelease,
	GFrameAnimationFrame_OnUser,
	GFrameAnimationFrame_PrePress,
	GFrameAnimationFrame_PreRelease,
	GFrameAnimationFrame_PrePaint,
	GFrameAnimationFrame_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GFrameAnimationFrame_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GFrameAnimationFrame_OnUpdateDB,	/* GUIデータベース対応 */
	GFrameAnimationFrame_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GFrameAnimationFrame_SetBackGroundDesign,
	GFrameAnimationFrame_GetBackGroundDesign,
	GFrameAnimationFrame_CreateChildren,
	GFrameAnimationFrame_AddChild,
	GFrameAnimationFrame_DeleteAllChildren,
	GFrameAnimationFrame_GetChild,
	GFrameAnimationFrame_GetChildList,
	GFrameAnimationFrame_DrawChildren,
	GFrameAnimationFrame_DrawBackGround,
	GFrameAnimationFrame_SetActiveChild,
	GFrameAnimationFrame_GetActiveChild,

	GFrameAnimationFrame_EndModal,
	GFrameAnimationFrame_AddBlinkControl,
	GFrameAnimationFrame_RemoveBlinkControl,
	GFrameAnimationFrame_AddScrollControl,
	GFrameAnimationFrame_RemoveScrollControl,
	GFrameAnimationFrame_SetPictureData,
	GFrameAnimationFrame_GetPictureData,
	GFrameAnimationFrame_GetPositionChild,
	GFrameAnimationFrame_SetNoResponseBaseArea,
	GFrameAnimationFrame_GetNoResponseBaseArea,
	GFrameAnimationFrame_SetReleaseType,
	GFrameAnimationFrame_GetReleaseType,
	GFrameAnimationFrame_GetChildAt,

	GFrameAnimationFrame_AddFrameAnimation,
	GFrameAnimationFrame_RemoveFrameAnimation,
/* 	GFrameAnimationFrame_StartAutoPlayFrameAnimation, */
/* 	GFrameAnimationFrame_StartFrameAnimation, */
/* 	GFrameAnimationFrame_ResetFrameAnimation, */
/* 	GFrameAnimationFrame_RestartFrameAnimation, */
	GFrameAnimationFrame_FindFrameAnimation,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GFrameAnimationFrame関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GFrameAnimationFrameオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GFrameAnimationFrame_VMT *GWGetGFrameAnimationFrameVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GFrameAnimationFrameオブジェクトのメモリを確保し、初期化を実施する。
 */
GFrameAnimationFrame* GWNewGFrameAnimationFrame( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GFrameAnimationFrame *pNewObject;

/* 	pNewObject = (GFrameAnimationFrame*)malloc(sizeof(GFrameAnimationFrame)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GFrameAnimationFrame*)GMMemoryAlloc( ucType, ucPlane, sizeof(GFrameAnimationFrame));
	if( pNewObject == NULL )
		return NULL;

	memset( pNewObject, 0, sizeof(GFrameAnimationFrame) );
	GWInitGFrameAnimationFrame( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GFrameAnimationFrame* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GFrameAnimationFrameオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGFrameAnimationFrame( GFrameAnimationFrame* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	GWInitGPanel( (GPanel*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GFRAME;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						フレームでは無処理である。
 */
GClassMP( GFrameAnimationFrame )
GInheritMP( GPanel )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						フレームでは無処理である。
 */
GClassCBMP( GFrameAnimationFrame )
GEndClassCBMP()

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCPanelオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress
 *						処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationFrame_OnMouseMove( void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	GWindow *pWindow = NULL;
	GPanel *pPanel = NULL;
	unsigned char ucType = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ) 
			continue;
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) ); 

			/* プレス処理 */
			return GWGetVmt( GBaseWindow_VMT, pChild)->MouseMove( pChild, ulStatus, gptChild );
		}else{
			break;
		}
	}

	return FALSE;
}
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCPanelオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress
 *						処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationFrame_OnLButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ) 
			continue;

#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			long lIndex = 0;
			GBaseWindow *pListChild = NULL;
			void *pvItem = NULL;
			RemoveGBaseWindowList( &((GPanel*)pSelf)->pChildList, pChild );

			/* リストの検索位置を初期化 */
			if( (pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL ){
				return FALSE;
			}

			/* リストの検索処理 */
			for( lIndex = 0; (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pListChild )) != NULL; lIndex++ ){
				if( GWGetVmt( GBaseWindow_VMT,pListChild )->GetLayerID( pListChild ) > GWGetVmt( GBaseWindow_VMT,pChild )->GetLayerID( pChild ) ){
					break;
				}
			}

			InsertGBaseWindowList( &((GPanel*)pSelf)->pChildList, lIndex, (GBaseWindow*)pChild );
		}
		else{
#endif/*_DISABLE_GLAYER_*/
			/*  最前面に移動(リストの最後へ移動) */
			MoveLastGBaseWindowList( &((GPanel*)pSelf)->pChildList, pChild );
#ifndef	_DISABLE_GLAYER_
		}
#endif/*_DISABLE_GLAYER_*/
		GWGetVmt( GBaseWindow_VMT, pSelf )->AddRefreshRect( pChild, NULL, GW_REFRESH_BGERASE );
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) ); 

			/* プレス処理 */
			GWGetVmt( GBaseWindow_VMT, pChild)->LButtonPress( pChild, ulStatus, gptChild );

			/* フォーカス設定 */
			((GPanel*)pSelf)->pActiveChild = pChild;
			GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );

			/* 左マウスプレスオブジェクト */
			((GPanel*)pSelf)->pOnLBPChild = pChild;
			return TRUE;
		}else{
			break;
		}
	}

	return FALSE;
}

void GFrameAnimationFrame_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, fErase );
	}
}

/*
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 */
void GFrameAnimationFrame_DrawChildren( void *pSelf, GWDC *pDC )
{
	/* プラットフォーム側ハンドル情報				*/
	HGDRAW	hDraw;
	/* アニメーション用描画バッファ側ハンドル情報	*/

	GWDC *	pVDC = NULL;
	HGDRAW	hVDraw = NULL;
	HGVRAM	hVVram;

	void *pvItem;//,*pvBackup;
	GBaseWindow* pChild;
//	GBaseWindow* pOverlapChild;
	GRect grBounds;
//	GRect grOverlapBounds;
	GRect grClip;
	GRect grInceptRect;
	GFrameAnimation* pgfaFrameAnimation;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GBitBltSrc gbSrcBackup;
	GBitBltDest gbDestBackup;
	GRect grSrc;

	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	short nWidth;
	int nPlotPosition;
	int nPlotPositionPast;
	int nScreenWidth = 0;
	int nScreenHeight = 0;
	unsigned short *pFbRGB;
	unsigned char *pFbAlpha;
	int nIsBitBlt = TRUE;
	unsigned short	usPenSize;
	unsigned char ucUseColorMask;
	GColor gcRedMask,gcGreenMask,gcBlueMask;
	short	fChangeLocale =FALSE;		/* ロケール変更あり/なし	*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* プラットフォーム側ハンドル情報				*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);
	/* アニメーション用描画バッファ側ハンドル情報	*/
	hVVram = ((GFrameAnimationScreen *)GWGetScreen())->hVVram;

	/* アニメーション用描画バッファの幅・高さを取得	*/
	if( hVVram ){
		pVDC   = ((GFrameAnimationScreen *)GWGetScreen())->pVWDC;
		hVDraw = GWGetVmt(GWDC_VMT, pVDC)->GetHGDRAW(pVDC);
		memcpy( ((GFrameAnimationScreen *)GWGetScreen())->pVWDC,((GScreen *)GWGetScreen())->pDC, sizeof(GWDC) );
		((GFrameAnimationScreen *)GWGetScreen())->pVWDC->hDraw = hVDraw;
		nScreenWidth  = hVVram->nWidth;
		nScreenHeight = hVVram->nHeight;
	}

	/* リストの検索位置を初期化		*/
	pvItem = FindFirstItemGBaseWindowList(&((GPanel *)pSelf)->pChildList);
	if(pvItem == NULL) {
		return;
	}

	/* クリッピング領域を取得 */
	GDGetClipRect(hDraw, &grClip);

	/* GPanel/GWindowからロケール変更の有り無しを取得する	*/
	if(((GBaseWindow *)pSelf)->usType == GPANEL) {
		fChangeLocale = ((GPanel *)pSelf)->fChangeLocale;
		if(fChangeLocale) {
			((GPanel *)pSelf)->fChangeLocale = FALSE;
		}
	}
	else if(((GBaseWindow *)pSelf)->usType == GWINDOW) {
		fChangeLocale = ((GWindow *)pSelf)->fChangeLocale;
		if(fChangeLocale) {
			((GWindow *)pSelf)->fChangeLocale = FALSE;
		}
	}

	/* リストの検索処理			*/
	while((pvItem = FindNextItemGBaseWindowList(&((GPanel *)pSelf)->pChildList, pvItem, &pChild)) != NULL) {

		/* 非表示ならば次のコントロール・図形へ		*/
		if(GWGetVmt(GBaseWindow_VMT, pChild)->GetVisibleStatus(pChild) == FALSE) {
			continue;
		}
		GWGetVmt(GBaseWindow_VMT, pChild)->GetBounds(pChild, &grBounds);

		/* 描画領域範囲内か確認					*/
		if(GRInceptRect(&grBounds, &grClip, &grInceptRect) == FALSE) {
			continue;
		}

		if( GWGetVmt( GPanel_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE ) == FALSE ){
			if( GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_DRAWFORCE ) == FALSE &&
					GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_REDRAW ) == FALSE ){
				continue;
			}
		}else{
			GWGetVmt( GBaseWindow_VMT, pChild)->SetStyleStatus( pChild, GW_STYLE_DRAWFORCE, TRUE );
		}

#ifdef __EVENT_DEBUG__
		GEGetSystemTime( &gsst[nWrite] );
#endif /* __EVENT_DEBUG__ */

		/* オブジェクトの左上を原点とする	*/
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin(pDC, (short)-GWGetVmt(GBaseWindow_VMT, pChild)->GetXPosition(pChild),
													(short)-GWGetVmt(GBaseWindow_VMT, pChild)->GetYPosition(pChild));

		/* アニメーション情報取得			*/
		pgfaFrameAnimation = GWGetVmt(GFrameAnimationFrame_VMT, pSelf)->FindFrameAnimation(pSelf, GWGetVmt(GBaseWindow_VMT, GWGetVmt( GWindow_VMT, pChild)->GetPanel(pChild))->GetType(GWGetVmt( GWindow_VMT, pChild)->GetPanel(pChild)));

		/*------------------------------------------*/
		/* 通常のコントロール・図形の場合			*/
		if(pgfaFrameAnimation == NULL) {

			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);
		/*------------------------------------------*/
		/* 通常のアニメーションを使用するコントロール・図形の場合			*/
		} else if( GWGetVmt( GFrameAnimation_VMT, pgfaFrameAnimation )->GetAdvancedAnimationStatus( pgfaFrameAnimation ) == FALSE ) {
			/* 子オブジェクト描画 */

			/* コントロールに対するアクセス処理 */
/* 			GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->AccessObject( pgfaFrameAnimation, pChild ); */

			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);

		/*------------------------------------------*/
		/* エフェクトつきコントロール・図形だが		*/
		/* サイズが描画バッファより大きい場合		*/
		} else if((pgfaFrameAnimation != NULL) &&
			((pChild->nWidth > nScreenWidth) || (pChild->nHeight > nScreenHeight))) {

			/* 子オブジェクト描画 */

			/* コントロールに対するアクセス処理 */
/* 			GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->AccessObject( pgfaFrameAnimation, pChild ); */

			/* 子オブジェクト描画 */
			GWGetVmt( GBaseWindow_VMT, pChild)->Paint(pChild, pDC);

		/*------------------------------------------*/
		/* エフェクトつきコントロール・図形の場合	*/
		} else {
			if (pVDC == NULL) {
				return;
			}
			if (hVDraw == NULL) {
				return;
			}
			/* エフェクト状態管理用変数初期化	*/
			GDMZeroClear(&gbSrc, sizeof(GBitBltSrc ));
			GDMZeroClear(&gbDest, sizeof(GBitBltDest));

			/* 外周線の幅を取得					*/
			usPenSize = 1;

			/* オブジェクト座標を取得			*/
			GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grSrc );
			gbSrc.nX = 0;
			gbSrc.nY = 0;
			gbSrc.nWidth  = (short)(grSrc.nXmax - grSrc.nXmin + 1);
			gbSrc.nHeight = (short)(grSrc.nYmax - grSrc.nYmin + 1);

			/* 外周線の幅をパラメータに反映		*/
			ReflectPenSizeToSrcParam(&gbSrc, usPenSize);

			gbDest.geDrawMode.ucDrawingMode = GRASTER_OPERATION_COPY;
			nIsBitBlt = TRUE;

			/* 仮想VRAM内の使用する範囲を算出	*/
			nXmax = (short)min((grSrc.nXmax - grSrc.nXmin + usPenSize), (nScreenWidth  - 1));
			nYmax = (short)min((grSrc.nYmax - grSrc.nYmin + usPenSize), (nScreenHeight - 1));
			nX = nXmin = 0;
			nY = nYmin = 0;
			nWidth  = (short)(nXmax - nXmin + 1);

			/* 仮想VRAM内の使用範囲をゼロクリアする	*/
			nPlotPosition = nYmin * nScreenWidth + nXmin;
			pFbRGB   = (unsigned short*)hVVram->pcFrameBuffer;
			pFbAlpha = (unsigned char *)hVVram->pcAlphaFrameBuffer;
			for(nY = nYmin; nY <= nYmax; nY++) {
				GDMZeroClear(&pFbRGB  [nPlotPosition], sizeof(unsigned short) * nWidth);
				GDMZeroClear(&pFbAlpha[nPlotPosition], sizeof(unsigned char ) * nWidth);
				nPlotPosition += nScreenWidth;
			}

			/* 文字透明度有無フラグ初期化		*/
			hVDraw->ucHasTextAlpha = 0;
			hVDraw->ucHasTextShade = 0;

//#ifndef	_DISABLE_GLAYER_
//			pVDC->usLayer = 0xFFFF;
//#endif/*_DISABLE_GLAYER_*/

			/* プラットフォーム側のカラーマスクをアニメーション用バッファ側に反映	*/
			GDGetColorMask(hDraw , &ucUseColorMask, &gcRedMask, &gcGreenMask, &gcBlueMask );
			GDSetColorMask(hVDraw,  ucUseColorMask,  gcRedMask,  gcGreenMask,  gcBlueMask );

			/* フレームアニメーション用描画コンテキストに対して、外周線の幅	*/
			/* 分のオフセット値を設定する									*/
			GWGetVmt(GWDC_VMT, pVDC)->OffsetOrigin(pVDC, (short)-(usPenSize/2), (short)-(usPenSize/2));

			/* フレームアニメーション描画前処理 */
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->BeforePaint(
								pgfaFrameAnimation, pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* アニメーション用イメージキャッシュバッファを一旦破棄する	*/
			/* 必要があるか否かをGFrameAnimationに問い合わせる			*/
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation)->IsCacheFlush(pgfaFrameAnimation)) {
				GWGetVmt(GBaseWindow_VMT, pChild)->CleanImageData(pChild);
			}

			/* 子オブジェクト描画				*/
			if(GWGetVmt(GBaseWindow_VMT, pChild)->GetImageData(pChild, hVVram, gbSrc) == NULL) {	/* キャッシュチェック	*/
				GDEffectParamGet( &gbSrcBackup, &gbDestBackup );
				GWGetVmt(GBaseWindow_VMT, pChild)->Paint(pChild, pVDC);								/* 描画					*/
				GDEffectParamSet( &gbSrcBackup, &gbDestBackup );
				GWGetVmt(GBaseWindow_VMT, pChild)->HoldImageData(pChild, hVVram, gbSrc);			/* キャッシュトライ		*/
			}

			/* 子オブジェクトのクライアント領域を取得し、転送先パラメータに設定 */
			{
			GRect	grClientRect;
			GWGetVmt(GControl_VMT, pChild)->GetClientRect(pChild, &grClientRect);
			GRMapToScreenRect(hDraw, &grClientRect);
			gbDest.nX      = grClientRect.nXmin;
			gbDest.nY      = grClientRect.nYmin;
			gbDest.nWidth  = (short)(grClientRect.nXmax - grClientRect.nXmin + 1);
			gbDest.nHeight = (short)(grClientRect.nYmax - grClientRect.nYmin + 1);
			}

			/* フレームアニメーション描画後処理 */
			if(GWGetVmt(GFrameAnimation_VMT, pgfaFrameAnimation )->AfterPaint(
								pgfaFrameAnimation, pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* オフセット値を元に戻す			*/
			GWGetVmt(GWDC_VMT, pVDC)->OffsetOrigin(pVDC, (short)(usPenSize/2), (short)(usPenSize/2));

			/* 文字透明度有無フラグ判定			*/
			/* 文字列描画部分のα値は最上位bitがOnになっているため、bitblt処理前にクリアしておく */
			if(hVDraw->ucHasTextAlpha != 0) {
				nPlotPosition = nPlotPositionPast = nYmin * nScreenWidth + nXmin;
				for(nY = nYmin; nY <= nYmax; nY++) {
					for(nX = nXmin; nX <= nXmax; nX++) {
						pFbAlpha[nPlotPosition] = (unsigned char)(pFbAlpha[nPlotPosition] & 0x7f);
						nPlotPosition++;
					}
					nPlotPositionPast += nScreenWidth;
					nPlotPosition = nPlotPositionPast;
				}
			}

			/* クリッピング座標値再設定			*/
			gbDest.grClip = hDraw->grClipRect;
			if((gbDest.grClip.nXmax + 1) > hDraw->hSystemVram->nWidth) {
				gbDest.grClip.nXmax = (short)(hDraw->hSystemVram->nWidth - 1);
			}
			if((gbDest.grClip.nYmax + 1) > hDraw->hSystemVram->nHeight) {
				gbDest.grClip.nYmax = (short)(hDraw->hSystemVram->nHeight - 1);
			}

			/* BitBlt処理						*/
			if(nIsBitBlt == TRUE) {
				GDBitBltTransform(hVDraw, gbSrc, hDraw, gbDest);
			}
		}

		/* オフセット原点を元に戻す				*/
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin(pDC, GWGetVmt(GBaseWindow_VMT, pChild)->GetXPosition(pChild),
													GWGetVmt(GBaseWindow_VMT, pChild)->GetYPosition(pChild));

/* 		pvBackup = pvItem; */
/* 		pvItem = pvBackup; */

#ifdef	__EVENT_DEBUG__
		GEGetSystemTime( &gest[nWrite] );
		if( ++nWrite == 500 ) nWrite = 0;
#endif/*__EVENT_DEBUG__*/
	}
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレームアニメーションの追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GFrameAnimation *pAddFrameAnimation;	:追加するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストに
 *						指定のフレームアニメーションを追加する。
 */
void GFrameAnimationFrame_AddFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation )
{
	GFrameAnimation *pFrameAnimation;
	GFrameAnimation *pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pAddFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	if( pFrameAnimation == NULL ){
/* 		((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation = pAddFrameAnimation; */
		((GFrameAnimationFrame*)pSelf)->pFrameAnimation = pAddFrameAnimation;
		GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetPrevFrameAnimation( pAddFrameAnimation, NULL );
		GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetNextFrameAnimation( pAddFrameAnimation, NULL );
		return;
	}

	while( pFrameAnimation != NULL ){
		if( pFrameAnimation == pAddFrameAnimation ){
			return;
		}
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext == NULL ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->SetNextFrameAnimation( pFrameAnimation, pAddFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetPrevFrameAnimation( pAddFrameAnimation, pFrameAnimation );
			GWGetVmt( GFrameAnimation_VMT, pAddFrameAnimation )->SetNextFrameAnimation( pAddFrameAnimation, NULL );
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレームアニメーションの削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GFrameAnimation *pRemoveFrameAnimation;	:削除するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストから
 *						指定のフレームアニメーションを削除する。
 */
void GFrameAnimationFrame_RemoveFrameAnimation( void *pSelf, GFrameAnimation* pRemoveFrameAnimation )
{
	GFrameAnimation *pFrameAnimation;
	GFrameAnimation *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRemoveFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	if( pFrameAnimation == NULL ){
		return;
	}

	if( pFrameAnimation == pRemoveFrameAnimation ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext ){
			GWGetVmt( GFrameAnimation_VMT, pNext )->SetPrevFrameAnimation( pNext, NULL);
		}
/* 		((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation = pNext; */
		((GFrameAnimationFrame*)pSelf)->pFrameAnimation = pNext;
		return;
	}

	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation(pFrameAnimation);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveFrameAnimation ){
			pPrev = GWGetVmt( GFrameAnimation_VMT, pRemoveFrameAnimation )->GetPrevFrameAnimation(pRemoveFrameAnimation);
			pNext = GWGetVmt( GFrameAnimation_VMT, pRemoveFrameAnimation )->GetNextFrameAnimation(pRemoveFrameAnimation);
			if( pNext )
			{
				GWGetVmt( GFrameAnimation_VMT, pNext )->SetPrevFrameAnimation(pNext, pPrev);
			}
			if( pPrev ){
				GWGetVmt( GFrameAnimation_VMT, pPrev )->SetNextFrameAnimation(pPrev, pNext);
			}
			return;
		}
		pFrameAnimation = pNext;
	}
}

#if 0
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	自動再生開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	自動再生が設定されているフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimationFrame_StartAutoPlayFrameAnimation( void *pSelf )
{
	GFrameAnimation *pFrameAnimation;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	
/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetAutoPlayStatus( pFrameAnimation ) == TRUE ){
			GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	再生開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	再生開始するコントロール・図形ID
 *
 *	<return>		:	FALSE:再生失敗
 *						TRUE:再生成功
 *
 *	<description>	:	usIDで指定されるフレームアニメーションを再生開始する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationFrame_StartFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			return GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Start( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID:	初期フレームに戻すコントロール・図形ID
 *
 *	<return>		:	FALSE:リセット失敗
 *						TRUE:リセット成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationFrame_ResetFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			return GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Reset( pFrameAnimation );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを指定フレームから開始する。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:再生するコントロール・図形ID
 *						(i)unsigned long ulKeyFrame;			:開始キーフレーム
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定したキーフレームから開始する。
 *
 */
short GFrameAnimationFrame_RestartFrameAnimation( void *pSelf, unsigned short usID, unsigned long ulKeyFrame )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			return GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Restart( pFrameAnimation, ulKeyFrame );
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
	return FALSE;
}
#endif
/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	指定のIDを持つコントロール・図形のフレームアニメーションを取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:再生するコントロール・図形ID
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	指定のIDを持つコントロール・図形のフレームアニメーションを取得する。
 *
 */
GFrameAnimation* GFrameAnimationFrame_FindFrameAnimation( void *pSelf, unsigned short usID )
{
	GFrameAnimation *pFrameAnimation;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

/* 	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->gscBase.pFrameAnimation; */
	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetID( pFrameAnimation ) == usID ){
			return pFrameAnimation;
		}
		pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
	}
	return NULL;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationFrame_Create( void *pSelf, GBaseWindow *pParent )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GWGetGPanelVMT()->Create((GPanel*)pSelf, pParent ) == FALSE ){
		return FALSE;
	}

/* 	GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->StartAutoPlayFrameAnimation( pSelf ); */

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationFrame_DeleteAllChildren( void *pSelf )
{
	GFrameAnimation *pFrameAnimation,*pNext;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}

	GWGetGPanelVMT()->DeleteAllChildren( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCBaseWindow *pDeleteChild: ;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationFrame_DeleteChild( void * pSelf, GBaseWindow *pDeleteChild )
{
	unsigned short usID;
	GFrameAnimation *pFrameAnimation;
	unsigned char ucType,ucPlane;
	GBaseWindow *pPanel = NULL;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	
	pPanel = (GBaseWindow*)GWGetVmt( GWindow_VMT, pDeleteChild )->GetPanel( pDeleteChild );
	usID = GWGetVmt( GBaseWindow_VMT, pPanel )->GetType( pPanel );
	pFrameAnimation = GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->FindFrameAnimation( pSelf, usID );
	if( NULL != pFrameAnimation ){
		GWGetVmt( GFrameAnimationFrame_VMT, pSelf )->RemoveFrameAnimation( pSelf, pFrameAnimation );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetMemorySpace( pFrameAnimation, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Delete( pFrameAnimation );
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
	}

	GWGetGPanelVMT()->DeleteChild( pSelf, pDeleteChild );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationFrame_Timer(  void * pSelf, unsigned short usTimerID )
{
/* 	GFrameAnimation *pFrameAnimation; */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#if 0
	switch( usTimerID ){
		case GSCREEN_FA_TIMER_ID:
			pFrameAnimation = ((GFrameAnimationFrame*)pSelf)->pFrameAnimation;
			while( pFrameAnimation != NULL ){
				if( GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetStatus( pFrameAnimation ) == GFA_STATUS_RUN ){
					GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->Next( pFrameAnimation );
				}
				pFrameAnimation = GWGetVmt( GFrameAnimation_VMT, pFrameAnimation )->GetNextFrameAnimation( pFrameAnimation );
			}
			break;
	}
#endif
	GWGetGPanelVMT()->Timer( pSelf, usTimerID );
}
