#include <stdlib.h>
#include <string.h>
#include <gbutton.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GButton用関数テーブル
 *
 *	<description>	:	GButtonおよびその親クラスで定義している関数
 *						テーブル構造体である。GButtonおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GButton_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GButton_MessageProcedure,
	GButton_CallBackMessageProcedure,
	GButton_GetType,
	GButton_GetID,
	GButton_GetXPosition,
	GButton_GetYPosition,
	GButton_GetPosition,
	GButton_GetWidth,
	GButton_GetHeight,
	GButton_GetSize,
	GButton_SetBounds,
	GButton_GetBounds,
	GButton_CalcClientRect,
	GButton_GetClientRect,
	GButton_ClientToScreen,
	GButton_GetStyle,
	GButton_SetVisibleStatus,
	GButton_GetVisibleStatus,
	GButton_SetEnableStatus,
	GButton_GetEnableStatus,
	GButton_SetConsumableStatus,
	GButton_GetConsumableStatus,
	GButton_SetCaptionStatus,
	GButton_GetCaptionStatus,
	GButton_SetFocusStatus,
	GButton_GetFocusStatus,
	GButton_SetStyleStatus,
	GButton_GetStyleStatus,
	GButton_SetParent,
	GButton_GetParent,
	GButton_SetFocusInformation,
	GButton_GetFocusInformation,
	GButton_Create,
	GButton_Delete,
	GButton_ImportProperty,
	GButton_ExportProperty,
	GButton_Paint,
	GButton_OnDraw,
	GButton_OnNcDraw,
	GButton_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GButton_MouseMove,
	GButton_OnMouseMove,
	GButton_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GButton_LButtonPress,
	GButton_OnLButtonPress,
	GButton_OnNcLButtonPress,
	GButton_LButtonRelease,
	GButton_OnLButtonRelease,
	GButton_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GButton_RButtonPress,
	GButton_OnRButtonPress,
	GButton_OnNcRButtonPress,
	GButton_RButtonRelease,
	GButton_OnRButtonRelease,
	GButton_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GButton_KeyPress,
	GButton_KeyRelease,
	GButton_SetFocus,
	GButton_KillFocus,
	GButton_Timer,
	GButton_User,
	GButton_Char,
	GButton_Close,
	GButton_DeleteChild,
	GButton_SetMemorySpace,
	GButton_GetMemorySpace,
	GBaseWindow_SetDrawForceStatus,
	GButton_GetDrawForceStatus,
	GButton_SetRedrawStatus,
	GButton_GetRedrawStatus,
	GButton_ClearDrawStatus,
	GButton_AddDirtyRect,
	GButton_SetPrevTimerObject,
	GButton_GetPrevTimerObject,
	GButton_SetNextTimerObject,
	GButton_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GButton_AddDirtyRectLayer,
	GButton_SetDrawForceStatusLayer,
	GButton_GetDrawForceStatusLayer,
	GButton_SetRedrawStatusLayer,
	GButton_GetRedrawStatusLayer,
	GButton_SetLayerID,
	GButton_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GButton_HoldImageData,
	GButton_GetImageData,
	GButton_CleanImageData,
	GButton_Active,
	GButton_OnActive,
	GButton_SetActiveStatus,
	GButton_GetActiveStatus,

	GButton_OnCreate,
	GButton_PreDelete,
	GButton_PreKeyPress,
	GButton_PreKeyRelease,
	GButton_OnUser,
	GButton_PrePress,
	GButton_PreRelease,
	GButton_PrePaint,
	GButton_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GButton_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GButton_OnUpdateDB,	/* GUIデータベース対応 */
	GButton_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GButton_CallBackMessage,
	GButton_SetPrevBlinkControl,
	GButton_GetPrevBlinkControl,
	GButton_SetNextBlinkControl,
	GButton_GetNextBlinkControl,
	GButton_SetBlinkStatus,
	GButton_GetBlinkStatus,
	GButton_SetBlinkEnableStatus,
	GButton_GetBlinkEnableStatus,
	GButton_StartCaptionBlink,
	GButton_StopCaptionBlink,
	GButton_SetBlinkType,
	GButton_GetBlinkType,
	GButton_SetPrevScrollControl,
	GButton_GetPrevScrollControl,
	GButton_SetNextScrollControl,
	GButton_GetNextScrollControl,
	GButton_StartCaptionScroll,
	GButton_StopCaptionScroll,
	GButton_PauseCaptionScroll,
	GButton_RestartCaptionScroll,
	GButton_SetCaptionScrollStatus,
	GButton_GetCaptionScrollStatus,
	GButton_IsCaptionOutOfBounds,
	GButton_SetCaptionScrollDelayTime,
	GButton_GetCaptionScrollDelayTime,
	GButton_SetCaptionScrollRefreshTime,
	GButton_GetCaptionScrollRefreshTime,
	GButton_SetCaptionScrollMovementValue,
	GButton_GetCaptionScrollMovementValue,
	GButton_SetCaptionScrollStartPosition,
	GButton_GetCaptionScrollStartPosition,
	GButton_SetCaptionScrollPosition,
	GButton_GetCaptionScrollPosition,
	GButton_IsCaptionScrollFinish,
	GButton_SetCaptionScrollEnable,
	GButton_GetCaptionScrollEnable,
	GButton_UpdateScroll,
	GButton_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GButton_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GButtonメソッド */
	GButton_SetAction,
	GButton_GetAction,
	GButton_SetDisplay,
	GButton_GetDisplay,
#ifndef __GDELETE_PROP_BORDER__
	GButton_SetBorderID,
	GButton_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GButton_SetOnDesign,
	GButton_GetOnDesign,
	GButton_SetOffDesign,
	GButton_GetOffDesign,
#ifndef __GDELETE_PROP_FOCUS__
	GButton_SetFocusDesign,
	GButton_GetFocusDesign,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GButton_SetDisableDesign,
	GButton_GetDisableDesign,
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_CAPTION__
	GButton_SetFontID,
	GButton_GetFontID,
	GButton_SetStringID,
	GButton_GetStringID,
	GButton_SetCaption,
	GButton_GetCaption,
#endif/* __GDELETE_PROP_CAPTION__ */
	GButton_SetStatus,
	GButton_GetStatus,
	GButton_CheckBorder,
	GButton_CheckStyle,
#ifndef __GDELETE_PROP_FOCUS__
	GButton_SetFocusEffect,
	GButton_GetFocusEffect,
#endif/* __GDELETE_PROP_FOCUS__ */
	GButton_CheckBGEraseStatus,
	GButton_SetOmitMode,
	GButton_ConfirmBackDrawing,
	GButton_SetPictureData,
	GButton_CheckStylePicture,
	GButton_SetPressIntervalEnable,
	GButton_GetPressIntervalEnable,
	GButton_SetPressIntervalTime,
	GButton_GetPressIntervalTime,
	GButton_SetNoResponseArea,
	GButton_GetNoResponseArea,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GButton関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GButtonオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GButton_VMT *GWGetGButtonVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GButtonオブジェクトのメモリを確保し、初期化を実施する。
 */
GButton* GWNewGButton( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GButton *pNewObject;

/* 	pNewObject = (GButton*)malloc(sizeof(GButton)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GButton*)GMMemoryAlloc( ucType, ucPlane, sizeof(GButton));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GButton) );

	GWInitGButton( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GButton* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GButtonオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGButton( GButton*  pSelf )
{
	int i;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGControl( (GControl*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GBUTTON;

	pSelf->ucAction		= GBTN_ACT_NOACTION;
	pSelf->ucDisplay	= GBTN_DISP_RECT;
	pSelf->ucStatus		= GBTN_STATE_OFF;
#ifndef __GDELETE_PROP_BORDER__
	pSelf->usBorderID	= 0;
#endif/* __GDELETE_PROP_BORDER__ */
#ifndef __GDELETE_PROP_CAPTION__
	pSelf->usFontID		= 0;
	pSelf->usStringID	= 0;
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_CAPTION__
	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));
#endif/* __GDELETE_PROP_CAPTION__ */
	GDMZeroClear( &pSelf->gdOffDesign, sizeof(GDesign) );
	GDMZeroClear( &pSelf->gdOnDesign, sizeof(GDesign) );
#ifndef __GDELETE_PROP_FOCUS__
	GDMZeroClear( &pSelf->gdFocusDesign, sizeof(GDesign) );
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GDMZeroClear( &pSelf->gdDisableDesign, sizeof(GDesign) );
#endif/* __GDELETE_PROP_ENABLE__ */

	pSelf->ucStatus		= GBTN_STATE_OFF;

	pSelf->ucOmitMode	= GBTN_MODE_NOMAL;

	pSelf->ucPressIntervalEnable = FALSE;
	pSelf->ulPressIntervalTime = 0;
	for( i = 0; i < GBTN_MAX_PICTUREDATA; i++ ){
		pSelf->pPictureData[i] = NULL;
	}
	pSelf->usNoResponseUp = 0;
	pSelf->usNoResponseDown = 0;
	pSelf->usNoResponseLeft = 0;
	pSelf->usNoResponseRight = 0;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						ボタンコントロールではGM_SETSTATEに対応する。
 *	
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GButton )
	GDef_GM_SETSTATUS( GButton )
GInheritMP( GControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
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
 *						GButtonでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GButton )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン動作設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned char ucAction;	:ボタン動作
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンの動作を設定する。
 *						ucActionは以下の値のいずれかを設定する。
 *							GBTN_ACT_NOACTION:	動作なし
 *							GBTN_ACT_MOMENTARY:	モーメンタリ動作
 *							GBTN_ACT_ALTERNATE:	オルタネート動作
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetAction( void * pSelf, unsigned char ucAction )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GButton*)pSelf)->ucAction = ucAction;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン動作取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	GBTN_ACT_NOACTION:	動作なし
 *						GBTN_ACT_MOMENTARY:	モーメンタリ動作
 *						GBTN_ACT_ALTERNATE:	オルタネート動作
 *						上記以外: 不正な動作設定
 *
 *	<description>	:	ボタンの動作設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GButton_GetAction( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->ucAction;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン表示設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned char ucDisplay;	:ボタン表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンの表示を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GBTN_DISP_RECT:		矩形表示
 *							GBTN_DISP_OVAL:		丸形表示
 *							GBTN_DISP_IMAGE:	画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetDisplay( void * pSelf, unsigned char ucDisplay )
{
	short nBackDrawing = GW_REFRESH_BGERASE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->ucDisplay == ucDisplay ){
		return;
	}
#endif

	/* 表示設定 */
	((GButton*)pSelf)->ucDisplay = ucDisplay;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}
	
	if( ucDisplay == GBTN_DISP_OVAL ){
		/* 表示状態が円形に変化した場合は背面描画を必ず行う */
		nBackDrawing = GW_REFRESH_BGERASE;
	}else{
		/* 表示状態が円形以外に変化した場合は背面描画を確認する */
		nBackDrawing 
			= GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf );
	}
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, nBackDrawing );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン表示取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	GBTN_DISP_RECT:		矩形表示
 *						GBTN_DISP_OVAL:		丸形表示
 *						GBTN_DISP_IMAGE:	画像表示
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	ボタンの表示設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GButton_GetDisplay( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->ucDisplay;
}

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetBorderID( void * pSelf, unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GButton*)pSelf)->usBorderID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}
	
	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GButton_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ON状態デザイン設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ON状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetOnDesign( void * pSelf, GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GButton*)pSelf)->gdOnDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GButton*)pSelf)->gdOnDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GButton*)pSelf)->gdOnDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GButton*)pSelf)->gdOnDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GButton*)pSelf)->gdOnDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GButton*)pSelf)->gdOnDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}
	
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &((GButton*)pSelf)->gdOnDesign 
		!= GWGetVmt( GButton_VMT, pSelf )->CheckStyle( pSelf ) ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ON状態デザイン取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	ON状態時のデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GButton_GetOnDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GButton*)pSelf)->gdOnDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	OFF状態デザイン設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	OFF状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetOffDesign( void * pSelf, GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GButton*)pSelf)->gdOffDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GButton*)pSelf)->gdOffDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GButton*)pSelf)->gdOffDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GButton*)pSelf)->gdOffDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GButton*)pSelf)->gdOffDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GButton*)pSelf)->gdOffDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &((GButton*)pSelf)->gdOffDesign 
		!= GWGetVmt( GButton_VMT, pSelf )->CheckStyle( pSelf ) ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	OFF状態デザイン取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	OFF状態時のデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GButton_GetOffDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GButton*)pSelf)->gdOffDesign;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	FOCUS状態デザイン設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	FOCUS状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetFocusDesign( void * pSelf, GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GButton*)pSelf)->gdFocusDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GButton*)pSelf)->gdFocusDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GButton*)pSelf)->gdFocusDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GButton*)pSelf)->gdFocusDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GButton*)pSelf)->gdFocusDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

#ifndef __GDELETE_PROP_FOCUS__
	((GButton*)pSelf)->gdFocusDesign = *pDesign;
#endif/* __GDELETE_PROP_FOCUS__ */

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

#ifndef __GDELETE_PROP_FOCUS__
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &((GButton*)pSelf)->gdFocusDesign 
		!= GWGetVmt( GButton_VMT, pSelf )->CheckStyle( pSelf ) ){
		return;
	}
#endif/* __GDELETE_PROP_FOCUS__ */

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	FOCUS状態デザイン取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	FOCUS状態時のデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GButton_GetFocusDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GButton*)pSelf)->gdFocusDesign;
}
#endif/* __GDELETE_PROP_FOCUS__ */

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Disable状態デザイン設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	Disable状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetDisableDesign( void * pSelf, GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GButton*)pSelf)->gdDisableDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GButton*)pSelf)->gdDisableDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GButton*)pSelf)->gdDisableDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GButton*)pSelf)->gdDisableDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GButton*)pSelf)->gdDisableDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GButton*)pSelf)->gdDisableDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &((GButton*)pSelf)->gdDisableDesign 
		!= GWGetVmt( GButton_VMT, pSelf )->CheckStyle( pSelf ) ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Disable状態デザイン取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	Disable状態時のデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GButton_GetDisableDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GButton*)pSelf)->gdDisableDesign;
}
#endif/* __GDELETE_PROP_ENABLE__ */

#ifndef __GDELETE_PROP_CAPTION__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetFontID( void * pSelf, unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GButton*)pSelf)->usFontID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GButton_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->usFontID;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション文字列リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID;	
 *										:キャプション文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション文字列のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetStringID( void * pSelf, unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->usStringID == usID ){
		return;
	}
#endif

	((GButton*)pSelf)->usStringID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション文字列リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	キャプション文字列リソースID
 *
 *	<description>	:	キャプション文字列のリソースIDを取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GButton_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GCaption *pCaption;	
 *										:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetCaption( void * pSelf, GCaption *pCaption  )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GButton*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GButton*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GButton*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GButton*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GButton*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GButton*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GButton*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GButton*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GButton*)pSelf)->gcCaption = *pCaption;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCaption *GButton_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GButton*)pSelf)->gcCaption;
}
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned char ucFocusEffect;	
 *													:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_NON:			効果なし
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetFocusEffect( void *pSelf, unsigned char ucFocusEffect )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif

	((GButton*)pSelf)->ucFocusEffect = ucFocusEffect;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_NON:			効果なし
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GButton_GetFocusEffect( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->ucFocusEffect;
}
#endif/* __GDELETE_PROP_FOCUS__ */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GButtonProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGButtonオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGButtonProperty*にキャストしている。
 *						引数にはGButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GButton_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GButtonProperty *pProperty;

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
	if( GWGetGControlVMT()->ImportProperty( (GControl*)pSelf, pImport )
																 == FALSE ){
		return FALSE;
	}

	/* GButtonPropertyにキャスト */
	pProperty = (GButtonProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	((GButton*)pSelf)->usStringID = pProperty->usStringID;
	((GButton*)pSelf)->usFontID = pProperty->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	((GButton*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 各種デザイン */
	memcpy( &((GButton*)pSelf)->gdOnDesign, &pProperty->gdOnDesign, sizeof(GDesign));
	memcpy( &((GButton*)pSelf)->gdOffDesign, &pProperty->gdOffDesign, sizeof(GDesign));
#ifndef __GDELETE_PROP_FOCUS__
	memcpy( &((GButton*)pSelf)->gdFocusDesign, &pProperty->gdFocusDesign, sizeof(GDesign));
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	memcpy( &((GButton*)pSelf)->gdDisableDesign, &pProperty->gdDisableDesign, sizeof(GDesign));
#endif/* __GDELETE_PROP_ENABLE__ */

	((GButton*)pSelf)->ucAction = pProperty->ucAction;
	((GButton*)pSelf)->ucDisplay = pProperty->ucDisplay;
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &((GButton*)pSelf)->gcCaption, &pProperty->gcCaption, 
												sizeof(GCaption) );
											/* キャプション情報 	*/
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	((GButton*)pSelf)->ucFocusEffect = pProperty->ucFocusEffect;
											/* フォーカス時効果		*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_SCROLL__
	((GControl*)pSelf)->gcsScroll.gcspProperty = pProperty->gcspProperty;
#endif/* __GDELETE_PROP_SCROLL__ */

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &((GControl*)pSelf)->gcbBlink,  &pProperty->gcbpProperty );

	if( GWGetVmt( GControl_VMT, pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
		if( pPanel != NULL ){
			GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, (GControl*)pSelf );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GButtonProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GButtonオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGButtonProperty*にキャストしている。
 *						引数にはGButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GButtonProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GWGetGControlVMT()->ExportProperty( (GControl*)pSelf, pExport );

	/* GButtonPropertyにキャスト */
	pProperty = (GButtonProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = ((GButton*)pSelf)->usStringID;
	pProperty->usFontID = ((GButton*)pSelf)->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GButton*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 各種デザイン */
	memcpy( &pProperty->gdOnDesign, &((GButton*)pSelf)->gdOnDesign, sizeof(GDesign));
	memcpy( &pProperty->gdOffDesign, &((GButton*)pSelf)->gdOffDesign, sizeof(GDesign));
#ifndef __GDELETE_PROP_FOCUS__
	memcpy( &pProperty->gdFocusDesign, &((GButton*)pSelf)->gdFocusDesign, sizeof(GDesign));
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	memcpy( &pProperty->gdDisableDesign, &((GButton*)pSelf)->gdDisableDesign, sizeof(GDesign));
#endif/* __GDELETE_PROP_ENABLE__ */

	pProperty->ucAction = ((GButton*)pSelf)->ucAction;
	pProperty->ucDisplay = ((GButton*)pSelf)->ucDisplay;
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &((GButton*)pSelf)->gcCaption, sizeof(GCaption) );

#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->ucFocusEffect = ((GButton*)pSelf)->ucFocusEffect;
#endif/* __GDELETE_PROP_FOCUS__ */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GButtonオブジェクトのクライアント領域の描画処理
 *						を行う。
 *						動作設定および状態が不正な設定の場合は非表示となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	short fBorder;
	GDesign *pStyle;
	HGFONT hFont;
	HGDRAW hDraw;
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 >> */
	short fDrawBG;
	GImage *pResImage;
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 << */
	GImage *pPictureData = NULL;
#if		GD_USE_IMAGE_FITTING
	short	fOldFit;
	GRect	grOldFitRect;
	GRect	grPhyInside;
#endif/*GD_USE_IMAGE_FITTING*/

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

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 状態確認 */
	fBorder = GWGetVmt( GButton_VMT, pSelf)->CheckBorder( pSelf );
	pStyle = GWGetVmt( GButton_VMT, pSelf)->CheckStyle(  pSelf );
	pPictureData = GWGetVmt( GButton_VMT, pSelf)->CheckStylePicture(  pSelf );

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠の描画 */
	switch( ((GButton*)pSelf)->ucDisplay ){
		case GBTN_DISP_OVAL:	/* 丸形の場合 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GButton*)pSelf)->usBorderID, fBorder );
#else /* _DISABLE_GLAYER_ */
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside, 1, 1,((GButton*)pSelf)->usBorderID, fBorder );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
			break;
		case GBTN_DISP_RECT:	/* 矩形の場合 */
		case GBTN_DISP_IMAGE:	/* イメージの場合 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
			GDDrawRectBorderResource( hDraw, &grClient, 
								&grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GButton*)pSelf)->usBorderID, fBorder );
#else /* _DISABLE_GLAYER_ */
			GDDrawRectBorderResource( hDraw, &grClient, 
								&grInside, 1, 1,((GButton*)pSelf)->usBorderID, fBorder );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
			break;
		default:
			grInside = grClient;
			break;
	}
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */


	/* 背景デザインがNO_DRAWならば背景描画しない	*/
	if( pStyle->gbBrush.nFillPattern != NO_DRAW ){

		fDrawBG = 1;
		if( ((GButton*)pSelf)->ucDisplay == GBTN_DISP_IMAGE ){

			pResImage = pPictureData;
			if( pResImage == NULL ){
				/* イメージリソースを設定する */
				pResImage = GRCLoadImage(pStyle->usImageID);
			}

			if( pResImage ){

#if		(GD_USE_IMAGE_TRANS == 0)
				/* ピクチャデータのイメージサイズとコントロールサイズを	*/
				/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
				/* でコントロール背景が隠れてしまうので、背景色での描画	*/
				/* は必要なしと判断する									*/
				short nWidth;
				short nHeight;
				nWidth = (short)(grInside.nXmax - grInside.nXmin + 1);
				nHeight = (short)(grInside.nYmax - grInside.nYmin + 1);

				if( (pResImage->pImage->nWidth >= nWidth) &&
					(pResImage->pImage->nHeight >= nHeight) ){
					/* イメージサイズが大きいため背景描画なし */
					fDrawBG = 0;
				}
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
			}
		}

		if( fDrawBG ){
			/* 中身表示 */
			GDSetPenColor( hDraw, NO_DRAW_COLOR );
			GDSetBrush( hDraw, &pStyle->gbBrush );
			switch( ((GButton*)pSelf)->ucDisplay ){
				case GBTN_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GBTN_DISP_RECT:	/* 矩形の場合 */
				case GBTN_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
		}
	}

	/* 画像文字列表示 */
	if( ((GButton*)pSelf)->ucDisplay == GBTN_DISP_IMAGE ){
#if		GD_USE_IMAGE_FITTING
		/* フィッティング属性を設定する		*/
		fOldFit = GDSetFitImage(hDraw, (short)((GWGetVmt(GButton_VMT, pSelf)->GetStyle(pSelf) & GW_STYLE_FIT_IMAGE)? TRUE: FALSE));
		grPhyInside = grInside;
		GRMapToScreenRect(hDraw, &grPhyInside);
		grOldFitRect = GDSetFitRect(hDraw, &grPhyInside);
#endif/*GD_USE_IMAGE_FITTING*/
		/* イメージ描画実行					*/
		if( pPictureData != NULL ){
			/* ピクチャデータがあるためピクチャデータを表示 */
			GDDrawImage( hDraw, pPictureData,
						grInside.nXmin, grInside.nYmin, 
						(short)(grInside.nXmax - grInside.nXmin + 1), 
						(short)(grInside.nYmax - grInside.nYmin + 1),
						0);
		}else{
			/* ピクチャデータがないため通常表示 */
			GDDrawImageResource( hDraw, pStyle->usImageID, 
						grInside.nXmin, grInside.nYmin, 
						(short)(grInside.nXmax - grInside.nXmin + 1), 
						(short)(grInside.nYmax - grInside.nYmin + 1));
		}
#if		GD_USE_IMAGE_FITTING
		/* フィッティング属性を旧値に復帰する	*/
		(void)GDSetFitImage(hDraw, fOldFit);
		(void)GDSetFitRect(hDraw, &grOldFitRect);
#endif/*GD_USE_IMAGE_FITTING*/
	}

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション文字列表示 */
	if( ((GButton*)pSelf)->ucDisplay == GBTN_DISP_OVAL 	
		|| ((GButton*)pSelf)->ucDisplay == GBTN_DISP_RECT 
		|| ((GButton*)pSelf)->ucDisplay == GBTN_DISP_IMAGE ){
#ifndef __GDELETE_PROP_BLINK__
		if( !( GWGetVmt( GButton_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
			GWGetVmt( GButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
			GWGetVmt( GButton_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
			if( GWGetVmt( GButton_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE 
					&& ((GButton*)pSelf)->usStringID != 0 ){
				hFont = GDSetSimpleFontResource( hDraw, ((GButton*)pSelf)->usFontID );
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if( GWGetVmt( GButton_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
												&((GButton*)pSelf)->gcCaption,GRCLoadString( ((GButton*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif/* __GDELETE_PROP_SCROLL__ */
					GDDrawCaptionStringResource( hDraw, &grInside, &((GButton*)pSelf)->gcCaption, ((GButton*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif/* __GDELETE_PROP_SCROLL__ */
				GFReleaseFont( hFont );
			}
#ifndef __GDELETE_PROP_BLINK__
		}
#endif/* __GDELETE_PROP_BLINK__ */
	}
#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GButton_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GButton_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
			hFont = GDSetSimpleFontResource( hDraw, ((GButton*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GButton*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GButton_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
										&gcCaption, GRCLoadString( ((GButton*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grInside, 
										&gcCaption, ((GButton*)pSelf)->usStringID ); /* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
		}else if( GWGetVmt( GButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			switch( ((GButton*)pSelf)->ucDisplay ){
				case GBTN_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GBTN_DISP_RECT:	/* 矩形の場合 */
				case GBTN_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */
#endif/* __GDELETE_PROP_CAPTION__ */

}
#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	CButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						GBTN_ACT_MOMENTARYはGBTN_STATE_ON状態にする。
 *						GBTN_ACT_ALTERNATEは
 *							GBTN_STATE_OFF->GBTN_STATE_OFFSELECT
 *						または、
 *							GBTN_STATE_ON->GBTN_STATE_ONSELECT
 *						となる。
 *						GBTN_ACT_NOACTIONまたは範囲外の設定は無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						以下の条件がそろった場合は、ボタン意匠を変更しない
 *						(SetStatus関数を呼び出さないようにする)
 *						・ボタンタイプ(ucAction)がモーメンタリ
 *						・ボタン意匠切換モード(ucOmitMode)が省略モード(GBTN_MODE_OMIT)
 *						・イベントキューにGM_LBUTTONRELESEイベントが素手に存在する。
 *						  (GECheckEventEntryを使用して確認する) 
 */
long GButton_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	switch(((GButton*)pSelf)->ucAction){
		case GBTN_ACT_MOMENTARY:
			{
				int isChangeStatus = TRUE;	/* 状態変更判定フラグ */
				if( ((GButton*)pSelf)->ucOmitMode == GBTN_MODE_OMIT ){
					if( GECheckEventEntry( GM_LBUTTONRELEASE ) ){
						/* 既にGM_LBUTTONRELEASEがキューに入っている場合は状態変更を行わない */
						isChangeStatus = FALSE;
					}
				}
				if( isChangeStatus == TRUE ) {
					GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ON );
				}
			}
			break;
		case GBTN_ACT_ALTERNATE:
			if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_OFF )
				GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFFSELECT );
			if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_ON )
				GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ONSELECT );
			break;
		case GBTN_ACT_NOACTION:
		default:
			/* 無処理 */
			break;
	}

	/* 周期コールバックイベント処理 */
	if( ((GButton*)pSelf)->ucPressIntervalEnable == TRUE ){
		GESetTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID, ((GButton*)pSelf)->ulPressIntervalTime );
		GButton_SetPressIntervalStatus( pSelf, TRUE );
	}

	/* カーソル移動時のリリース処理に対応できるようスクリーンに登録 */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->SetLButtonPressObject( GWGetScreen(), (GBaseWindow*)pSelf );

	/* Press状態をSetする */
	GButton_SetPressStatus( pSelf, TRUE );
	/* 標準の処理呼出 */
	GWGetGControlVMT()->OnLButtonPress( (GControl*)pSelf, ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	CButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *						カーソル座標がクライアント範囲内の場合
 *						モーメンタリ	->GBTN_STATE_OFF
 *						オルタネート
 *							GBTN_STATE_OFFSELECT->GBTN_STATE_ON
 *							GBTN_STATE_ONSELECT->GBTN_STATE_OFF
 *						となる。
 *						カーソル座標がクライアント範囲外の場合
 *						モーメンタリ	->GBTN_STATE_OFF
 *						オルタネート
 *							GBTN_STATE_OFFSELECT->GBTN_STATE_OFF
 *							GBTN_STATE_ONSELECT->GBTN_STATE_ON
 *						となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grClient;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GButton_VMT, pSelf)->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		GWGetVmt( GButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	}

	//if( GRPointInRect( &gptPoint, &grClient ) == FALSE ){
	if( GWGetVmt( GButton_VMT, pSelf)->IsMousePointInBounds( pSelf, gptPoint ) == FALSE ){
		/* リリース位置がクライアント領域外 */
		switch(((GButton*)pSelf)->ucAction){
			case GBTN_ACT_MOMENTARY:
				GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
				break;
			case GBTN_ACT_ALTERNATE:
				if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_OFFSELECT )
					GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
				else if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_ONSELECT )
					GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ON );
				break;
			/* リリース位置がクライアント領域外 */
			case GBTN_ACT_NOACTION:
			default:
				break;					/* 無処理 */
		}
	}else{
		/* リリース位置がクライアント領域内 */
		switch(((GButton*)pSelf)->ucAction){
			case GBTN_ACT_MOMENTARY:
				GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
				break;
			case GBTN_ACT_ALTERNATE:
				if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_OFFSELECT )
					GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ON );
				else if( GWGetVmt( GButton_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_ONSELECT )
					GWGetVmt( GButton_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
				break;
			case GBTN_ACT_NOACTION:
			default:
				break;	/* 無処理 */
		}
	}

	/* 周期コールバックイベント処理 */
	if( GButton_GetPressIntervalStatus( pSelf ) ){
		/* 動いているときReleaseが来たら止める*/
		GEKillTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID);
		GButton_SetPressIntervalStatus( pSelf, FALSE );
	}

	/* Press状態を終了する */
	GButton_SetPressStatus( pSelf, FALSE );
	/* 標準の処理呼出 */
	GWGetGControlVMT()->OnLButtonRelease( (GControl*)pSelf,ulStatus, gptPoint );
}
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucStatus;	:オブジェクトの状態設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	GButtonオブジェクトの状態を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						状態変更前の意匠情報gdBeforeDesignと
 *						状態変更後の意匠情報gdAfterDesignの内容を比較し、
 *						内容が不一致の時のみAddRefreshRectを呼び出すようにする。
 */
void GButton_SetStatus( void * pSelf, unsigned char ucStatus )
{
	/* ステータス設定前のボタン意匠	*/
	GDesign	gdBeforeDesign;	/* デザイン	*/
	GImage *pBeforeImage;	/* イメージ	*/
	short	sBeforeBorder;	/* 立体枠	*/
	/* ステータス設定後のボタン意匠	*/
	GDesign	gdAfterDesign;	/* デザイン	*/
	GImage *pAfterImage;	/* イメージ	*/
	short	sAfterBorder;	/* 立体枠	*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->ucStatus == ucStatus ){
		return;
	}
#endif

	/* ステータス変更前の意匠情報を保存	*/
	sBeforeBorder  =  GWGetVmt(GButton_VMT, pSelf)->CheckBorder(pSelf);
	gdBeforeDesign = *GWGetVmt(GButton_VMT, pSelf)->CheckStyle(pSelf);
	pBeforeImage   =  GWGetVmt(GButton_VMT, pSelf)->CheckStylePicture(pSelf);

	/* スタータス変更	*/
	((GButton*)pSelf)->ucStatus = ucStatus;

	/* ステータス変更後の意匠情報を保存	*/
	sAfterBorder   =  GWGetVmt(GButton_VMT, pSelf)->CheckBorder(pSelf);
	gdAfterDesign  = *GWGetVmt(GButton_VMT, pSelf)->CheckStyle(pSelf);
	pAfterImage    =  GWGetVmt(GButton_VMT, pSelf)->CheckStylePicture(pSelf);

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	/* ステータス変更前と後の意匠状態をチェック	*/
	if( pBeforeImage == NULL && pAfterImage == NULL ) {
		if((sBeforeBorder == sAfterBorder) &&			/* 立体枠	*/
			GDESIGNCMP(gdBeforeDesign, gdAfterDesign)) {/* デザイン	*/
			/* 描画内容が全て等しい場合は再描画せずに終了 */
			return;
		}
	}

	/* 再描画要求	*/
	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						
 *	<return>		:	オブジェクトの状態
 *
 *	<description>	:	GButtonオブジェクトの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GButton_GetStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GButton*)pSelf)->ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GButtonオブジェクトの枠状態を確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GButton_CheckBorder( void * pSelf )
{
	short fBorder = FALSE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 立体枠無しならばボタンの状態に関わらず凸で返す */
	if(((GButton*)pSelf)->usBorderID == 0) {
		return FALSE;
	}

	switch( ((GButton*)pSelf)->ucStatus ){
		case GBTN_STATE_OFF:		/* OFF状態 		*/
			fBorder = FALSE;		/* 凸状態  		*/
			break;
		case GBTN_STATE_ON:			/* ON状態		*/
		case GBTN_STATE_OFFSELECT:	/* OFF選択状態	*/
		case GBTN_STATE_ONSELECT:	/* ON選択状態	*/
			fBorder = TRUE;			/* 凹状態		*/
			break;
		default:					/* 該当なし		*/
			fBorder = FALSE;		/* 凸状態  		*/
			break;
	}

	/* 該当なしの場合はFALSEを返す */
	return fBorder;
}

/*
 *	<summary>		:	オブジェクトの状態デザイン確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						
 *	<return>		:	オブジェクトの状態デザインへのポインタ
 *
 *	<description>	:	GButtonオブジェクトの状態デザインを確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 *
 *	<histroy>		:	1.00			関数作成
 *						1.60('05.06.06)	K. Hara
 *							- 状態の優先度を変更
 *								修正前：Disable状態 > Focus状態 > ON状態 > OFF状態
 *								修正後：Disable状態 > ON状態 > Focus状態 > OFF状態
 *
 */
GDesign* GButton_CheckStyle( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態か確認 */
	if( GWGetVmt( GButton_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE ){
		return &((GButton*)pSelf)->gdDisableDesign;
	}
#endif/* __GDELETE_PROP_ENABLE__ */

	/* ON状態か確認 */
	if( ((GButton*)pSelf)->ucStatus == GBTN_STATE_ON 
		|| ((GButton*)pSelf)->ucStatus == GBTN_STATE_ONSELECT ){
		return &((GButton*)pSelf)->gdOnDesign;
	}

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態でフォーカス時効果でデザイン変更か確認 */
	if( GWGetVmt( GButton_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE
			&& GWGetVmt( GButton_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_CHG_COLOR ){
		return &((GButton*)pSelf)->gdFocusDesign;
	}
#endif/* __GDELETE_PROP_FOCUS__ */

	/* OFF状態(または不定) */
	return &((GButton*)pSelf)->gdOffDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:フォーカスあり/なしの状態
 *												FALSE:	フォーカスなし
 *												TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 */
void GButton_SetFocusStatus( void *pSelf, short fStatus )
{
#ifndef __GDELETE_PROP_FOCUS__
	GDesign gdBeforeDesign,gdAfterDesign;
	GImage *pBeforeImage,*pAfterImage;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetVmt( GButton_VMT, pSelf)->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	gdBeforeDesign = *GWGetVmt( GButton_VMT, pSelf)->CheckStyle( pSelf );
	pBeforeImage = GWGetVmt( GButton_VMT, pSelf)->CheckStylePicture(pSelf);
	GWGetVmt( GButton_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );
	gdAfterDesign = *GWGetVmt( GButton_VMT, pSelf)->CheckStyle( pSelf );
	pAfterImage = GWGetVmt( GButton_VMT, pSelf)->CheckStylePicture(pSelf);

	/*  2004.08.04 mod by ILC GEN2ALL-38 >> */
	/*  フォーカス時効果の確認 >> */
	if( GWGetVmt( GButton_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_NON ){
		/*  なしの場合、再描画をせずに終了 */
		return;
	}
	/*  2004.08.04 mod by ILC GEN2ALL-38 << */

	if( pBeforeImage == NULL && pAfterImage == NULL ){
		/* 描画内容のチェック */
		if( gdBeforeDesign.gbBrush.nFillPattern == gdAfterDesign.gbBrush.nFillPattern 
		 && gdBeforeDesign.gbBrush.gcForeColor == gdAfterDesign.gbBrush.gcForeColor
		 && gdBeforeDesign.gbBrush.gcBackColor == gdAfterDesign.gbBrush.gcBackColor
		 && gdBeforeDesign.usImageID == gdAfterDesign.usImageID ){
			/* 描画内容は全て等しい場合は再描画せずに終了 */
			return;
		}
	}

	GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GButton_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usBeforeID;	:変更前のリソースID
 *						(i)GDesign *pBefore;	:変更前のデザイン
 *						(i)unsigned short usAfterID;	:変更後のリソースID
 *						(i)GDesign *pAfter;		:変更後のデザイン
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	デザイン状態とIDの変化から背景の再描画状態を取得する。
 */
short GButton_CheckBGEraseStatus( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter )
{
	/*  2004.08.06 mod by ILC GEN2ALL-42 >> */
	/* if( GWGetVmt( GButton_VMT, pSelf)->GetDisplay( pSelf ) == GBTN_DISP_IMAGE ){ */
	/* 	if( pBefore->usImageID != 0 || pAfter->usImageID == 0 ){ */
	/* 		return GW_REFRESH_BGERASE; */
	/* 	} */
	/* 	if( pAfter->usImageID == 0 && ( usBeforeID != usAfterID ) ){ */
	/* 		return GW_REFRESH_BGERASE; */
	/* 	} */
	/* 	return GW_REFRESH_BGNOERASE; */
	/* } */
	/*  2004.08.06 mod by ILC GEN2ALL-42 << */

	if( pBefore->gbBrush.nFillPattern != NO_DRAW 
			&& pAfter->gbBrush.nFillPattern == NO_DRAW ){
		return GW_REFRESH_BGERASE;
	}
	if( pAfter->gbBrush.nFillPattern == NO_DRAW && ( usBeforeID != usAfterID ) ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列のはみ出し確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	はみ出し状態
 *							FALSE:はみ出してない
 *							TRUE:はみ出している
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						コントロールのキャプション表示領域からはみ出して
 *						いるかどうかの確認関数
 */
short GButton_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
#ifndef __GDELETE_PROP_CAPTION__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	GPoint gptSize;

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GButton*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GButton_VMT, pSelf)->GetClientRect(pSelf,&grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GButton*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GButton*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GButton*)pSelf)->usStringID )  );
	if( grInside.nXmax - grInside.nXmin + 1 - ( ((GButton*)pSelf)->gcCaption.nLeftMargin + ((GButton*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grInside.nYmax - grInside.nYmin + 1 - ( ((GButton*)pSelf)->gcCaption.nTopMargin + ((GButton*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */
#endif/* __GDELETE_PROP_CAPTION__ */
#endif/* __GDELETE_PROP_SCROLL__ */

	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールの終了状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクロール終了状態
 *							FALSE:スクロール中
 *							TRUE:スクロール終了
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						スクロール途中かの確認関数。
 */
short GButton_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
#ifndef __GDELETE_PROP_CAPTION__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	short nStringWidth,nAreaWidth;


	if( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GButton*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GButton_VMT, pSelf)->GetClientRect(pSelf,&grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GButton*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GButton*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( ((GButton*)pSelf)->usStringID )  );
	nAreaWidth = (short)((grInside.nXmax - grInside.nXmin + 1) - ( ((GButton*)pSelf)->gcCaption.nLeftMargin + ((GButton*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GButton*)pSelf)->gcCaption.ucHPosition ){
			case GCAPTION_POS_LEFT:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nStringWidth ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_CENTER:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nStringWidth / 2 + nAreaWidth / 2  ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_RIGHT:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth ){
					nRet = TRUE;
				}
				break;
		}

	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif/* __GDELETE_PROP_CAPTION__ */
#endif/* __GDELETE_PROP_SCROLL__ */
	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン意匠切換モードを設定する。
 *
 *	<parameter>		:	(i)void* pSelf;				:オブジェクト
 *						(i)unsigned char ucMode;	:ボタン意匠切換モード
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタン意匠切換モードを設定する。
 *						モードはオブジェクトのメンバ変数ucOmitModeに保存される。
 *							GBTN_MODE_NORMAL:	通常モード
 *							GBTN_MODE_OMIT:		ボタン意匠切換省略モード
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GButton_SetOmitMode( void * pSelf, unsigned char ucMode )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GButton*)pSelf)->ucOmitMode == ucMode ){
		return;
	}
#endif

	((GButton*)pSelf)->ucOmitMode = ucMode;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャデータの設定
 *
 *	<parameter>		:	(i)void *pSelf;				
 *									:オブジェクト
 *						(i)unsigned char ucType;	
 *									:ピクチャデータを設定する状態
 *						(i)GImage *pPicutreData;	
 *									:ピクチャデータへのポインタ
 *
 *	<return>		:	前回使用していたピクチャデータへのポインタ
 *
 *	<description>	:	動的にピクチャデータを設定する。
 */
GImage *GButton_SetPictureData( 
							void *pSelf, 
							unsigned char ucType, 
							GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
	GImage *pStylePictureData;	/* 表示予定のピクチャデータ */
	int fRefresh = 1;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if( ucType >= GBTN_MAX_PICTUREDATA ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif


	/* 直前のピクチャデータを保持 */
	pPrevPictureData = ((GButton*)pSelf)->pPictureData[ucType];

	/* ピクチャデータを設定 */
	((GButton*)pSelf)->pPictureData[ucType] = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( fRefresh ){ 
		if( GWGetVmt( GButton_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
			fRefresh = 0;
		}
	}

	/* 表示状態がイメージでないとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( GWGetVmt( GButton_VMT, pSelf )->GetDisplay( pSelf ) 
												!= GBTN_DISP_IMAGE ){
			fRefresh = 0;
		}
	}

	/* 設定したものが表示中でないのとき再描画要求を発行しない */
	if( fRefresh ){ 
		pStylePictureData 
			= GWGetVmt( GButton_VMT, pSelf )->CheckStylePicture( pSelf );
		if( pPictureData != pStylePictureData ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && pPictureData == NULL ){
			fRefresh = 0;
		}
	}

	/* 再描画要求を発行しない場合直前のピクチャデータを返し終了 */
	if( fRefresh ){
		/* 再描画要求の発行 */
		GWGetVmt( GButton_VMT, pSelf)->AddRefreshRect( 
			pSelf, 
			NULL, 
			GWGetVmt( GButton_VMT, pSelf )->ConfirmBackDrawing( pSelf ) );
		/* アニメーション用キャッシュバッファクリア	*/
		GWGetVmt( GButton_VMT, pSelf)->CleanImageData( pSelf );
	}


	/* 直前のピクチャデータを返す */
	return pPrevPictureData;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	状態に合わせたピクチャデータの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在の状態におけるピクチャデータへのポインタ
 *
 *	<description>	:	現在の状態におけるピクチャデータの取得する。
 */
GImage *GButton_CheckStylePicture( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態か確認 */
	if( GWGetVmt( GButton_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE ){
		return ((GButton*)pSelf)->pPictureData[GBTN_PICTUREDATA_DISABLE];
	}
#endif/* __GDELETE_PROP_ENABLE__ */

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態でフォーカス時効果でデザイン変更か確認 */
	if( GWGetVmt( GButton_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE
			&& GWGetVmt( GButton_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_CHG_COLOR ){
		return ((GButton*)pSelf)->pPictureData[GBTN_PICTUREDATA_FOCUS];
	}
#endif/* __GDELETE_PROP_FOCUS__ */
	
	/* ON状態か確認 */
	if( ((GButton*)pSelf)->ucStatus == GBTN_STATE_ON 
		|| ((GButton*)pSelf)->ucStatus == GBTN_STATE_ONSELECT ){
		return ((GButton*)pSelf)->pPictureData[GBTN_PICTUREDATA_ON];
	}

	/* OFF状態(または不定) */
	return ((GButton*)pSelf)->pPictureData[GBTN_PICTUREDATA_OFF];
}

/*
 *	<summary>		:	背景描画の必要性確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	背景描画の状態
 *							GW_REFRESH_BGERASE:背景描画必要
 *							GW_REFRESH_BGNOERASE:背景描画不要
 *
 *	<description>	:	現在の状態における背景描画の必要有無を返す
 *
 *	<histroy>		:	1.00			関数作成
 *						1.61('05.11.10)	H.Matsuo
 *							- コントロールのタイプがイメージで且つ
 *							　イメージに透過色設定がされている場合は
 *							　コントロールの背景から描画しなおすようにした
 */
short GButton_ConfirmBackDrawing( void *pSelf )
{
	GDesign *pStyle;	/* 表示予定のデザイン		*/
	GImage	*pResImage;	/* 表示予定のピクチャデータ */
	GRect grClient;
	GRect grInside;
#if		(GD_USE_IMAGE_TRANS != 0)
	short nType;		/* イメージのタイプ */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	/* 現在のデザインを取得 */
	pStyle = GWGetVmt( GButton_VMT, pSelf )->CheckStyle( pSelf );

#if		(GD_USE_IMAGE_TRANS != 0)
	/* 表示状態がイメージか? */
	if( GWGetVmt( GButton_VMT, pSelf )->GetDisplay( pSelf ) == GBTN_DISP_IMAGE ){
		/* イメージがないか？ */
		if( pStyle->usImageID == 0){
			/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
			if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
				return GW_REFRESH_BGNOERASE;
			}else{
				return GW_REFRESH_BGERASE;
			}
		}
		pResImage = GWGetVmt( GButton_VMT, pSelf )->CheckStylePicture( pSelf );
		if( pResImage == NULL ){
			pResImage = GRCLoadImage( pStyle->usImageID ); 	
		}
		/* イメージが透過設定を持つか? */
		if( pResImage ){
			nType = pResImage->pImage->nType;
			if(	( nType == GRF_TYPE_DDBRLE_TRANS) ||
				( nType == GRF_TYPE_DIBRLE_TRANS) ||
				( nType == GRF_TYPE_DDB_TRANS) ||
				( nType == GRF_TYPE_DIB_TRANS)){
				/* 表示がイメージで、かつイメージが透過設定を持つ場合は背景描画必要*/
				return GW_REFRESH_BGERASE;
			}
		}
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
	if( pStyle->gbBrush.nFillPattern != NO_DRAW ){
		return GW_REFRESH_BGNOERASE;
	}

	/* 表示状態がイメージでない場合は背景描画必要 */
	if( GWGetVmt( GButton_VMT, pSelf )->GetDisplay( pSelf ) 
											!= GBTN_DISP_IMAGE ){
		return GW_REFRESH_BGERASE;
	}

	/* 現在の表示デザインを取得 */
	pResImage
		= GWGetVmt( GButton_VMT, pSelf )->CheckStylePicture( pSelf );
	if( pResImage == NULL ){
		pResImage = GRCLoadImage( pStyle->usImageID ); 	
	}

	if( pResImage ){
		/* イメージサイズとコントロールサイズを確認 */
		short nWidth;
		short nHeight;

		/* クライアント領域取得 */
		GWGetVmt( GButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );

#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
		GDDrawRectBorderResource( NULL, &grClient, 
						&grInside, 
						GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
						((GBaseWindow*)pSelf)->usLayerID,
						((GButton*)pSelf)->usBorderID, FALSE );
#else /* _DISABLE_GLAYER_ */
		GDDrawRectBorderResource( NULL, &grClient, 
						&grInside, 1, 1, ((GButton*)pSelf)->usBorderID, FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else	/* __GDELETE_PROP_BORDER__ */
		grInside = grClient;
#endif	/* __GDELETE_PROP_BORDER__ */

		nWidth = (short)(grInside.nXmax - grInside.nXmin + 1);
		nHeight = (short)(grInside.nYmax - grInside.nYmin + 1);

		/* イメージサイズが大きい場合は背景描画不要 */
		if( (pResImage->pImage->nWidth >= nWidth) &&
			(pResImage->pImage->nHeight >= nHeight) ){
			return GW_REFRESH_BGNOERASE;
		}
	}

	/* 背景描画必要 */
	return GW_REFRESH_BGERASE;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの設定
 *
 *	<parameter>		:	(i)unsigned char ucEnable;	：有効無効設定(TRUE：有効/FALSE:無効)
 *						(i)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの設定をする
 *                      有効設定時には、内部的にSetPressIntervalTimeをコールする
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_SetPressIntervalEnable( void *pSelf , unsigned char ucEnable , unsigned long ulTime )
{
	((GButton*)pSelf)->ucPressIntervalEnable = ucEnable;
	GButton_SetPressIntervalTime( pSelf, ulTime );

	if( ((GButton*)pSelf)->ucPressIntervalEnable == FALSE){
		if( GButton_GetPressIntervalStatus( pSelf ) ){
			/* 動いているときFALSEが来たら止める*/
			GEKillTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID);
			GButton_SetPressIntervalStatus( pSelf, FALSE );
		}
	}else if(((GButton*)pSelf)->ucPressIntervalEnable == TRUE ){
		if( GButton_GetPressStatus( pSelf ) ){
			/* Press中なので周期タイマ開始  */
			GEKillTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID);
			GESetTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID, ((GButton*)pSelf)->ulPressIntervalTime );
			GButton_SetPressIntervalStatus( pSelf,  TRUE );
		}
	}
	
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの取得
 *
 *	<parameter>		:	(o)unsigned char ucEnable;	：有効無効設定(TRUE：有効/FALSE:無効)
 *						(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの設定を取得する。
 *                      ulTimeがNullのときには、ucEnableのみ返す
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_GetPressIntervalEnable( void *pSelf , unsigned char* ucEnable , unsigned long* ulTime )
{
#ifdef CHECK_PARAMETER
	if (ucEnable == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*ucEnable = ((GButton*)pSelf)->ucPressIntervalEnable;
	if (ulTime != NULL) {
		*ulTime = ((GButton*)pSelf)->ulPressIntervalTime;
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの時間設定
 *
 *	<parameter>		:	(i)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を設定する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_SetPressIntervalTime( void *pSelf , unsigned long ulTime )
{
	((GButton*)pSelf)->ulPressIntervalTime = ulTime;

	/* 実行中のときは、タイマを再起動する*/
	if(GButton_GetPressIntervalStatus( pSelf ) ){
		GEKillTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID);
		GESetTimer( pSelf, GBTN_PRESS_INTERVAL_TIMER_ID, ((GButton*)pSelf)->ulPressIntervalTime );
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの時間取得
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_GetPressIntervalTime( void *pSelf , unsigned long* ulTime )
{
#ifdef CHECK_PARAMETER
	if (ulTime == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*ulTime = ((GButton*)pSelf)->ulPressIntervalTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマ発行状態の設定
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_SetPressIntervalStatus( void *pSelf , unsigned char ucStatus )
{
	GWGetVmt( GButton_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_GBTN_PRESSINTERVAL,ucStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマ発行状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スタイル設定
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
unsigned long GButton_GetPressIntervalStatus( void *pSelf )
{
	return 	GWGetVmt( GButton_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_GBTN_PRESSINTERVAL );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し状態の設定
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_SetPressStatus( void *pSelf ,  unsigned char ucStatus )
{
	GWGetVmt( GButton_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_GBTN_PRESS, ucStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スタイル設定
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
unsigned long GButton_GetPressStatus( void *pSelf )
{

	return GWGetVmt( GButton_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_GBTN_PRESS );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Timer処理
 *
 *	<parameter>		:	TimerID
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *	<histroy>		:	1.00			関数作成
 */
void GButton_Timer( void *pSelf , unsigned short usTimerID )
{
	if( usTimerID == GBTN_PRESS_INTERVAL_TIMER_ID ){
		/* コールバックの呼び出し */
		GWGetVmt( GButton_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONPRESSINTERVAL, 0, 0);
	}
	/* 標準の処理呼出 */
	GWGetGControlVMT()->Timer( (GControl*)pSelf, usTimerID );
}

/*
 *
 *	<summary>		:	不感領域を設定
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(i)unsigned long ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を設定する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GButton_SetNoResponseArea( void* pSelf, unsigned short usArea, long lLength )
{
	lLength = max( 0, lLength );
	lLength = min( 65535, lLength );

	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			((GButton*)pSelf)->usNoResponseUp = (unsigned short)lLength;
			((GButton*)pSelf)->usNoResponseDown = (unsigned short)(unsigned short)lLength;
			((GButton*)pSelf)->usNoResponseLeft = (unsigned short)lLength;
			((GButton*)pSelf)->usNoResponseRight = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_UP:
			((GButton*)pSelf)->usNoResponseUp = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_DOWN:
			((GButton*)pSelf)->usNoResponseDown = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_LEFT:
			((GButton*)pSelf)->usNoResponseLeft = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_RIGHT:
			((GButton*)pSelf)->usNoResponseRight = (unsigned short)lLength;
			break;
		default:
			break;
	}
}

/*
 *
 *	<summary>		:	不感領域を取得
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(o)unsigned long *ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を取得する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GButton_GetNoResponseArea( void* pSelf, unsigned short usArea, long *lLength )
{
	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			if( ((GButton*)pSelf)->usNoResponseUp == ((GButton*)pSelf)->usNoResponseDown 
				&& ((GButton*)pSelf)->usNoResponseUp == ((GButton*)pSelf)->usNoResponseLeft
				&& ((GButton*)pSelf)->usNoResponseUp == ((GButton*)pSelf)->usNoResponseRight ){
				/* すべて同じ */
				*lLength = ((GButton*)pSelf)->usNoResponseUp;
			}else{
				/* どこか違う */
				*lLength = -1;
			}
			break;
		case GBTN_NORESAREA_UP:
			*lLength = ((GButton*)pSelf)->usNoResponseUp;
			break;
		case GBTN_NORESAREA_DOWN:
			*lLength = ((GButton*)pSelf)->usNoResponseDown;
			break;
		case GBTN_NORESAREA_LEFT:
			*lLength = ((GButton*)pSelf)->usNoResponseLeft;
			break;
		case GBTN_NORESAREA_RIGHT:
			*lLength = ((GButton*)pSelf)->usNoResponseRight;
			break;
		default:
			break;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GCControlのオブジェクト生成処理では、親クラス
 *						の処理を実施後GM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GButton_Create( void* pSelf, GBaseWindow *pParent )
{
	long lLength = 0;

	GPanel *pPanel = (GPanel*)pParent;

	/* 不感領域の取得 */
	GWGetVmt( GPanel_VMT, pPanel )->GetNoResponseBaseArea( pPanel, GBTN_NORESAREA_UP, &lLength );
	((GButton*)pSelf)->usNoResponseUp = (unsigned short)lLength;
	GWGetVmt( GPanel_VMT, pPanel )->GetNoResponseBaseArea( pPanel, GBTN_NORESAREA_DOWN, &lLength );
	((GButton*)pSelf)->usNoResponseDown = (unsigned short)lLength;
	GWGetVmt( GPanel_VMT, pPanel )->GetNoResponseBaseArea( pPanel, GBTN_NORESAREA_LEFT, &lLength );
	((GButton*)pSelf)->usNoResponseLeft = (unsigned short)lLength;
	GWGetVmt( GPanel_VMT, pPanel )->GetNoResponseBaseArea( pPanel, GBTN_NORESAREA_RIGHT, &lLength );
	((GButton*)pSelf)->usNoResponseRight = (unsigned short)lLength;

	return GWGetGControlVMT()->Create( pSelf, pParent );
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GButton_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	if( GWGetVmt( GButton_VMT, pSelf )->IsMousePointInBounds( pSelf, gptPoint ) == FALSE ){
		*pReturnValue = PREPRESS_NORESPONSE;
		return FALSE;
	}
	return TRUE;
}

short GButton_IsMousePointInBounds( void* pSelf, GPoint gptPoint )
{
	GRect grClient;

	/* 不感領域の計算 */
	/* クライアント領域の矩形座標値を取得 */
	if( GWGetVmt(GButton_VMT, pSelf)->MessageProcedure(pSelf, GM_GETTRANSFORMBOUNDS, (long)&grClient, 0)){
		/* GCFrameAnimationPanel::OnLButtonRelease内でgptPointがクライアント*/
		/* 矩形の左上座標を原点にするようにオフセットされているのでここでは	*/
		/* クライアント領域をオフセットさせて調整する						*/
		grClient.nXmin -= grClient.nXmin;
		grClient.nXmax -= grClient.nXmin;
		grClient.nYmin -= grClient.nYmin;
		grClient.nYmax -= grClient.nYmin;
	}
	else {
		GWGetVmt( GButton_VMT,pSelf )->GetClientRect(pSelf, &grClient);
	}
	grClient.nXmin += min( ((GButton*)pSelf)->usNoResponseLeft, GWGetVmt( GButton_VMT, pSelf )->GetWidth(pSelf) );
	grClient.nYmin += min( ((GButton*)pSelf)->usNoResponseUp, GWGetVmt( GButton_VMT, pSelf )->GetHeight(pSelf) );
	grClient.nXmax -= min( ((GButton*)pSelf)->usNoResponseRight, GWGetVmt( GButton_VMT, pSelf )->GetWidth(pSelf) );
	grClient.nYmax -= min( ((GButton*)pSelf)->usNoResponseDown, GWGetVmt( GButton_VMT, pSelf )->GetHeight(pSelf) );

	/* 不感領域の確認 */
	if( grClient.nXmin > grClient.nXmax 
		|| grClient.nYmin > grClient.nYmax
		|| GRPointInRect( &gptPoint, &grClient ) == FALSE ){
		return FALSE;
	}

	return TRUE;
}
