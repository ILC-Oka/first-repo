#include <stdlib.h>
#include <string.h>
#include "gframeanimationscreen.h"
#include "gwin.h"
#include "gbasiccontrol.h"
#include "gbutton.h"
#include "glabel.h"
#include "glist.h"
#include "gpicture.h"
#include "gtextbox.h"
#include "gcheckbox.h"
#include "gradiobutton.h"
#include "gprogressbar.h"
#include "gsline.h"
#include "gslines.h"
#include "gsarc.h"
#include "gsrect.h"
#include "gsrrect.h"
#include "gsoval.h"
#include "gspoly.h"
#include "gspie.h"
#include "gwindow.h"
#include "gevent.h"
#include "geffectmove.h"
#include "gframeanimation.h"
#include <gprivate.h>

static const GFrameAnimationScreen_VMT vmt=
{
	/* GScreen	>> */
	/* GBaseWindow	>> */
	GFrameAnimationScreen_MessageProcedure,
	GFrameAnimationScreen_CallBackMessageProcedure,
	GFrameAnimationScreen_GetType,
	GFrameAnimationScreen_GetID,
	GFrameAnimationScreen_GetXPosition,
	GFrameAnimationScreen_GetYPosition,
	GFrameAnimationScreen_GetPosition,
	GFrameAnimationScreen_GetWidth,
	GFrameAnimationScreen_GetHeight,
	GFrameAnimationScreen_GetSize,
	GFrameAnimationScreen_SetBounds,
	GFrameAnimationScreen_GetBounds,
	GFrameAnimationScreen_CalcClientRect,
	GFrameAnimationScreen_GetClientRect,
	GFrameAnimationScreen_ClientToScreen,
	GFrameAnimationScreen_GetStyle,
	GFrameAnimationScreen_SetVisibleStatus,
	GFrameAnimationScreen_GetVisibleStatus,
	GFrameAnimationScreen_SetEnableStatus,
	GFrameAnimationScreen_GetEnableStatus,
	GFrameAnimationScreen_SetConsumableStatus,
	GFrameAnimationScreen_GetConsumableStatus,
	GFrameAnimationScreen_SetCaptionStatus,
	GFrameAnimationScreen_GetCaptionStatus,
	GFrameAnimationScreen_SetFocusStatus,
	GFrameAnimationScreen_GetFocusStatus,
	GFrameAnimationScreen_SetStyleStatus,
	GFrameAnimationScreen_GetStyleStatus,
	GFrameAnimationScreen_SetParent,
	GFrameAnimationScreen_GetParent,
	GFrameAnimationScreen_SetFocusInformation,
	GFrameAnimationScreen_GetFocusInformation,
	GFrameAnimationScreen_Create,
	GFrameAnimationScreen_Delete,
	GFrameAnimationScreen_ImportProperty,
	GFrameAnimationScreen_ExportProperty,
	GFrameAnimationScreen_Paint,
	GFrameAnimationScreen_OnDraw,
	GFrameAnimationScreen_OnNcDraw,
	GFrameAnimationScreen_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GFrameAnimationScreen_MouseMove,
	GFrameAnimationScreen_OnMouseMove,
	GFrameAnimationScreen_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GFrameAnimationScreen_LButtonPress,
	GFrameAnimationScreen_OnLButtonPress,
	GFrameAnimationScreen_OnNcLButtonPress,
	GFrameAnimationScreen_LButtonRelease,
	GFrameAnimationScreen_OnLButtonRelease,
	GFrameAnimationScreen_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GFrameAnimationScreen_RButtonPress,
	GFrameAnimationScreen_OnRButtonPress,
	GFrameAnimationScreen_OnNcRButtonPress,
	GFrameAnimationScreen_RButtonRelease,
	GFrameAnimationScreen_OnRButtonRelease,
	GFrameAnimationScreen_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrameAnimationScreen_KeyPress,
	GFrameAnimationScreen_KeyRelease,
	GFrameAnimationScreen_SetFocus,
	GFrameAnimationScreen_KillFocus,
	GFrameAnimationScreen_Timer,
	GFrameAnimationScreen_User,
	GFrameAnimationScreen_Char,
	GFrameAnimationScreen_Close,
	GFrameAnimationScreen_DeleteChild,
	GFrameAnimationScreen_SetMemorySpace,
	GFrameAnimationScreen_GetMemorySpace,
	GFrameAnimationScreen_SetDrawForceStatus,
	GFrameAnimationScreen_GetDrawForceStatus,
	GFrameAnimationScreen_SetRedrawStatus,
	GFrameAnimationScreen_GetRedrawStatus,
	GFrameAnimationScreen_ClearDrawStatus,
	GFrameAnimationScreen_AddDirtyRect,
	GFrameAnimationScreen_SetPrevTimerObject,
	GFrameAnimationScreen_GetPrevTimerObject,
	GFrameAnimationScreen_SetNextTimerObject,
	GFrameAnimationScreen_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GFrameAnimationScreen_AddDirtyRectLayer,
	GFrameAnimationScreen_SetDrawForceStatusLayer,
	GFrameAnimationScreen_GetDrawForceStatusLayer,
	GFrameAnimationScreen_SetRedrawStatusLayer,
	GFrameAnimationScreen_GetRedrawStatusLayer,
	GFrameAnimationScreen_SetLayerID,
	GFrameAnimationScreen_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GFrameAnimationScreen_HoldImageData,
	GFrameAnimationScreen_GetImageData,
	GFrameAnimationScreen_CleanImageData,
	GFrameAnimationScreen_Active,
	GFrameAnimationScreen_OnActive,
	GFrameAnimationScreen_SetActiveStatus,
	GFrameAnimationScreen_GetActiveStatus,

	GFrameAnimationScreen_OnCreate,
	GFrameAnimationScreen_PreDelete,
	GFrameAnimationScreen_PreKeyPress,
	GFrameAnimationScreen_PreKeyRelease,
	GFrameAnimationScreen_OnUser,
	GFrameAnimationScreen_PrePress,
	GFrameAnimationScreen_PreRelease,
	GFrameAnimationScreen_PrePaint,
	GFrameAnimationScreen_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GFrameAnimationScreen_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GFrameAnimationScreen_OnUpdateDB,	/* GUIデータベース対応 */
	GFrameAnimationScreen_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GFrameAnimationScreen_CreateInstance,
	GFrameAnimationScreen_ShowPanel,
	GFrameAnimationScreen_CreateGWindow,
	GFrameAnimationScreen_DispatchMessage,
	GFrameAnimationScreen_AttachPanel,
	GFrameAnimationScreen_GetPanel,
#ifndef _DISABLE_POINTING_DEVICE_
	GFrameAnimationScreen_LButtonPressPanel,
#ifdef _ENABLE_RBUTTON_
	GFrameAnimationScreen_RButtonPressPanel,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrameAnimationScreen_DrawPanel,
	GFrameAnimationScreen_DrawBackGround,
	GFrameAnimationScreen_ChangeFocus,
	GFrameAnimationScreen_GetFocus,
	GFrameAnimationScreen_DrawFrame,
#ifndef _DISABLE_POINTING_DEVICE_
	GFrameAnimationScreen_LButtonPressFrame,
#ifdef _ENABLE_RBUTTON_
	GFrameAnimationScreen_RButtonPressFrame,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GFrameAnimationScreen_AddWindow,
	GFrameAnimationScreen_GetFrame,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GFrameAnimationScreen_MouseMoveFrame,
	GFrameAnimationScreen_MouseMovePanel,
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	GFrameAnimationScreen_SetBackGroundDesign,
	GFrameAnimationScreen_GetBackGroundDesign,
	GFrameAnimationScreen_SetSystemFontID,
	GFrameAnimationScreen_GetSystemFontID,
	GFrameAnimationScreen_SetSystemBorderID,
	GFrameAnimationScreen_GetSystemBorderID,
	GFrameAnimationScreen_SetSystemForeColor,
	GFrameAnimationScreen_GetSystemForeColor,
	GFrameAnimationScreen_SetSystemBackColor,
	GFrameAnimationScreen_GetSystemBackColor,
	GFrameAnimationScreen_SetSystemActiveColor,
	GFrameAnimationScreen_GetSystemActiveColor,
	GFrameAnimationScreen_SetSystemInactiveColor,
	GFrameAnimationScreen_GetSystemInactiveColor,
	GFrameAnimationScreen_GetWDC,
	GFrameAnimationScreen_ModalGWindow,
	GFrameAnimationScreen_SetPanelPlane,
	GFrameAnimationScreen_GetPanelPlane,
	GFrameAnimationScreen_SetWindowPlane,
	GFrameAnimationScreen_GetWindowPlane,
	GFrameAnimationScreen_SetSystemStatus,
	GFrameAnimationScreen_GetSystemStatus,
	GFrameAnimationScreen_SetExitStatus,
	GFrameAnimationScreen_GetExitStatus,

	GFrameAnimationScreen_LoadGWindow,	
	GFrameAnimationScreen_DoModal,	
	GFrameAnimationScreen_OnDrawWindow,
	GFrameAnimationScreen_SetPaletteStatus,
	GFrameAnimationScreen_GetPaletteStatus,
	GFrameAnimationScreen_SetSystemPaletteID,
	GFrameAnimationScreen_GetSystemPaletteID,
	GFrameAnimationScreen_SetPaletteColors,
	GFrameAnimationScreen_GetPaletteColors,
	GFrameAnimationScreen_SetSystemPalette,
	GFrameAnimationScreen_AddTimerObject,
	GFrameAnimationScreen_RemoveTimerObject,
	GFrameAnimationScreen_SetEventSearchStatus,
	GFrameAnimationScreen_GetEventSearchStatus,
#ifndef	_DISABLE_GLAYER_
	GFrameAnimationScreen_SetLayerStatus,
	GFrameAnimationScreen_GetLayerStatus,
#endif /* _DISABLE_GLAYER_ */
	GFrameAnimationScreen_CheckTransparentWindow,
	GFrameAnimationScreen_AddBaseTimerControl,
	GFrameAnimationScreen_RemoveBaseTimerControl,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GFrameAnimationScreen_GetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	GFrameAnimationScreen_SetBaseOutput,
	GFrameAnimationScreen_SetUniqueOutput,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	GFrameAnimationScreen_OnRequestUpdataDB,
	GFrameAnimationScreen_GetBaseTimerInterval,
	GFrameAnimationScreen_SetReleaseType,
	GFrameAnimationScreen_GetReleaseType,
	GFrameAnimationScreen_SetLButtonPressObject,
	GFrameAnimationScreen_GetLButtonPressObject,
	GFrameAnimationScreen_SetPrevLButtonPressObject,
	GFrameAnimationScreen_GetPrevLButtonPressObject,
	GFrameAnimationScreen_GetKeyPressObject,
	GFrameAnimationScreen_ChangeKeyPressObject,
	GFrameAnimationScreen_GetDBChgMgr,
	/* GScreen	<< */

	GFrameAnimationScreen_CreateFrameAnimationInstance,
	GFrameAnimationScreen_SetFPS,
	GFrameAnimationScreen_GetFPS,
	GFrameAnimationScreen_SetPriority,
	GFrameAnimationScreen_GetPriority,
};

const GFrameAnimationScreen_VMT *GWGetGFrameAnimationScreenVMT( void )
{
	return &vmt;
}
/*
 *	<summary>		:	オブジェクト生成。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<Explanation>	:	GFrameAnimationScreenオブジェクトのメモリを確保し、初期化を実施する。
 */
GFrameAnimationScreen* GWNewGFrameAnimationScreen( void )
{
	GFrameAnimationScreen *pNewObject;

	pNewObject = (GFrameAnimationScreen*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GFrameAnimationScreen));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GFrameAnimationScreen) );
	GWInitGFrameAnimationScreen( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GFrameAnimationScreen* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GFrameAnimationScreenオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGFrameAnimationScreen( GFrameAnimationScreen* pSelf )
{
	/* フレームの初期化 */
	static const GFrameProperty gfFrame=
{
	{
		{
			GFRAME,
			1,
#if		(_USE_MULTI_COORDINATE_ == 0)
			0,
			0,
			0,
			0,
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
			NULL,
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
			7,
			NULL,
#ifndef _DISABLE_GLAYER_
			0
#endif/*_DISABLE_GLAYER_*/
		},
		{
			NO_DRAW,
			NO_DRAW_COLOR,
			NO_DRAW_COLOR
		}
	}
};

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* GScreen初期化 */
	GWInitGScreen( (GScreen*)pSelf );

	/* フレームアニメーション用初期化 */
	GWInitGFrameAnimationFrame( &((GFrameAnimationScreen*)pSelf)->gfafFrame );
	GWGetVmt( GFrame_VMT, &((GFrameAnimationScreen*)pSelf)->gfafFrame )->ImportProperty( &((GFrameAnimationScreen*)pSelf)->gfafFrame, (GBaseWindowProperty*)&gfFrame );
	GWGetVmt( GFrame_VMT, &((GFrameAnimationScreen*)pSelf)->gfafFrame )->Create( &((GFrameAnimationScreen*)pSelf)->gfafFrame, (GBaseWindow*)pSelf );

	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;
	return TRUE;
}

GClassMP( GFrameAnimationScreen )
	GDef_GM_LBUTTONPRESS( GFrameAnimationScreen )
GInheritMP( GScreen )

GClassCreateFrameAnimationInstance( GFrameAnimationScreen )
GEndClassCreateFrameAnimationInstance()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGScreenオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationScreen_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport )
{
	GFrameAnimationScreenProperty *pProperty;
	GRect grFrame;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GWGetGScreenVMT()->ImportProperty( (GBaseWindow*)pSelf, pImport ) == FALSE )
		return FALSE;

	/*  Frameの大きさ設定 */
	GRSetRect( &grFrame, 0, 0, (short)(((GBaseWindow*)pSelf)->nWidth - 1), (short)(((GBaseWindow*)pSelf)->nHeight - 1) );
	GWGetVmt( GFrame_VMT, GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf ) )->SetBounds( GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf ), &grFrame );

	/* GScreenPropertyにキャスト */
	pProperty = (GFrameAnimationScreenProperty*)pImport;

	GWGetVmt( GFrameAnimationScreen_VMT, pSelf)->SetFPS( pSelf, pProperty->ucFPS );
	

	return TRUE;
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
 *						GScreenオブジェクトの生成処理では、描画ハンドルと
 *						描画コンテキストを生成する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationScreen_Create( void *pSelf, GBaseWindow *pParent )
{

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetVramHandle == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION);
		GDSetGlobalError (GERROR_BAD_GPI_FUNCTION);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GWGetGScreenVMT()->Create((GBaseWindow*)pSelf, pParent ) == FALSE )
		return FALSE;

	/*  現在時刻取得 */
	GEGetSystemTime( &((GFrameAnimationScreen*)pSelf)->stPrevUpdateTime );

	/* フレームアニメーション動作情報を初期化 */
	((GFrameAnimationScreen*)pSelf)->ulFrameAnimationNum = 0;

	/* 仮想VRAMハンドル作成 */
	((GFrameAnimationScreen*)pSelf)->hVVram = GPIGetVramHandle( ((GFrameAnimationScreen*)pSelf)->hVDraw, MEMORY_SCREEN );
	if( ((GFrameAnimationScreen*)pSelf)->hVVram ){
		/*  仮想VRAM用描画ハンドル作成 */
		((GFrameAnimationScreen*)pSelf)->hVDraw
			= GDOpenDrawHandle(	GWGetVmt(GFrameAnimationScreen_VMT, pSelf)->GetID(pSelf),	/*  スクリーンID */
								DEFAULT_SCREEN,												/*  VRAMタイプ */
								NULL);														/*  パラメータ */
		if( ((GFrameAnimationScreen*)pSelf)->hVDraw == NULL ){
			return FALSE;
		}

		/* 仮想VRAM用描画コンテキスト取得 */
		((GFrameAnimationScreen*)pSelf)->pVDC = GWNewGWDC( ((GFrameAnimationScreen*)pSelf)->hVDraw );
		if( ((GFrameAnimationScreen*)pSelf)->pVDC == NULL ){
			return FALSE;
		}

		/* 親クラスのカラーモードを反映	*/
		GDSetColorMode(((GFrameAnimationScreen*)pSelf)->hVDraw, GDGetColorMode(((GScreen*)pSelf)->hDraw));

		GDSetVram(((GFrameAnimationScreen*)pSelf)->hVDraw, MEMORY_SCREEN, ((GFrameAnimationScreen*)pSelf)->hVVram);
	}

	/* 仮想VRAMハンドル作成 */
	((GFrameAnimationScreen*)pSelf)->hVWVram = GPIGetVramHandle( ((GFrameAnimationScreen*)pSelf)->hVDraw, MEMORY_SCREEN_WINDOW );
	if( ((GFrameAnimationScreen*)pSelf)->hVWVram ){
		/*  仮想VRAM用描画ハンドル作成 */
		((GFrameAnimationScreen*)pSelf)->hVWDraw
			= GDOpenDrawHandle(	GWGetVmt(GFrameAnimationScreen_VMT, pSelf)->GetID(pSelf),	/*  スクリーンID */
								DEFAULT_SCREEN,												/*  VRAMタイプ */
								NULL);														/*  パラメータ */
		if( ((GFrameAnimationScreen*)pSelf)->hVWDraw == NULL ){
			return FALSE;
		}

		/* 仮想VRAM用描画コンテキスト取得 */
		((GFrameAnimationScreen*)pSelf)->pVWDC = GWNewGWDC( ((GFrameAnimationScreen*)pSelf)->hVWDraw );
		if( ((GFrameAnimationScreen*)pSelf)->pVWDC == NULL ){
			return FALSE;
		}

		/* 親クラスのカラーモードを反映	*/
		GDSetColorMode(((GFrameAnimationScreen*)pSelf)->hVWDraw, GDGetColorMode(((GScreen*)pSelf)->hDraw));

		GDSetVram(((GFrameAnimationScreen*)pSelf)->hVWDraw, MEMORY_SCREEN, ((GFrameAnimationScreen*)pSelf)->hVWVram);
	}


	return TRUE;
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
void GFrameAnimationScreen_Timer( void *pSelf, unsigned short usTimerID )
{
	GBaseWindow *pObject;
	GSystemTime pNowTime;
	long lDiffTime;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			/*  現在時刻取得 */
			GEGetSystemTime( &pNowTime );

			lDiffTime = GECompareSystemTime( &((GFrameAnimationScreen*)pSelf)->stPrevUpdateTime, &pNowTime );

			/* アニメーション処理 */
			if( ((GFrameAnimationScreen*)pSelf)->ulFrameAnimationNum > 0 ) {

				if( ((GFrameAnimationScreen*)pSelf)->lFrameAnimationInterval <= lDiffTime ) {
	
					if( ((GFrameAnimationScreen*)pSelf)->ucPriority == GFA_PRIORITY_FRAME ) {
						/* 全コマ描画する */
						pObject = ((GScreen*)pSelf)->pTimerObject;
						while( pObject != NULL ){
							GWGetVmt( GBaseWindow_VMT, pObject)->Timer( pObject, GSCREEN_FA_TIMER_ID );
							pObject = GWGetVmt( GBaseWindow_VMT, pObject)->GetNextTimerObject(pObject);
						}
					} else {
						/* 更新間隔にあわせコマとびする */
						for( lDiffTime = GECompareSystemTime( &((GFrameAnimationScreen*)pSelf)->stPrevUpdateTime, &pNowTime ); 
														((GFrameAnimationScreen*)pSelf)->lFrameAnimationInterval <= lDiffTime;
															lDiffTime -= ((GFrameAnimationScreen*)pSelf)->lFrameAnimationInterval){
							pObject = ((GScreen*)pSelf)->pTimerObject;
							while( pObject != NULL ){
								GWGetVmt( GBaseWindow_VMT, pObject)->Timer( pObject, GSCREEN_FA_TIMER_ID );
								pObject = GWGetVmt( GBaseWindow_VMT, pObject)->GetNextTimerObject(pObject);
							}
						}
					}
					((GFrameAnimationScreen*)pSelf)->stPrevUpdateTime = pNowTime;
				}
			}

			break;
	}

	GWGetGScreenVMT()->Timer( pSelf, usTimerID );
}

/*
 *	<summary>		:	左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						クライアント領域に対する左マウスボタンプレス処理が
 *						呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationScreen_LButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->OnLButtonPress( pSelf, ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationScreen_LButtonPressFrame( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GFrameAnimationFrame *pFrame;
	GBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( ((GScreen*)pSelf)->pModal != NULL ){
		pModal = ((GScreen*)pSelf)->pModal;
		GWGetVmt( GBaseWindow_VMT, pModal )->GetBounds( pModal, &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( GWGetVmt( GBaseWindow_VMT, pModal )->GetEnableStatus( pModal ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetXPosition(pModal), (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetYPosition( pModal ) );

				lRet = GWGetVmt( GBaseWindow_VMT, pModal )->LButtonPress( pModal, ulStatus, gptChild );
				if( lRet == TRUE ){
					((GScreen*)pSelf)->pOnLBPPanel = (GPanel*)pModal;
					if( GWGetVmt( GBaseWindow_VMT, pModal )->GetFocusStatus( pModal ) == FALSE ){
						GWGetVmt( GScreen_VMT, pSelf)->ChangeFocus( pSelf,pModal );
					}
				}
			}
		}
		return TRUE;
	}

	pFrame = (GFrameAnimationFrame*)GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf );
	if( pFrame != NULL ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame, &grFrame );
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( GWGetVmt( GFrame_VMT, pFrame)->GetEnableStatus( pFrame ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

				lRet = GWGetVmt( GFrame_VMT, pFrame)->LButtonPress( pFrame, ulStatus, gptChild );

				if( lRet == TRUE )
					((GScreen*)pSelf)->pOnLBPPanel = (GPanel*)pFrame;

				return lRet;
			}
		}
		if( GWGetVmt( GFrame_VMT, pFrame)->GetConsumableStatus( pFrame ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GFrameAnimationScreenオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理
 *						関連付けされたGFrameオブジェクトに対する処理
 *						を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GFrameAnimationScreen_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* フレームに対する処理 */
	if( GWGetVmt( GFrameAnimationScreen_VMT, pSelf)->LButtonPressFrame( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( GWGetVmt( GFrameAnimationScreen_VMT, pSelf)->LButtonPressPanel( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレーム取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクリーンが管理するフレームへのポインタ
 *
 *	<description>	:	スクリーンが管理しているフレームのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GFrame *GFrameAnimationScreen_GetFrame( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif

	return (GFrame*)&((GFrameAnimationScreen*)pSelf)->gfafFrame;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GFrameAnimationScreenオブジェクトに関連付けしているGPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationScreen_DrawFrame( void *pSelf, GWDC *pDC )
{
	GFrame *pFrame;
	GRect grBounds;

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

	pFrame = GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf );
	if( pFrame != NULL &&  GWGetVmt( GFrame_VMT, pFrame)->GetVisibleStatus( pFrame ) == TRUE ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame,&grBounds );
		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

		GWGetVmt( GFrame_VMT, pFrame )->Paint( pFrame, pDC );

		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWindow *pWindow;	:追加するウィンドウオブジェクト
 *
 *	<return>		:	FALSE:追加失敗
 *						TRUE:追加成功
 *
 *	<description>	:	スクリーン上のフレームにウィンドウを追加する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimationScreen_AddWindow( void *pSelf, GWindow *pWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	GWGetVmt( GFrame_VMT, GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf ) )->AddChild( GWGetVmt( GFrameAnimationScreen_VMT, pSelf )->GetFrame( pSelf ), (GBaseWindow*)pWindow );

/* 	GWGetVmt( GFrameAnimationFrame_VMT, &((GFrameAnimationScreen*)pSelf)->gfafFrame )->StartAutoPlayFrameAnimation( &((GFrameAnimationScreen*)pSelf)->gfafFrame ); */
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	1秒当たりのフレームアニメーション更新フレーム枚数設定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucFPS;	:FPS
 *
 *	<return>		:	なし
 *
 *	<description>	:	1秒当たりのフレームアニメーション更新フレーム枚数の設定を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationScreen_SetFPS( void *pSelf, unsigned char ucFPS )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return; */
	}
#endif
	((GFrameAnimationScreen*)pSelf)->ucFPS = ucFPS;
	((GFrameAnimationScreen*)pSelf)->lFrameAnimationInterval = 1000/ucFPS;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	1秒当たりのフレームアニメーション更新フレーム枚数取得処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	1秒当たりのフレームアニメーション更新フレーム枚数
 *
 *	<description>	:	1秒当たりのフレームアニメーション更新フレーム枚数の取得を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GFrameAnimationScreen_GetFPS( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE; */
	}
#endif
	return ((GFrameAnimationScreen*)pSelf)->ucFPS;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション処理優先度設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucPriority;	:優先度識別
 *
 *	<return>		:	なし
 *
 *	<description>	:	アニメーション処理をコマ数優先とするか時間優先とするかの設定を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimationScreen_SetPriority( void *pSelf, unsigned char ucPriority )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	((GFrameAnimationScreen*)pSelf)->ucPriority = ucPriority;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション処理優先度取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	処理優先度識別
 *
 *	<description>	:	アニメーション処理をコマ数優先とするか時間優先とするかの取得を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GFrameAnimationScreen_GetPriority( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GFrameAnimationScreen*)pSelf)->ucPriority;
}

