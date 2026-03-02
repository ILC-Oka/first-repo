#include <stdlib.h>
#include <string.h>
#include <gpicture.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GPicture用関数テーブル
 *
 *	<description>	:	GPictureおよびその親クラスで定義している関数
 *						テーブル構造体である。GPictureおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GPicture_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GPicture_MessageProcedure,
	GPicture_CallBackMessageProcedure,
	GPicture_GetType,
	GPicture_GetID,
	GPicture_GetXPosition,
	GPicture_GetYPosition,
	GPicture_GetPosition,
	GPicture_GetWidth,
	GPicture_GetHeight,
	GPicture_GetSize,
	GPicture_SetBounds,
	GPicture_GetBounds,
	GPicture_CalcClientRect,
	GPicture_GetClientRect,
	GPicture_ClientToScreen,
	GPicture_GetStyle,
	GPicture_SetVisibleStatus,
	GPicture_GetVisibleStatus,
	GPicture_SetEnableStatus,
	GPicture_GetEnableStatus,
	GPicture_SetConsumableStatus,
	GPicture_GetConsumableStatus,
	GPicture_SetCaptionStatus,
	GPicture_GetCaptionStatus,
	GPicture_SetFocusStatus,
	GPicture_GetFocusStatus,
	GPicture_SetStyleStatus,
	GPicture_GetStyleStatus,
	GPicture_SetParent,
	GPicture_GetParent,
	GPicture_SetFocusInformation,
	GPicture_GetFocusInformation,
	GPicture_Create,
	GPicture_Delete,
	GPicture_ImportProperty,
	GPicture_ExportProperty,
	GPicture_Paint,
	GPicture_OnDraw,
	GPicture_OnNcDraw,
	GPicture_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPicture_MouseMove,
	GPicture_OnMouseMove,
	GPicture_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPicture_LButtonPress,
	GPicture_OnLButtonPress,
	GPicture_OnNcLButtonPress,
	GPicture_LButtonRelease,
	GPicture_OnLButtonRelease,
	GPicture_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPicture_RButtonPress,
	GPicture_OnRButtonPress,
	GPicture_OnNcRButtonPress,
	GPicture_RButtonRelease,
	GPicture_OnRButtonRelease,
	GPicture_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPicture_KeyPress,
	GPicture_KeyRelease,
	GPicture_SetFocus,
	GPicture_KillFocus,
	GPicture_Timer,
	GPicture_User,
	GPicture_Char,
	GPicture_Close,
	GPicture_DeleteChild,
	GPicture_SetMemorySpace,
	GPicture_GetMemorySpace,
	GPicture_SetDrawForceStatus,
	GPicture_GetDrawForceStatus,
	GPicture_SetRedrawStatus,
	GPicture_GetRedrawStatus,
	GPicture_ClearDrawStatus,
	GPicture_AddDirtyRect,
	GPicture_SetPrevTimerObject,
	GPicture_GetPrevTimerObject,
	GPicture_SetNextTimerObject,
	GPicture_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPicture_AddDirtyRectLayer,
	GPicture_SetDrawForceStatusLayer,
	GPicture_GetDrawForceStatusLayer,
	GPicture_SetRedrawStatusLayer,
	GPicture_GetRedrawStatusLayer,
	GPicture_SetLayerID,
	GPicture_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GPicture_HoldImageData,
	GPicture_GetImageData,
	GPicture_CleanImageData,
	GPicture_Active,
	GPicture_OnActive,
	GPicture_SetActiveStatus,
	GPicture_GetActiveStatus,

	GPicture_OnCreate,
	GPicture_PreDelete,
	GPicture_PreKeyPress,
	GPicture_PreKeyRelease,
	GPicture_OnUser,
	GPicture_PrePress,
	GPicture_PreRelease,
	GPicture_PrePaint,
	GPicture_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPicture_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPicture_OnUpdateDB,	/* GUIデータベース対応 */
	GPicture_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GPicture_CallBackMessage,
	GPicture_SetPrevBlinkControl,
	GPicture_GetPrevBlinkControl,
	GPicture_SetNextBlinkControl,
	GPicture_GetNextBlinkControl,
	GPicture_SetBlinkStatus,
	GPicture_GetBlinkStatus,
	GPicture_SetBlinkEnableStatus,
	GPicture_GetBlinkEnableStatus,
	GPicture_StartCaptionBlink,
	GPicture_StopCaptionBlink,
	GPicture_SetBlinkType,
	GPicture_GetBlinkType,
	GPicture_SetPrevScrollControl,
	GPicture_GetPrevScrollControl,
	GPicture_SetNextScrollControl,
	GPicture_GetNextScrollControl,
	GPicture_StartCaptionScroll,
	GPicture_StopCaptionScroll,
	GPicture_PauseCaptionScroll,
	GPicture_RestartCaptionScroll,
	GPicture_SetCaptionScrollStatus,
	GPicture_GetCaptionScrollStatus,
	GPicture_IsCaptionOutOfBounds,
	GPicture_SetCaptionScrollDelayTime,
	GPicture_GetCaptionScrollDelayTime,
	GPicture_SetCaptionScrollRefreshTime,
	GPicture_GetCaptionScrollRefreshTime,
	GPicture_SetCaptionScrollMovementValue,
	GPicture_GetCaptionScrollMovementValue,
	GPicture_SetCaptionScrollStartPosition,
	GPicture_GetCaptionScrollStartPosition,
	GPicture_SetCaptionScrollPosition,
	GPicture_GetCaptionScrollPosition,
	GPicture_IsCaptionScrollFinish,
	GPicture_SetCaptionScrollEnable,
	GPicture_GetCaptionScrollEnable,
	GPicture_UpdateScroll,
	GPicture_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GPicture_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GPictureメソッド */
	GPicture_SetDisplay,
	GPicture_GetDisplay,
#ifndef __GDELETE_PROP_BORDER__
	GPicture_SetBorderID,
	GPicture_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GPicture_SetStatusDesign,
	GPicture_GetStatusDesign,
#ifndef __GDELETE_PROP_CAPTION__
	GPicture_SetFontID,
	GPicture_GetFontID,
	GPicture_SetStringID,
	GPicture_GetStringID,
	GPicture_SetCaption,
	GPicture_GetCaption,
#endif/* __GDELETE_PROP_CAPTION__ */
	GPicture_SetStatus,
	GPicture_GetStatus,
	GPicture_SetMaxStatus,
	GPicture_GetMaxStatus,
	GPicture_CheckBGEraseStatus,
	GPicture_ConfirmBackDrawing,
	GPicture_SetPictureData,
	GPicture_SetImagePos,
	GPicture_GetImagePos,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GPicture関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GPictureオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GPicture_VMT *GWGetGPictureVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GPictureオブジェクトのメモリを確保し、初期化を実施する。
 */
GPicture* GWNewGPicture( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GPicture *pNewObject;

/* 	pNewObject = (GPicture*)malloc(sizeof(GPicture)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPicture*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPicture));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GPicture) );

	GWInitGPicture( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GPicture* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GPictureオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGPicture( GPicture* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GPICTURE;
	pSelf->ucDisplay = GPCTR_DISP_RECT;
#ifndef __GDELETE_PROP_BORDER__
	pSelf->usBorderID = 0;
#endif/* __GDELETE_PROP_BORDER__ */
	pSelf->ucMaxStatus = 0;
	pSelf->pStatusDesign = NULL;
#ifndef __GDELETE_PROP_CAPTION__
	pSelf->usFontID = 0;
	pSelf->usStringID = 0;
	
	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption) );
#endif/* __GDELETE_PROP_CAPTION__ */

	pSelf->ucStatus = 0;

	for( i = 0; i < GPCTR_MAX_PICTUREDATA; i++ ){
		pSelf->pPictureData[i] = NULL;
	}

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
 *						GPictureでは、
 *							G((GPicture*)pSelf)->SETSTATUS,
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GPicture )
	GDef_GM_SETSTATUS( GPicture )
GInheritMP( GControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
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
 *						GPictureでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GPicture )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ表示設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucDisplay;	:ピクチャ表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャ表示を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GPCTR_DISP_RECT:	矩形表示
 *							GPCTR_DISP_OVAL:	(楕)円表示
 *							GPCTR_DISP_IMAGE:	画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetDisplay( void * pSelf, unsigned char ucDisplay )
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
	if( ((GPicture*)pSelf)->ucDisplay == ucDisplay ){
		return;
	}
#endif

	((GPicture*)pSelf)->ucDisplay = ucDisplay;

	if( ucDisplay == GPCTR_DISP_OVAL ){
		/* 表示状態が円形に変化した場合は背面描画を必ず行う */
		nBackDrawing = GW_REFRESH_BGERASE;
	}else{
		/* 表示状態が円形以外に変化した場合は背面描画を確認する */
		nBackDrawing 
			= GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf );
	}
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, nBackDrawing );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ表示取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GPCTR_DISP_RECT:	矩形表示
 *						GPCTR_DISP_OVAL:	(楕)円表示
 *						GPCTR_DISP_IMAGE:	画像表示
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	ピクチャの表示設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
unsigned char GPicture_GetDisplay( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->ucDisplay;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ最大状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucMaxStatus;	:最大状態数
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャの最大状態数を設定する。
 *						ピクチャの状態デザインはこの設定数分実体が存在
 *						することを表す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetMaxStatus( void *pSelf, unsigned char ucMaxStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GPicture*)pSelf)->ucMaxStatus = ucMaxStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ最大状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	最大状態数
 *
 *	<description>	:	ピクチャの最大状態数を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GPicture_GetMaxStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->ucMaxStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ状態デザインへのポインタ設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GDesign *pDesign;	:状態デザイン配列へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャの状態デザイン配列へのポインタを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetStatusDesign( void * pSelf, GDesign* pDesign )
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

	((GPicture*)pSelf)->pStatusDesign = pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ状態デザインへのポインタ取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	NULL:設定無し
 *						NULL以外:状態デザイン配列へのポインタ
 *
 *	<description>	:	ピクチャの状態デザイン配列へのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GPicture_GetStatusDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->pStatusDesign;
}

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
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
void GPicture_SetBorderID( void * pSelf, unsigned short usID )
{
#if 0
	unsigned short usBeforeID;
#endif
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GPicture*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = ((GPicture*)pSelf)->usBorderID;
	((GPicture*)pSelf)->usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GPicture_VMT, pSelf)->CheckBGEraseStatus( pSelf, usBeforeID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus], ((GPicture*)pSelf)->usBorderID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus] ) );
#else
	((GPicture*)pSelf)->usBorderID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GPicture_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

#ifndef __GDELETE_PROP_CAPTION__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetFontID( void * pSelf, unsigned short usID )
{
#if 0
	unsigned short usBeforeID;
#endif
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GPicture*)pSelf)->usFontID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = ((GPicture*)pSelf)->usFontID;
	((GPicture*)pSelf)->usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GPicture_VMT, pSelf)->CheckBGEraseStatus( pSelf, usBeforeID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus], ((GPicture*)pSelf)->usFontID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus] ) );
#else
	((GPicture*)pSelf)->usFontID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GPicture_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:キャプション文字列リソースID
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
void GPicture_SetStringID( void * pSelf, unsigned short usID )
{
#if 0
	unsigned short usBeforeID;
#endif

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GPicture*)pSelf)->usStringID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = ((GPicture*)pSelf)->usStringID;
	((GPicture*)pSelf)->usStringID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GPicture_VMT, pSelf)->CheckBGEraseStatus( pSelf, usBeforeID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus], ((GPicture*)pSelf)->usStringID, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus] ) );
#else
	((GPicture*)pSelf)->usStringID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャプション文字列リソースID
 *
 *	<description>	:	キャプション文字列のリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GPicture_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetCaption( void * pSelf, GCaption *pCaption  )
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
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GPicture*)pSelf)->gcCaption != pCaption ){
		if( (((GPicture*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GPicture*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GPicture*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GPicture*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GPicture*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GPicture*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GPicture*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */

#if 0
	((GPicture*)pSelf)->gcCaption = *pCaption;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GPicture_VMT, pSelf)->CheckBGEraseStatus( pSelf, 0, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus], 1, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus] ) );
#else
	((GPicture*)pSelf)->gcCaption = *pCaption;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCaption *GPicture_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GPicture*)pSelf)->gcCaption;
}
#endif/* __GDELETE_PROP_CAPTION__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GPictureProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGPictureオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPictureProperty*にキャストしている。
 *						引数にはGPictureProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPicture_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GPictureProperty *pProperty;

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

	if( GWGetGControlVMT()->ImportProperty( (GControl*)pSelf, pImport ) == FALSE )
		return FALSE;

	pProperty = (GPictureProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	((GPicture*)pSelf)->usStringID = pProperty->usStringID;
	((GPicture*)pSelf)->usFontID = pProperty->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	((GPicture*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */

	((GPicture*)pSelf)->ucMaxStatus = pProperty->ucMaxStatus;
	((GPicture*)pSelf)->pStatusDesign = pProperty->pStatusDesign;

#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &((GPicture*)pSelf)->gcCaption, &pProperty->gcCaption,sizeof(GCaption));
#endif/* __GDELETE_PROP_CAPTION__ */

	((GPicture*)pSelf)->ucDisplay = pProperty->ucDisplay;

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
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GPictureProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GPictureオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPictureProperty*にキャストしている。
 *						引数にはGPictureProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GPictureProperty *pProperty;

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

	GWGetGControlVMT()->ExportProperty( (GControl*)pSelf, pExport );

	pProperty = (GPictureProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = ((GPicture*)pSelf)->usStringID;
	pProperty->usFontID = ((GPicture*)pSelf)->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GPicture*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */

	pProperty->ucMaxStatus = ((GPicture*)pSelf)->ucMaxStatus;
	pProperty->pStatusDesign = ((GPicture*)pSelf)->pStatusDesign;

#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &((GPicture*)pSelf)->gcCaption, sizeof(GCaption));
												/* キャプション情報	*/
#endif/* __GDELETE_PROP_CAPTION__ */

	pProperty->ucDisplay = ((GPicture*)pSelf)->ucDisplay;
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
 *	<description>	:	GCPictureオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	HGFONT hFont;
	HGDRAW hDraw;
	short fDrawBG;
	GImage *pResImage = NULL;
#if		GD_USE_IMAGE_FITTING
	short	fOldFit;
	GRect	grOldFitRect;
	GRect	grPhyInside;
#endif/*GD_USE_IMAGE_FITTING*/
	GRect grImage={0,0,0,0};
	GRect grOldClip={0,0,0,0};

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
	GWGetVmt( GPicture_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	if( ((GPicture*)pSelf)->pStatusDesign != NULL && ((GPicture*)pSelf)->ucMaxStatus > ((GPicture*)pSelf)->ucStatus 
																&& ((GPicture*)pSelf)->ucDisplay <= GPCTR_DISP_IMAGE ){
#ifndef __GDELETE_PROP_BORDER__
		if( ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_OVAL )
/* 色環境 */
#ifndef _DISABLE_GLAYER_
			GDDrawOvalBorderResource( hDraw, &grClient, &grInside, 	
										GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
										((GBaseWindow*)pSelf)->usLayerID,
										((GPicture*)pSelf)->usBorderID, FALSE );
#else /* _DISABLE_GLAYER_ */
			GDDrawOvalBorderResource( hDraw, &grClient, &grInside, 1, 1, ((GPicture*)pSelf)->usBorderID, FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
		else
/* 色環境 */
#ifndef _DISABLE_GLAYER_
			GDDrawRectBorderResource( hDraw, &grClient, &grInside, 	
										GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
										((GBaseWindow*)pSelf)->usLayerID,
										((GPicture*)pSelf)->usBorderID, FALSE );
#else /* _DISABLE_GLAYER_ */
			GDDrawRectBorderResource( hDraw, &grClient, &grInside, 1, 1, ((GPicture*)pSelf)->usBorderID, FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
		grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */


		if( ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_IMAGE ){
			/* 外部から動的にピクチャデータが設定されているか否か確認する */
			/* 設定されていなければリソースからピクチャデータをロードする */
			/* 設定されていればそのデータを使用する						  */
			pResImage = ((GPicture*)pSelf)->pPictureData[((GPicture*)pSelf)->ucStatus];
			if( pResImage == NULL ){
				pResImage = GRCLoadImage(((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus].usImageID);
			}
		}
		/* 背景デザインがNO_DRAWならば背景描画しない	*/
		if( ((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus].gbBrush.nFillPattern != NO_DRAW ){
			fDrawBG = 1;

			if( ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_IMAGE ){
				if( pResImage ){
#if		(GD_USE_IMAGE_TRANS == 0)
					/* ピクチャデータのイメージサイズとコントロールサイズを	*/
					/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
					/* でコントロール背景が隠れてしまうので、背景色での描画	*/
					/* は必要なしと判断する									*/
					int	nWidth  = grInside.nXmax - grInside.nXmin + 1;
					int	nHeight = grInside.nYmax - grInside.nYmin + 1;
					if( (pResImage->pImage->nWidth >= nWidth) &&
						(pResImage->pImage->nHeight >= nHeight) ){
						/* イメージサイズが大きいため背景描画なし */
						fDrawBG = 0;
					}
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
				}
			}

			if( fDrawBG ){
				/* 中身描画 */
				GDSetPenColor( hDraw, NO_DRAW_COLOR );
				GDSetBrush( hDraw, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus].gbBrush );

				if( ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_OVAL ){
					GDDrawOval( hDraw, &grInside );
				}else{
					GDDrawRect( hDraw, &grInside );
				}
			}
		}

		/* 画像表示 */
		if( (NULL != pResImage) && ( ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_IMAGE || ((GPicture*)pSelf)->ucDisplay == GPCTR_DISP_VECTOR ) ){

			unsigned long ulHType = 0;
			unsigned long ulVType = 0;
			int iControlWidth = grInside.nXmax - grInside.nXmin + 1;
			int iControlHeight = grInside.nYmax - grInside.nYmin + 1;
			short nImageWidth = pResImage->pImage->nWidth;
			short nImageHeight = pResImage->pImage->nHeight;

#if		GD_USE_IMAGE_FITTING
			/* フィッティング属性を設定する		*/
			fOldFit = GDSetFitImage(hDraw, (short)((GWGetVmt(GPicture_VMT, pSelf)->GetStyle(pSelf) & GW_STYLE_FIT_IMAGE)? TRUE: FALSE));
			grPhyInside = grInside;
			GRMapToScreenRect(hDraw, &grPhyInside);
			grOldFitRect = GDSetFitRect(hDraw, &grPhyInside);
#endif/*GD_USE_IMAGE_FITTING*/
			/* 外部から動的にピクチャデータが設定されているか否か確認する	*/
			/* 設定されていなければリソースデータを、設定されていればその	*/
			/* データを使用する												*/
			memcpy( &grImage, &grInside, sizeof(GRect) );
			GWGetVmt( GPicture_VMT, pSelf)->GetImagePos( pSelf, &ulHType, &ulVType );
			if( ulHType == GW_STYLE_GPIC_IMAGE_POS_LEFT )              //イメージ横位置は左寄せ
			{
				;
			}else if( ulHType == GW_STYLE_GPIC_IMAGE_POS_CENTER_H )    //イメージ横位置は中央
			{
				grImage.nXmin += ( iControlWidth - nImageWidth )/2;
			}else if( ulHType == GW_STYLE_GPIC_IMAGE_POS_RIGHT )       //イメージ横位置は右寄せ
			{
				grImage.nXmin += ( iControlWidth - nImageWidth );
			}
			if( ulVType == GW_STYLE_GPIC_IMAGE_POS_TOP )		   //イメージ縦位置は上寄せ
			{
				 ;
			}else if( ulVType == GW_STYLE_GPIC_IMAGE_POS_CENTER_V )//イメージ縦位置は中央
			{
				grImage.nYmin += ( iControlHeight - nImageHeight )/2; 
			}else if( ulVType == GW_STYLE_GPIC_IMAGE_POS_BOTTOM )  //イメージ縦位置は下寄せ
			{
				grImage.nYmin += ( iControlHeight - nImageHeight );
			}

			if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grInside,&grOldClip ) == TRUE ){
				/* クリッピング領域あり */
				if( ((GPicture*)pSelf)->pPictureData[((GPicture*)pSelf)->ucStatus] == NULL ){
					/* 外部からの設定無しの場合 */
					GDDrawImageResource(
						hDraw,
						((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus].usImageID,
						grImage.nXmin,
						grImage.nYmin,
						(short)(grImage.nXmax - grImage.nXmin + 1),
						(short)(grImage.nYmax - grImage.nYmin + 1) );
				}else{
					/* 外部からの設定有りの場合	*/
					GDDrawImage(
						hDraw,
						((GPicture*)pSelf)->pPictureData[((GPicture*)pSelf)->ucStatus],
						grImage.nXmin,
						grImage.nYmin,
						(short)(grImage.nXmax - grImage.nXmin + 1),
						(short)(grImage.nYmax - grImage.nYmin + 1),
						0 );
				}
				/* クリッピング領域あり */
				GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
			}
#if		GD_USE_IMAGE_FITTING
			/* フィッティング属性を旧値に復帰する	*/
			(void)GDSetFitImage(hDraw, fOldFit);
			(void)GDSetFitRect(hDraw, &grOldFitRect);
#endif/*GD_USE_IMAGE_FITTING*/
		}

#ifndef __GDELETE_PROP_CAPTION__
		/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
		if( !( GWGetVmt( GPicture_VMT, pSelf)->GetBlinkEnableStatus(pSelf) == TRUE &&
			GWGetVmt( GPicture_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
			GWGetVmt( GPicture_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
			if( GWGetVmt( GPicture_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE ){
				hFont = GDSetSimpleFontResource( hDraw, ((GPicture*)pSelf)->usFontID );
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if( GWGetVmt( GPicture_VMT, pSelf)->GetCaptionScrollStatus(pSelf) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&((GPicture*)pSelf)->gcCaption,GRCLoadString( ((GPicture*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif/* __GDELETE_PROP_SCROLL__ */
					GDDrawCaptionStringResource( hDraw, &grInside, &((GPicture*)pSelf)->gcCaption, ((GPicture*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif/* __GDELETE_PROP_SCROLL__ */
				GFReleaseFont( hFont );
			}
#ifndef __GDELETE_PROP_BLINK__
		}
#endif/* __GDELETE_PROP_BLINK__ */
#endif/* __GDELETE_PROP_CAPTION__ */
	}

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GPicture_VMT, pSelf)->GetBlinkEnableStatus(pSelf) == TRUE && GWGetVmt( GPicture_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GPicture_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
#ifndef __GDELETE_PROP_CAPTION__
			hFont = GDSetSimpleFontResource( hDraw, ((GPicture*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GPicture*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GPicture_VMT, pSelf)->GetCaptionScrollStatus(pSelf) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grInside, 
										&gcCaption,GRCLoadString( ((GPicture*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grInside, 
										&gcCaption, ((GPicture*)pSelf)->usStringID ); /* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
#endif/* __GDELETE_PROP_CAPTION__ */
		}else if( GWGetVmt( GPicture_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			switch( ((GPicture*)pSelf)->ucDisplay ){
				case GPCTR_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GPCTR_DISP_RECT:	/* 矩形の場合 */
				case GPCTR_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

}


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
 *	<description>	:	GPictureオブジェクトの状態を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPicture_SetStatus( void * pSelf, unsigned char ucStatus )
{
#if 0
	unsigned char ucBeforeID;
#endif
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucStatus >= ((GPicture*)pSelf)->ucMaxStatus ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GPicture*)pSelf)->ucStatus == ucStatus ){
		return;
	}
#endif

	/* 状態最大数より、設定値が大きい場合は無処理とする。*/
	if (ucStatus >= ((GPicture*)pSelf)->ucMaxStatus ) {
		return;
	}

#if 0
	ucBeforeID = ((GPicture*)pSelf)->ucStatus;
	((GPicture*)pSelf)->ucStatus = ucStatus;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GPicture_VMT, pSelf)->CheckBGEraseStatus( pSelf, 0, &((GPicture*)pSelf)->pStatusDesign[ucBeforeID], 0, &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus] ) );
#else
	((GPicture*)pSelf)->ucStatus = ucStatus;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
		return;
	}

	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの状態
 *
 *	<description>	:	GCPictureオブジェクトの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GPicture_GetStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPicture*)pSelf)->ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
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
 */short GPicture_CheckBGEraseStatus( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter )
{
	/*  2004.08.06 mod by ILC GEN2ALL-42 >> */
	/* if( GWGetVmt( GPicture_VMT, pSelf)->GetDisplay( pSelf ) == GPCTR_DISP_IMAGE ){ */
	/* if( pBefore->usImageID != 0 || pAfter->usImageID == 0 ){ */
	/* 	if( pBefore->usImageID != 0 && pAfter->usImageID == 0 ){ */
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
short GPicture_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	GPoint gptSize;

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GPicture*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GPicture_VMT, pSelf)->GetClientRect( pSelf, &grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GPicture*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GPicture*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GPicture*)pSelf)->usStringID )  );
	if( grInside.nXmax - grInside.nXmin + 1 - ( ((GPicture*)pSelf)->gcCaption.nLeftMargin + ((GPicture*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grInside.nYmax - grInside.nYmin + 1 - ( ((GPicture*)pSelf)->gcCaption.nTopMargin + ((GPicture*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif/* __GDELETE_PROP_SCROLL__ */
#endif/* __GDELETE_PROP_CAPTION__ */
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
short GPicture_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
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
	hFont = GDSetSimpleFontResource( hDraw, ((GPicture*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GPicture_VMT, pSelf)->GetClientRect( pSelf, &grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GPicture*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GPicture*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( ((GPicture*)pSelf)->usStringID )  );
	nAreaWidth = (short)((grInside.nXmax - grInside.nXmin + 1) - ( ((GPicture*)pSelf)->gcCaption.nLeftMargin + ((GPicture*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GPicture*)pSelf)->gcCaption.ucHPosition ){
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

#endif/* __GDELETE_PROP_SCROLL__ */
#endif/* __GDELETE_PROP_CAPTION__ */
	return nRet;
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
GImage *GPicture_SetPictureData( 
							void *pSelf, 
							unsigned char ucStatus, 
							GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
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
	if( ucStatus >= GPCTR_MAX_PICTUREDATA ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 直前のピクチャデータを保持 */
	pPrevPictureData = ((GPicture*)pSelf)->pPictureData[ucStatus];

	/* ピクチャデータを設定 */
	((GPicture*)pSelf)->pPictureData[ucStatus] = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 表示状態がイメージでないとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( GWGetVmt( GPicture_VMT, pSelf )->GetDisplay( pSelf ) 
												!= GPCTR_DISP_IMAGE ){
			fRefresh = 0;
		}
	}

	/* 設定したものが表示中でないのとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( ucStatus != ((GPicture*)pSelf)->ucStatus ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && ((GPicture*)pSelf)->pPictureData[ucStatus] == NULL ){
			fRefresh = 0;
		}
	}

	/* 再描画要求を発行しない場合直前のピクチャデータを返し終了 */
	if( fRefresh ){
		/* 再描画要求の発行 */
		GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( 
			pSelf, 
			NULL, 
			GWGetVmt( GPicture_VMT, pSelf )->ConfirmBackDrawing( pSelf ) );
		/* アニメーション用キャッシュバッファクリア	*/
		GWGetVmt( GPicture_VMT, pSelf)->CleanImageData( pSelf );
	}


	/* 直前のピクチャデータを返す */
	return pPrevPictureData;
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
 *	<histroy>		:	1.00          関数作成		
 *						1.61('05.11.10)	H.Matsuo
 *							- コントロールのタイプがイメージで且つ
 *							　イメージに透過色設定がされている場合は
 *							　コントロールの背景から描画しなおすようにした
 *							- 表示状態がイメージか否かの判定に用いる定義が
 *							　間違えていたため修正
 */
short GPicture_ConfirmBackDrawing( void *pSelf )
{
	GDesign *pStyle;	/* 表示予定のデザイン		*/
	GImage	*pResImage;	/* 表示予定のピクチャデータ */
	GRect grClient;
	GRect grInside;
#if		(GD_USE_IMAGE_TRANS != 0)
	short nType;		/* イメージのタイプ */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	pStyle = &((GPicture*)pSelf)->pStatusDesign[((GPicture*)pSelf)->ucStatus];
	
#if		(GD_USE_IMAGE_TRANS != 0)
	/* 表示状態がイメージか? */
	if( GWGetVmt(GPicture_VMT, pSelf)->GetDisplay(pSelf) == GPCTR_DISP_IMAGE ){
		/* イメージがないか？ */
		if( pStyle->usImageID == 0){
			/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
			if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
				return GW_REFRESH_BGNOERASE;
			}else{
				return GW_REFRESH_BGERASE;
			}
		}

		/* 現在の表示デザインを取得 */
		pResImage = ((GPicture*)pSelf)->pPictureData[((GPicture*)pSelf)->ucStatus];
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
	if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
		return GW_REFRESH_BGNOERASE;
	}

	/* 表示状態がイメージでない場合は背景描画必要 */
	if( GWGetVmt( GPicture_VMT, pSelf )->GetDisplay( pSelf ) 
											!= GBTN_DISP_IMAGE ){
		return GW_REFRESH_BGERASE;
	}

	/* 現在の表示デザインを取得 */
	pResImage
		= ((GPicture*)pSelf)->pPictureData[((GPicture*)pSelf)->ucStatus];
	if( pResImage == NULL ){
		pResImage = GRCLoadImage( pStyle->usImageID ); 	
	}

	if( pResImage ){
		/* イメージサイズとコントロールサイズを確認 */
		short nWidth;
		short nHeight;

		/* クライアント領域取得 */
		GWGetVmt( GPicture_VMT, pSelf)->GetClientRect( pSelf, &grClient );

#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GPicture*)pSelf)->usBorderID, FALSE );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GPicture*)pSelf)->usBorderID, FALSE );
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
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/18)		
 *
 *	<summary>		:	イメージ横位置/縦位置を設定
 *
 *	<parameter>		:	(i)*ulHPos;	
 *									:イメージ横位置を設定
 *						(i)*ulVPos;	
 *									:イメージ縦位置を設定
 *
 *	<return>		:	イメージ横位置/縦位置を設定
 *
 *	<description>	:	イメージ横位置/縦位置を設定。
 */
void GPicture_SetImagePos ( void *pSelf, unsigned long ulHPos, unsigned long ulVPos )
{
	unsigned long ulStyle = ((GBaseWindow*)pSelf)->ulStyle;
	switch (ulHPos)
	{
	case GW_STYLE_GPIC_IMAGE_POS_CENTER_H:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_CENTER_H;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_RIGHT:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_RIGHT;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_LEFT:
	default:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_LEFT;
		break;
	}
	switch (ulVPos)
	{
	case GW_STYLE_GPIC_IMAGE_POS_CENTER_V:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_CENTER_V;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_BOTTOM:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_BOTTOM;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_TOP:
	default:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_TOP;
		break;
	}
	((GBaseWindow*)pSelf)->ulStyle = ulStyle;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPicture_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GPicture_VMT, pSelf)->ConfirmBackDrawing( pSelf ) );
}


/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/18)		
 *
 *	<summary>		:	イメージ横位置/縦位置を取得
 *
 *	<parameter>		:	(i)*ulHPos;	
 *									:イメージ横位置を取得
 *						(i)*ulVPos;	
 *									:イメージ縦位置を取得
 *
 *	<return>		:	イメージ横位置の値　イメージ縦位置
 *
 *	<description>	:	イメージ横位置/縦位置を設定。
 */
void GPicture_GetImagePos ( void *pSelf, unsigned long *ulHPos, unsigned long *ulVPos )
{
	unsigned long ulHPosType = ((GBaseWindow*)pSelf)->ulStyle;
	unsigned long ulVPosType = ((GBaseWindow*)pSelf)->ulStyle;
	ulHPosType &= GW_HPOS_OFFSET;
	ulVPosType &= GW_VPOS_OFFSET;
	*ulHPos = ulHPosType;
	*ulVPos = ulVPosType;
}