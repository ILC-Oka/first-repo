#include <stdlib.h>
#include <string.h>
#include <gframe.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GFrame用関数テーブル
 *
 *	<description>	:	GFrameおよびその親クラスで定義している関数
 *						テーブル構造体である。GFrameおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GFrame_VMT vmt=
{
	/* GPanel	>> */
	/* GBaseWindow	>> */
	GFrame_MessageProcedure,
	GFrame_CallBackMessageProcedure,
	GFrame_GetType,
	GFrame_GetID,
	GFrame_GetXPosition,
	GFrame_GetYPosition,
	GFrame_GetPosition,
	GFrame_GetWidth,
	GFrame_GetHeight,
	GFrame_GetSize,
	GFrame_SetBounds,
	GFrame_GetBounds,
	GFrame_CalcClientRect,
	GFrame_GetClientRect,
	GFrame_ClientToScreen,
	GFrame_GetStyle,
	GFrame_SetVisibleStatus,
	GFrame_GetVisibleStatus,
	GFrame_SetEnableStatus,
	GFrame_GetEnableStatus,
	GFrame_SetConsumableStatus,
	GFrame_GetConsumableStatus,
	GFrame_SetCaptionStatus,
	GFrame_GetCaptionStatus,
	GFrame_SetFocusStatus,
	GFrame_GetFocusStatus,
	GFrame_SetStyleStatus,
	GFrame_GetStyleStatus,
	GFrame_SetParent,
	GFrame_GetParent,
	GFrame_SetFocusInformation,
	GFrame_GetFocusInformation,
	GFrame_Create,
	GFrame_Delete,
	GFrame_ImportProperty,
	GFrame_ExportProperty,
	GFrame_Paint,
	GFrame_OnDraw,
	GFrame_OnNcDraw,
	GFrame_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GFrame_MouseMove,
	GFrame_OnMouseMove,
	GFrame_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GFrame_LButtonPress,
	GFrame_OnLButtonPress,
	GFrame_OnNcLButtonPress,
	GFrame_LButtonRelease,
	GFrame_OnLButtonRelease,
	GFrame_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GFrame_RButtonPress,
	GFrame_OnRButtonPress,
	GFrame_OnNcRButtonPress,
	GFrame_RButtonRelease,
	GFrame_OnRButtonRelease,
	GFrame_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrame_KeyPress,
	GFrame_KeyRelease,
	GFrame_SetFocus,
	GFrame_KillFocus,
	GFrame_Timer,
	GFrame_User,
	GFrame_Char,
	GFrame_Close,
	GFrame_DeleteChild,
	GFrame_SetMemorySpace,
	GFrame_GetMemorySpace,
	GFrame_SetDrawForceStatus,
	GFrame_GetDrawForceStatus,
	GFrame_SetRedrawStatus,
	GFrame_GetRedrawStatus,
	GFrame_ClearDrawStatus,
	GFrame_AddDirtyRect,
	GFrame_SetPrevTimerObject,
	GFrame_GetPrevTimerObject,
	GFrame_SetNextTimerObject,
	GFrame_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GFrame_AddDirtyRectLayer,
	GFrame_SetDrawForceStatusLayer,
	GFrame_GetDrawForceStatusLayer,
	GFrame_SetRedrawStatusLayer,
	GFrame_GetRedrawStatusLayer,
	GFrame_SetLayerID,
	GFrame_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GFrame_HoldImageData,
	GFrame_GetImageData,
	GFrame_CleanImageData,
	GFrame_Active,
	GFrame_OnActive,
	GFrame_SetActiveStatus,
	GFrame_GetActiveStatus,

	GFrame_OnCreate,
	GFrame_PreDelete,
	GFrame_PreKeyPress,
	GFrame_PreKeyRelease,
	GFrame_OnUser,
	GFrame_PrePress,
	GFrame_PreRelease,
	GFrame_PrePaint,
	GFrame_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GFrame_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GFrame_OnUpdateDB,	/* GUIデータベース対応 */
	GFrame_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GFrame_SetBackGroundDesign,
	GFrame_GetBackGroundDesign,
	GFrame_CreateChildren,
	GFrame_AddChild,
	GFrame_DeleteAllChildren,
	GFrame_GetChild,
	GFrame_GetChildList,
	GFrame_DrawChildren,
	GFrame_DrawBackGround,
	GFrame_SetActiveChild,
	GFrame_GetActiveChild,
	GFrame_EndModal,
	GFrame_AddBlinkControl,
	GFrame_RemoveBlinkControl,
	GFrame_AddScrollControl,
	GFrame_RemoveScrollControl,
	GFrame_SetPictureData,
	GFrame_GetPictureData,
	GFrame_GetPositionChild,
	GFrame_SetNoResponseBaseArea,
	GFrame_GetNoResponseBaseArea,
	GFrame_SetReleaseType,
	GFrame_GetReleaseType,
	GFrame_GetChildAt,
	/* GPanel	<< */
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GFrame関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GFrameオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GFrame_VMT *GWGetGFrameVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GFrameオブジェクトのメモリを確保し、初期化を実施する。
 */
GFrame* GWNewGFrame( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GFrame *pNewObject;

/* 	pNewObject = (GFrame*)malloc(sizeof(GFrame)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GFrame*)GMMemoryAlloc( ucType, ucPlane, sizeof(GFrame));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GFrame) );
	GWInitGFrame( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GFrame* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GFrameオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGFrame( GFrame* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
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
GClassMP( GFrame )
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
GClassCBMP( GFrame )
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
long GFrame_OnMouseMove( void * pSelf, unsigned long ulStatus, GPoint gptPoint )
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
long GFrame_OnLButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint )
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
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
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
		/*  2004.08.05 mod by ILC GEN2ALL-40 >> */
		GWGetVmt( GBaseWindow_VMT, pChild )->AddRefreshRect( pChild, NULL, GW_REFRESH_BGERASE );
		/*  2004.08.05 mod by ILC GEN2ALL-40 << */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) ); 

			/* プレス処理 */
			GWGetVmt( GBaseWindow_VMT, pChild)->LButtonPress( pChild, ulStatus, gptChild );

			/* フォーカス設定 */
			((GPanel*)pSelf)->pActiveChild = pChild;
			if( GWGetVmt( GBaseWindow_VMT, pChild)->GetFocusStatus( pChild ) == 0 ){
				GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
			}
			/* 左マウスプレスオブジェクト */
			((GPanel*)pSelf)->pOnLBPChild = pChild;
			return TRUE;
		}else{
			break;
		}
	}

	return FALSE;
}
#ifdef _ENABLE_RBUTTON_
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
long GFrame_OnRButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint )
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
			GWGetVmt( GBaseWindow_VMT, pChild)->RButtonPress( pChild, ulStatus, gptChild );

			/* 左マウスプレスオブジェクト */
			((GPanel*)pSelf)->pOnRBPChild = pChild;
			return TRUE;
		}else{
			break;
		}
	}

	return FALSE;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

void GFrame_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GFrame_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GFrame_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GFrame_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GWGetVmt( GFrame_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GFrame_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, fErase );
	}
}

