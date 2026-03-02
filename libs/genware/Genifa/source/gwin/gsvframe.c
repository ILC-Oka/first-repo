#include <stdlib.h>
#include <string.h>
#include <gsvframe.h>
#include <gscreen.h>
#include <gprivate.h>

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#define _MULTI_DIRTY_RECT_
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

/*
 *	<summary>		:	GSVFrame用関数テーブル
 *
 *	<description>	:	GSVFrameおよびその親クラスで定義している関数
 *						テーブル構造体である。GSVFrameおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSVFrame_VMT vmt=
{
	/* GFrame	>> */
	/* GPanel	>> */
	/* GBaseWindow	>> */
	GSVFrame_MessageProcedure,
	GSVFrame_CallBackMessageProcedure,
	GSVFrame_GetType,
	GSVFrame_GetID,
	GSVFrame_GetXPosition,
	GSVFrame_GetYPosition,
	GSVFrame_GetPosition,
	GSVFrame_GetWidth,
	GSVFrame_GetHeight,
	GSVFrame_GetSize,
	GSVFrame_SetBounds,
	GSVFrame_GetBounds,
	GSVFrame_CalcClientRect,
	GSVFrame_GetClientRect,
	GSVFrame_ClientToScreen,
	GSVFrame_GetStyle,
	GSVFrame_SetVisibleStatus,
	GSVFrame_GetVisibleStatus,
	GSVFrame_SetEnableStatus,
	GSVFrame_GetEnableStatus,
	GSVFrame_SetConsumableStatus,
	GSVFrame_GetConsumableStatus,
	GSVFrame_SetCaptionStatus,
	GSVFrame_GetCaptionStatus,
	GSVFrame_SetFocusStatus,
	GSVFrame_GetFocusStatus,
	GSVFrame_SetStyleStatus,
	GSVFrame_GetStyleStatus,
	GSVFrame_SetParent,
	GSVFrame_GetParent,
	GSVFrame_SetFocusInformation,
	GSVFrame_GetFocusInformation,
	GSVFrame_Create,
	GSVFrame_Delete,
	GSVFrame_ImportProperty,
	GSVFrame_ExportProperty,
	GSVFrame_Paint,
	GSVFrame_OnDraw,
	GSVFrame_OnNcDraw,
	GSVFrame_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSVFrame_MouseMove,
	GSVFrame_OnMouseMove,
	GSVFrame_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSVFrame_LButtonPress,
	GSVFrame_OnLButtonPress,
	GSVFrame_OnNcLButtonPress,
	GSVFrame_LButtonRelease,
	GSVFrame_OnLButtonRelease,
	GSVFrame_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSVFrame_RButtonPress,
	GSVFrame_OnRButtonPress,
	GSVFrame_OnNcRButtonPress,
	GSVFrame_RButtonRelease,
	GSVFrame_OnRButtonRelease,
	GSVFrame_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSVFrame_KeyPress,
	GSVFrame_KeyRelease,
	GSVFrame_SetFocus,
	GSVFrame_KillFocus,
	GSVFrame_Timer,
	GSVFrame_User,
	GSVFrame_Char,
	GSVFrame_Close,
	GSVFrame_DeleteChild,
	GSVFrame_SetMemorySpace,
	GSVFrame_GetMemorySpace,
	GSVFrame_SetDrawForceStatus,
	GSVFrame_GetDrawForceStatus,
	GSVFrame_SetRedrawStatus,
	GSVFrame_GetRedrawStatus,
	GSVFrame_ClearDrawStatus,
	GSVFrame_AddDirtyRect,
	GSVFrame_SetPrevTimerObject,
	GSVFrame_GetPrevTimerObject,
	GSVFrame_SetNextTimerObject,
	GSVFrame_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSVFrame_AddDirtyRectLayer,
	GSVFrame_SetDrawForceStatusLayer,
	GSVFrame_GetDrawForceStatusLayer,
	GSVFrame_SetRedrawStatusLayer,
	GSVFrame_GetRedrawStatusLayer,
	GSVFrame_SetLayerID,
	GSVFrame_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSVFrame_HoldImageData,
	GSVFrame_GetImageData,
	GSVFrame_CleanImageData,
	GSVFrame_Active,
	GSVFrame_OnActive,
	GSVFrame_SetActiveStatus,
	GSVFrame_GetActiveStatus,

	GSVFrame_OnCreate,
	GSVFrame_PreDelete,
	GSVFrame_PreKeyPress,
	GSVFrame_PreKeyRelease,
	GSVFrame_OnUser,
	GSVFrame_PrePress,
	GSVFrame_PreRelease,
	GSVFrame_PrePaint,
	GSVFrame_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSVFrame_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSVFrame_OnUpdateDB,	/* GUIデータベース対応 */
	GSVFrame_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSVFrame_SetBackGroundDesign,
	GSVFrame_GetBackGroundDesign,
	GSVFrame_CreateChildren,
	GSVFrame_AddChild,
	GSVFrame_DeleteAllChildren,
	GSVFrame_GetChild,
	GSVFrame_GetChildList,
	GSVFrame_DrawChildren,
	GSVFrame_DrawBackGround,
	GSVFrame_SetActiveChild,
	GSVFrame_GetActiveChild,
	GSVFrame_EndModal,
	GSVFrame_AddBlinkControl,
	GSVFrame_RemoveBlinkControl,
	GSVFrame_AddScrollControl,
	GSVFrame_RemoveScrollControl,
	GSVFrame_SetPictureData,
	GSVFrame_GetPictureData,
	GSVFrame_GetPositionChild,
	GSVFrame_SetNoResponseBaseArea,
	GSVFrame_GetNoResponseBaseArea,
	GSVFrame_SetReleaseType,
	GSVFrame_GetReleaseType,
	GSVFrame_GetChildAt,
	/* GPanel	<< */
	/* GFrame	<< */

	GSVFrame_ShowPanel,
	GSVFrame_SetViewPosition,
	GSVFrame_GetViewPosition,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSVFrame関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSVFrameオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSVFrame_VMT *GWGetGSVFrameVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<Explanation>	:	GSVFrameオブジェクトのメモリを確保し、初期化を実施する。
 */
GSVFrame* GWNewGSVFrame( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSVFrame *pNewObject;

/* 	pNewObject = (GSVFrame*)malloc(sizeof(GSVFrame)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSVFrame*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSVFrame));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSVFrame) );
	GWInitGSVFrame( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSVFrame* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GSVFrameオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSVFrame( GSVFrame* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGFrame( (GFrame*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GSVFRAME;
	pSelf->lPanel = -1;
	pSelf->lTotalPanel = 0;
	pSelf->pShowChild = NULL;
	pSelf->nViewX = 0;
	pSelf->nViewY = 0;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						ビューフレームではGM_SHOWPANELに対応している。
 *						
 */
GClassMP( GSVFrame )
	GDef_GM_SHOWPANEL( GSVFrame)
GInheritMP( GFrame )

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
 *						ビューフレームでは無処理である。
 *						
 */
GClassCBMP( GSVFrame )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void* pSelf;			:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GSVFrameオブジェクトの生成処理では、子オブジェクトの生成
 *						初期ページ表示を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSVFrame_Create( void *pSelf, GBaseWindow *pParent )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pParent == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return FALSE; */
/* 	} */
/* #endif */

	if( GWGetGFrameVMT()->Create( (GFrame*)pSelf, pParent ) == FALSE )
		return FALSE;

	GWGetVmt( GSVFrame_VMT, pSelf)->ShowPanel( pSelf, 0 );
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの追加
 *
 *	<parameter>		:	(i)void* pSelf;		:オブジェクト
 *						(i)GBaseWindow *pChild;	:追加する子オブジェクト
 *
 *	<return>		:	FALSE	:追加失敗
 *						TRUE	:追加成功
 *
 *	<description>	:	pChildで指定する子オブジェクトをビューフレームが
 *						管理する子オブジェクトリストへ追加する。
 *						登録するとき子オブジェクトを非表示にする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSVFrame_AddChild( void *pSelf, GBaseWindow *pChild )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pChild )->SetVisibleStatus( pChild, FALSE );
	
	if( GWGetGFrameVMT()->AddChild( (GFrame*)pSelf, pChild ) == FALSE ){
		return FALSE;
	}
	((GSVFrame*)pSelf)->lTotalPanel++;
	return TRUE;
}

/*
 *	<summary>		:	表示切替処理
 *
 *	<parameter>		:	(i)void* pSelf;			:オブジェクト
 *						(i)long lPage;	:表示するページ番号
 *
 *	<return>		:	FALSE	:切替失敗
 *						TRUE	:切替成功
 *
 *	<description>	:	フレーム表示するパネルを切り替える。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<hostory>		:	作成/改定日	担当者	改定内容
 *					-------------------------------------------------------
 *					’02.07.27	曽田	新規作成
 *
 *					’07.06.21	恵美	非表示状態のビューフレーム切換え後、
 *										ビューフレームの背後のコントロールへ
 *										入力出来なくなる不具合修正
 */
short GSVFrame_ShowPanel( void *pSelf,long lPage )
{
	GBaseWindowList *pChildList;
	GBaseWindow* pChild;
	void *pvItem;
	long lCount = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GSVFrame*)pSelf)->lPanel != -1 && lPage == ((GSVFrame*)pSelf)->lPanel )
		return TRUE;

	if( lPage < 0 || lPage > ((GSVFrame*)pSelf)->lTotalPanel ){
		GWGetVmt( GSVFrame_VMT, pSelf)->SetVisibleStatus( pSelf, FALSE );
		GWGetVmt( GSVFrame_VMT, pSelf)->SetEnableStatus( pSelf, FALSE );
		GWGetVmt( GSVFrame_VMT, pSelf)->SetConsumableStatus( pSelf, FALSE );
		((GSVFrame*)pSelf)->pShowChild = NULL;
		((GSVFrame*)pSelf)->lPanel = -1;
		return FALSE;
	}

	/* <2004.10.15> 指定されたパネル番号を退避>> */
	((GSVFrame*)pSelf)->lPanel = lPage;
	/* <2004.10.15> 指定されたパネル番号を退避<< */

	pChildList = GWGetVmt( GSVFrame_VMT,pSelf )->GetChildList( pSelf );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindFirstItemGBaseWindowList( pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( pChildList, pvItem, &pChild )) != NULL ){
		if( lCount == lPage ){
			GWGetVmt( GBaseWindow_VMT,pChild )->SetVisibleStatus( pChild, TRUE );
			((GSVFrame*)pSelf)->pShowChild = pChild;
			((GPanel*)pSelf)->pActiveChild = pChild;
			if( GWGetVmt( GSVFrame_VMT,pSelf )->GetFocusStatus( pSelf ) == TRUE ){
				GWGetVmt( GScreen_VMT,GWGetScreen() )->ChangeFocus( GWGetScreen(), ((GPanel*)pSelf)->pActiveChild );
			}
			GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pActiveChild )->SetActiveStatus( ((GPanel*)pSelf)->pActiveChild, 0 );
		}else{
			GWGetVmt( GBaseWindow_VMT,pChild )->SetVisibleStatus( pChild, FALSE );
		}
		lCount++;
	}

	if( GWGetVmt( GSVFrame_VMT,pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		GWGetVmt( GSVFrame_VMT,pSelf )->SetVisibleStatus( pSelf, TRUE );
		GWGetVmt( GSVFrame_VMT,pSelf )->SetEnableStatus( pSelf, TRUE );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GWDC *pDC;	:描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSVFrame_DrawChildren( void *pSelf, GWDC *pDC )
{
	GRect grBounds,grOldClip;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GSVFrame*)pSelf)->pShowChild == NULL ) return;

	if( GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetVisibleStatus( ((GSVFrame*)pSelf)->pShowChild ) == FALSE ) return;

#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
		if( GWGetVmt( GPanel_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
			if( GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->GetDrawForceStatusLayer( ((GSVFrame*)pSelf)->pShowChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE &&
					GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->GetRedrawStatusLayer( ((GSVFrame*)pSelf)->pShowChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
				return;
			}
		}else{
			GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->SetDrawForceStatusLayer( ((GSVFrame*)pSelf)->pShowChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GWGetVmt( GPanel_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE ) == FALSE ){
			if( GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetStyleStatus( ((GSVFrame*)pSelf)->pShowChild, GW_STYLE_DRAWFORCE ) == FALSE &&
					GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetStyleStatus( ((GSVFrame*)pSelf)->pShowChild, GW_STYLE_REDRAW ) == FALSE ){
				return;
			}
		}else{
			GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->SetStyleStatus( ((GSVFrame*)pSelf)->pShowChild, GW_STYLE_DRAWFORCE, TRUE );
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetBounds( ((GSVFrame*)pSelf)->pShowChild, &grBounds );
	if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grBounds,&grOldClip ) == TRUE ){


		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)-GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetXPosition( ((GSVFrame*)pSelf)->pShowChild ), (short)-GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->GetYPosition( ((GSVFrame*)pSelf)->pShowChild ) );
		GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->Paint( ((GSVFrame*)pSelf)->pShowChild, pDC );
		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild )->GetXPosition( ((GSVFrame*)pSelf)->pShowChild ), GWGetVmt( GBaseWindow_VMT, ((GSVFrame*)pSelf)->pShowChild)->GetYPosition( ((GSVFrame*)pSelf)->pShowChild ) );
		/* クリップを元に戻す */
		GWGetVmt( GWDC_VMT, pDC)->SetClipRect( pDC, &grOldClip );
	}
}
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GSVFrameオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GSVFrame_MouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GPoint gptChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
	
	GSVFrame_GetViewPosition(pSelf, &gptChild);

	gptPoint.nX += gptChild.nX;
	gptPoint.nY += gptChild.nY;

	return GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->MouseMove( ((GSVFrame*)pSelf)->pShowChild, ulStatus, gptPoint );
}
#endif /* _ENABLE_MOUSEMOVE_ */
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GSVFrameオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GSVFrame_OnLButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GSVFrame*)pSelf)->pShowChild == NULL ){
		return FALSE;
	}

	GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetBounds( ((GSVFrame*)pSelf)->pShowChild , &grChild );
	if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
		return FALSE;
	}

	if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetEnableStatus( ((GSVFrame*)pSelf)->pShowChild ) == TRUE ){
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, (short)(-GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetXPosition(((GSVFrame*)pSelf)->pShowChild)), (short)(-GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetYPosition(((GSVFrame*)pSelf)->pShowChild)) ); 

		if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild)->PrePress( ((GSVFrame*)pSelf)->pShowChild, ulStatus, gptChild, &lReturnValue ) == TRUE ){
		if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->LButtonPress( ((GSVFrame*)pSelf)->pShowChild, ulStatus, gptChild ) == TRUE ){
			((GPanel*)pSelf)->pOnLBPChild = ((GSVFrame*)pSelf)->pShowChild;
			((GPanel*)pSelf)->pActiveChild = ((GSVFrame*)pSelf)->pShowChild;
			return TRUE;
		}
		}else{
			if( lReturnValue == TRUE ){
				/* 子オブジェクトがイベントを受付 */
				/* 左マウスプレスオブジェクトとして管理 */
				((GPanel*)pSelf)->pOnLBPChild = ((GSVFrame*)pSelf)->pShowChild;
				((GPanel*)pSelf)->pActiveChild = ((GSVFrame*)pSelf)->pShowChild;
				GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), ((GSVFrame*)pSelf)->pShowChild );
				return TRUE;
			}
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
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GSVFrameオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GSVFrame_OnRButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	if( ((GSVFrame*)pSelf)->pShowChild == NULL ){
		return FALSE;
	}

	GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetBounds( ((GSVFrame*)pSelf)->pShowChild , &grChild );
	if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
		return FALSE;
	}

	if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetEnableStatus( ((GSVFrame*)pSelf)->pShowChild ) == TRUE ){
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, (short)(-GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetXPosition(((GSVFrame*)pSelf)->pShowChild)), (short)(-GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->GetYPosition(((GSVFrame*)pSelf)->pShowChild)) ); 

		if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild)->PrePress( ((GSVFrame*)pSelf)->pShowChild, ulStatus, gptChild, &lReturnValue ) == TRUE ){
		if( GWGetVmt( GBaseWindow_VMT,((GSVFrame*)pSelf)->pShowChild )->RButtonPress( ((GSVFrame*)pSelf)->pShowChild, ulStatus, gptChild ) == TRUE ){
			((GPanel*)pSelf)->pOnRBPChild = ((GSVFrame*)pSelf)->pShowChild;
			return TRUE;
		}
		}else{
			if( lReturnValue == TRUE ){
				/* 子オブジェクトがイベントを受付 */
				/* 左マウスプレスオブジェクトとして管理 */
				((GPanel*)pSelf)->pOnRBPChild = ((GSVFrame*)pSelf)->pShowChild;
				return TRUE;
			}
		}
	}
	return FALSE;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/* 表示原点移動 >> */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置設定
 *
 *	<parameter>		:	(i)void* pSelf:			:オブジェクト
 *						(i)GPoint *pPosition;	:表示原点位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	ビューフレームの表示原点位置を設定する。
 */
void GSVFrame_SetViewPosition( void* pSelf, GPoint *pPosition )
{
	void *pvItem;
	GRect grBounds;
	GBaseWindow* pChild;
	GBaseWindowList *pChildList;

#ifdef CHECK_PARAMETER
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/*  X座標の設定 */
	if( pPosition->nX < 0 ){
		((GSVFrame*)pSelf)->nViewX = 0;	
	}else if( pPosition->nX > ( 32767 - ((GBaseWindow*)pSelf)->nWidth + 1 )  ){
		((GSVFrame*)pSelf)->nViewX = (short)(32767 - ((GBaseWindow*)pSelf)->nWidth + 1);
	}else{
	((GSVFrame*)pSelf)->nViewX = pPosition->nX;
	}

	/*  Y座標の設定 */
	if( pPosition->nY < 0 ){
		((GSVFrame*)pSelf)->nViewY = 0;	
	}else if( pPosition->nY > ( 32767 - ((GBaseWindow*)pSelf)->nHeight + 1 )  ){
		((GSVFrame*)pSelf)->nViewY = (short)(32767 - ((GBaseWindow*)pSelf)->nHeight + 1);
	}else{
	((GSVFrame*)pSelf)->nViewY = pPosition->nY;
	}

	pChildList = GWGetVmt( GSVFrame_VMT,pSelf )->GetChildList( pSelf );

	GRSetRect( &grBounds, (short)-((GSVFrame*)pSelf)->nViewX, (short)-((GSVFrame*)pSelf)->nViewY, (short)(((GBaseWindow*)pSelf)->nWidth - 1), (short)(((GBaseWindow*)pSelf)->nHeight - 1) );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindFirstItemGBaseWindowList( pChildList )) == NULL )
		return;

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild )->SetBounds( pChild, &grBounds );
	}

	GWGetVmt( GSVFrame_VMT,pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置取得
 *
 *	<parameter>		:	(i)void* pSelf:			:オブジェクト
 *						(o)GPoint *pPosition;	:表示原点位置を格納する変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ビューフレームの表示原点位置を取得する。
 */
void GSVFrame_GetViewPosition( void* pSelf, GPoint *pPosition )
{
#ifdef CHECK_PARAMETER
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pPosition->nX = ((GSVFrame*)pSelf)->nViewX;
	pPosition->nY = ((GSVFrame*)pSelf)->nViewY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSVFrame_AddDirtyRect(	 void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grClient;
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	if( pRefreshRect != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grClient );
		if( GRInceptRect( &grClient, pRefreshRect, &grRefresh ) == FALSE ){
			return;
		}
	}

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GWGetVmt( GPanel_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefresh, &grRefresh, fErase );
    }else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefresh, pRefreshRect, fErase );
    }
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grClient );
		GRInceptRect( &grClient, pRefreshRect, &grRefresh );
	}
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, fErase );
	}
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSVFrame_AddDirtyRectLayer(	void *pSelf, unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grClient;
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	if( pRefreshRect != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grClient );
		if( GRInceptRect( &grClient, pRefreshRect, &grRefresh ) == FALSE ){
			return;
		}
	}

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GWGetVmt( GPanel_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
    }else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
    }
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grClient );
		GRInceptRect( &grClient, pRefreshRect, &grRefresh );
	}
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRectLayer( pParent, usLayerID, &grRefresh, fErase );
	}
}
#endif /* _DISABLE_GLAYER_ */
/* 表示原点移動 << */

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト表示後処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示処理後に呼び出される関数。
 *						初回表示後の呼び出しか確認し、初回表示時には
 *						OnActiveを呼出す。
 */
void GSVFrame_Active( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGFrameVMT()->Active( pSelf );

	if( ((GPanel*)pSelf)->pActiveChild ){
		GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pActiveChild )->Active( ((GPanel*)pSelf)->pActiveChild );
	}
}
