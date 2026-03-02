#include <stdlib.h>
#include <string.h>
#include "gradiobutton.h"
#include "gpanel.h"
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GRadioButton用関数テーブル
 *
 *	<description>	:	GRadioButtonおよびその親クラスで定義している関数
 *						テーブル構造体である。GRadioButtonおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GRadioButton_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GRadioButton_MessageProcedure,
	GRadioButton_CallBackMessageProcedure,
	GRadioButton_GetType,
	GRadioButton_GetID,
	GRadioButton_GetXPosition,
	GRadioButton_GetYPosition,
	GRadioButton_GetPosition,
	GRadioButton_GetWidth,
	GRadioButton_GetHeight,
	GRadioButton_GetSize,
	GRadioButton_SetBounds,
	GRadioButton_GetBounds,
	GRadioButton_CalcClientRect,
	GRadioButton_GetClientRect,
	GRadioButton_ClientToScreen,
	GRadioButton_GetStyle,
	GRadioButton_SetVisibleStatus,
	GRadioButton_GetVisibleStatus,
	GRadioButton_SetEnableStatus,
	GRadioButton_GetEnableStatus,
	GRadioButton_SetConsumableStatus,
	GRadioButton_GetConsumableStatus,
	GRadioButton_SetCaptionStatus,
	GRadioButton_GetCaptionStatus,
	GRadioButton_SetFocusStatus,
	GRadioButton_GetFocusStatus,
	GRadioButton_SetStyleStatus,
	GRadioButton_GetStyleStatus,
	GRadioButton_SetParent,
	GRadioButton_GetParent,
	GRadioButton_SetFocusInformation,
	GRadioButton_GetFocusInformation,
	GRadioButton_Create,
	GRadioButton_Delete,
	GRadioButton_ImportProperty,
	GRadioButton_ExportProperty,
	GRadioButton_Paint,
	GRadioButton_OnDraw,
	GRadioButton_OnNcDraw,
	GRadioButton_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GRadioButton_MouseMove,
	GRadioButton_OnMouseMove,
	GRadioButton_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GRadioButton_LButtonPress,
	GRadioButton_OnLButtonPress,
	GRadioButton_OnNcLButtonPress,
	GRadioButton_LButtonRelease,
	GRadioButton_OnLButtonRelease,
	GRadioButton_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GRadioButton_RButtonPress,
	GRadioButton_OnRButtonPress,
	GRadioButton_OnNcRButtonPress,
	GRadioButton_RButtonRelease,
	GRadioButton_OnRButtonRelease,
	GRadioButton_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GRadioButton_KeyPress,
	GRadioButton_KeyRelease,
	GRadioButton_SetFocus,
	GRadioButton_KillFocus,
	GRadioButton_Timer,
	GRadioButton_User,
	GRadioButton_Char,
	GRadioButton_Close,
	GRadioButton_DeleteChild,
	GRadioButton_SetMemorySpace,
	GRadioButton_GetMemorySpace,
	GRadioButton_SetDrawForceStatus,
	GRadioButton_GetDrawForceStatus,
	GRadioButton_SetRedrawStatus,
	GRadioButton_GetRedrawStatus,
	GRadioButton_ClearDrawStatus,
	GRadioButton_AddDirtyRect,
	GRadioButton_SetPrevTimerObject,
	GRadioButton_GetPrevTimerObject,
	GRadioButton_SetNextTimerObject,
	GRadioButton_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GRadioButton_AddDirtyRectLayer,
	GRadioButton_SetDrawForceStatusLayer,
	GRadioButton_GetDrawForceStatusLayer,
	GRadioButton_SetRedrawStatusLayer,
	GRadioButton_GetRedrawStatusLayer,
	GRadioButton_SetLayerID,
	GRadioButton_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GRadioButton_HoldImageData,
	GRadioButton_GetImageData,
	GRadioButton_CleanImageData,
	GRadioButton_Active,
	GRadioButton_OnActive,
	GRadioButton_SetActiveStatus,
	GRadioButton_GetActiveStatus,

	GRadioButton_OnCreate,
	GRadioButton_PreDelete,
	GRadioButton_PreKeyPress,
	GRadioButton_PreKeyRelease,
	GRadioButton_OnUser,
	GRadioButton_PrePress,
	GRadioButton_PreRelease,
	GRadioButton_PrePaint,
	GRadioButton_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GRadioButton_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GRadioButton_OnUpdateDB,	/* GUIデータベース対応 */
	GRadioButton_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GRadioButton_CallBackMessage,
	GRadioButton_SetPrevBlinkControl,
	GRadioButton_GetPrevBlinkControl,
	GRadioButton_SetNextBlinkControl,
	GRadioButton_GetNextBlinkControl,
	GRadioButton_SetBlinkStatus,
	GRadioButton_GetBlinkStatus,
	GRadioButton_SetBlinkEnableStatus,
	GRadioButton_GetBlinkEnableStatus,
	GRadioButton_StartCaptionBlink,
	GRadioButton_StopCaptionBlink,
	GRadioButton_SetBlinkType,
	GRadioButton_GetBlinkType,
	GRadioButton_SetPrevScrollControl,
	GRadioButton_GetPrevScrollControl,
	GRadioButton_SetNextScrollControl,
	GRadioButton_GetNextScrollControl,
	GRadioButton_StartCaptionScroll,
	GRadioButton_StopCaptionScroll,
	GRadioButton_PauseCaptionScroll,
	GRadioButton_RestartCaptionScroll,
	GRadioButton_SetCaptionScrollStatus,
	GRadioButton_GetCaptionScrollStatus,
	GRadioButton_IsCaptionOutOfBounds,
	GRadioButton_SetCaptionScrollDelayTime,
	GRadioButton_GetCaptionScrollDelayTime,
	GRadioButton_SetCaptionScrollRefreshTime,
	GRadioButton_GetCaptionScrollRefreshTime,
	GRadioButton_SetCaptionScrollMovementValue,
	GRadioButton_GetCaptionScrollMovementValue,
	GRadioButton_SetCaptionScrollStartPosition,
	GRadioButton_GetCaptionScrollStartPosition,
	GRadioButton_SetCaptionScrollPosition,
	GRadioButton_GetCaptionScrollPosition,
	GRadioButton_IsCaptionScrollFinish,
	GRadioButton_SetCaptionScrollEnable,
	GRadioButton_GetCaptionScrollEnable,
	GRadioButton_UpdateScroll,
	GRadioButton_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GRadioButton_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GRadioButtonメソッド */
	GRadioButton_SetBorderID,
	GRadioButton_GetBorderID,
#ifndef __GDELETE_PROP_CAPTION__
	GRadioButton_SetFontID,
	GRadioButton_GetFontID,
	GRadioButton_SetStringID,
	GRadioButton_GetStringID,
	GRadioButton_SetCaption,
	GRadioButton_GetCaption,
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	GRadioButton_SetFocusColor,
	GRadioButton_GetFocusColor,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GRadioButton_SetDisableBoxColor,
	GRadioButton_GetDisableBoxColor,
	GRadioButton_SetDisableCaptionColor,
	GRadioButton_GetDisableCaptionColor,
#endif/* __GDELETE_PROP_ENABLE__ */
	GRadioButton_SetBoxColor,
	GRadioButton_GetBoxColor,
	GRadioButton_SetBoxSize,
	GRadioButton_GetBoxSize,
#ifndef __GDELETE_PROP_FOCUS__
	GRadioButton_SetFocusEffect,
	GRadioButton_GetFocusEffect,
#endif/* __GDELETE_PROP_FOCUS__ */
	GRadioButton_SetRadioGroup,
	GRadioButton_GetRadioGroup,
	GRadioButton_SetStatus,
	GRadioButton_GetStatus,
	GRadioButton_GetBoxRect,
	GRadioButton_DrawPoint,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GRadioButton関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GRadioButtonオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GRadioButton_VMT *GWGetGRadioButtonVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GRadioButtonオブジェクトのメモリを確保し、初期化を実施する。
 */
GRadioButton* GWNewGRadioButton( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GRadioButton *pNewObject;

/* 	pNewObject = (GRadioButton*)malloc(sizeof(GRadioButton)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GRadioButton*)GMMemoryAlloc( ucType, ucPlane, sizeof(GRadioButton));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GRadioButton) );

	GWInitGRadioButton( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GRadioButton* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GRadioButtonオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGRadioButton( GRadioButton* pSelf )
{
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

	((GBaseWindow*)pSelf)->usType = GRADIOBUTTON;

	pSelf->usRadioGroup = 0;

	pSelf->usBorderID	= 0;
#ifndef __GDELETE_PROP_CAPTION__
	pSelf->usFontID		= 0;
	pSelf->usStringID	= 0;
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	pSelf->ucFocusEffect = GFOCUS_EFFECT_CHG_COLOR;
#endif/* __GDELETE_PROP_FOCUS__ */
	pSelf->usBoxSize = 16;
#ifndef __GDELETE_PROP_FOCUS__
	pSelf->gcFocusColor	= 0;
#endif/* __GDELETE_PROP_FOCUS__ */
	pSelf->gcBoxColor = 0;
#ifndef __GDELETE_PROP_ENABLE__
	pSelf->gcDisableBoxColor = 0;
	pSelf->gcDisableCaptionColor = 0;
#endif/* __GDELETE_PROP_ENABLE__ */

#ifndef __GDELETE_PROP_CAPTION__
	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));
#endif/* __GDELETE_PROP_CAPTION__ */

	pSelf->ucStatus		= GRADIO_STATE_OFF;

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
 *						GRadioButtonでは、
 *							GM_SETSTATUS
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GRadioButton )
	GDef_GM_SETSTATUS( GRadioButton )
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
 *						GRadioButtonでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GRadioButton )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックスサイズ設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:チェックボックスサイズ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボックスのサイズを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetBoxSize( void * pSelf, unsigned short usBoxSize )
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
	if( ((GRadioButton*)pSelf)->usBoxSize == usBoxSize ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->usBoxSize = usBoxSize;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックスサイズ取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	ボックスサイズ
 *
 *	<description>	:	ボックスの設定サイズを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GRadioButton_GetBoxSize( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->usBoxSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ラジオグループ番号設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usRadioGroup; :ラジオグループ番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンのグループ番号を設定する。
 *						画面内にある同じグループ番号を持つラジオボタン
 *						コントロールは、排他動作を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetRadioGroup( void * pSelf, unsigned short usRadioGroup )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GRadioButton*)pSelf)->usRadioGroup = usRadioGroup;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ラジオグループ番号取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	ラジオグループ番号
 *
 *	<description>	:	ラジオボタンのグループ番号を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GRadioButton_GetRadioGroup( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->usRadioGroup;
}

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
void GRadioButton_SetBorderID( void * pSelf, unsigned short usID )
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
	if( ((GRadioButton*)pSelf)->usBorderID == usID ){
		return;
	}
#endif
	((GRadioButton*)pSelf)->usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	立体枠のリソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GRadioButton_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->usBorderID;
}

#ifndef __GDELETE_PROP_CAPTION__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)GRadioButton *pSelf;		:オブジェクト
 *						(i)unsined short usID;	:リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	GRadioButtonのフォントリソースIDを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GRadioButton*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
unsigned short GRadioButton_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->usFontID;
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
void GRadioButton_SetStringID( void * pSelf, unsigned short usID )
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
	if( ((GRadioButton*)pSelf)->usStringID == usID ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->usStringID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
unsigned short GRadioButton_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->usStringID;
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
 *						なお、文字色以外はすべて無効となる。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if( &((GRadioButton*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GRadioButton*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GRadioButton*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GRadioButton*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GRadioButton*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GRadioButton*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GRadioButton*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GRadioButton*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GRadioButton*)pSelf)->gcCaption = *pCaption;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *						なお、文字色以外はすべて無効な設定である。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCaption *GRadioButton_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GRadioButton*)pSelf)->gcCaption;
}
#endif/* __GDELETE_PROP_CAPTION__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:ボックス色
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボックス色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetBoxColor( void * pSelf, GColor gcColor )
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
	if( ((GRadioButton*)pSelf)->gcBoxColor == gcColor ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->gcBoxColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	ボックス色
 *
 *	<description>	:	ボックス色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GRadioButton_GetBoxColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->gcBoxColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:フォーカス時背景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLORの時の
 *						背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetFocusColor( void * pSelf, GColor gcColor )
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
	if( ((GRadioButton*)pSelf)->gcFocusColor == gcColor ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->gcFocusColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォーカス時背景色
 *
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLORの時の
 *						背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GRadioButton_GetFocusColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->gcFocusColor;
}
#endif/* __GDELETE_PROP_FOCUS__ */

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時文字色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:無効時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロール無効時の文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetDisableCaptionColor( void * pSelf, GColor gcColor )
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
	if( ((GRadioButton*)pSelf)->gcDisableCaptionColor == gcColor ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->gcDisableCaptionColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時文字色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	無効時文字色
 *
 *	<description>	:	コントロール無効時の文字色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GRadioButton_GetDisableCaptionColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->gcDisableCaptionColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時のボックス色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:ボックス色
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロール無効時のボックス色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetDisableBoxColor( void * pSelf, GColor gcColor )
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
	if( ((GRadioButton*)pSelf)->gcDisableBoxColor == gcColor ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->gcDisableBoxColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時ボックス色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	無効時ボックス色
 *
 *	<description>	:	コントロール無効時のボックス色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GRadioButton_GetDisableBoxColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->gcDisableBoxColor;
}
#endif/* __GDELETE_PROP_ENABLE__ */

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucFocusEffect;	:フォーカス時効果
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
void GRadioButton_SetFocusEffect( void * pSelf, unsigned char ucFocusEffect )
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
	if( ((GRadioButton*)pSelf)->ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->ucFocusEffect = ucFocusEffect;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_NON:			効果なし
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GRadioButton_GetFocusEffect( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->ucFocusEffect;
}
#endif/* __GDELETE_PROP_FOCUS__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GRadioButtonProperty*をキャス
 *											 トして渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGRadioButtonオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGRadioButtonProperty*にキャストしている。
 *						引数にはGRadioButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GRadioButton_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GRadioButtonProperty *pProperty;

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

	pProperty = (GRadioButtonProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	((GRadioButton*)pSelf)->usStringID = pProperty->usStringID;
	((GRadioButton*)pSelf)->usFontID = pProperty->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
	((GRadioButton*)pSelf)->usBorderID = pProperty->usBorderID;
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &((GRadioButton*)pSelf)->gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif/* __GDELETE_PROP_CAPTION__ */
	((GRadioButton*)pSelf)->usBoxSize = pProperty->usBoxSize;
	((GRadioButton*)pSelf)->usRadioGroup = pProperty->usRadioGroup;
	((GRadioButton*)pSelf)->gcBoxColor = pProperty->gcBoxColor;
#ifndef __GDELETE_PROP_FOCUS__
	((GRadioButton*)pSelf)->gcFocusColor = pProperty->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	((GRadioButton*)pSelf)->gcDisableBoxColor = pProperty->gcDisableBoxColor;
	((GRadioButton*)pSelf)->gcDisableCaptionColor = pProperty->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_FOCUS__
	((GRadioButton*)pSelf)->ucFocusEffect = pProperty->ucFocusEffect;
#endif/* __GDELETE_PROP_FOCUS__ */
	
#ifndef __GDELETE_PROP_SCROLL__
	((GControl*)pSelf)->gcsScroll.gcspProperty = pProperty->gcspProperty;
#endif/* __GDELETE_PROP_SCROLL__ */

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &((GControl*)pSelf)->gcbBlink,  &pProperty->gcbpProperty );

	if( GWGetVmt( GControl_VMT, pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
		if( pPanel != NULL ){
			GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, pSelf );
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
 *											 GRadioButtonProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GRadioButtonオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGRadioButtonProperty*にキャストしている。
 *						引数にはGRadioButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GRadioButtonProperty *pProperty;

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

	pProperty = (GRadioButtonProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = ((GRadioButton*)pSelf)->usStringID;
	pProperty->usFontID = ((GRadioButton*)pSelf)->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
	pProperty->usBorderID = ((GRadioButton*)pSelf)->usBorderID;
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &((GRadioButton*)pSelf)->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif/* __GDELETE_PROP_CAPTION__ */
	pProperty->usBoxSize = ((GRadioButton*)pSelf)->usBoxSize;
	pProperty->usRadioGroup = ((GRadioButton*)pSelf)->usRadioGroup;
	pProperty->gcBoxColor = ((GRadioButton*)pSelf)->gcBoxColor;
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->gcFocusColor = ((GRadioButton*)pSelf)->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableBoxColor = ((GRadioButton*)pSelf)->gcDisableBoxColor;
	pProperty->gcDisableCaptionColor = ((GRadioButton*)pSelf)->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->ucFocusEffect = ((GRadioButton*)pSelf)->ucFocusEffect;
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
 *	<description>	:	GRadioButtonオブジェクトのクライアント領域の
 *						描画処理を行う。
 *						動作設定および状態が不正な設定の場合は、OFF状態の
 *						表示になる。
 *						なお、キャプション情報の位置およびマージンは
 *						固定値となる。(左寄せ、中央、マージンすべて0) 
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_DrawControl(  void * pSelf, GWDC *pDC )
{
	GRect grClient;
	GRect grInside;
	GRect grCheckBoxRect;
	GRect grCaptionRect;
	GBorder gbBoxBorder;
	GCaption gcCaption;
	HGFONT hFont;
	HGDRAW hDraw;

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
	GWGetVmt( GRadioButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* キャプション文字列設定 */
#ifndef __GDELETE_PROP_CAPTION__
	hFont = GDSetSimpleFontResource( hDraw, ((GRadioButton*)pSelf)->usFontID );
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE 
			&& GWGetVmt( GRadioButton_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_CHG_COLOR ){
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GRadioButton*)pSelf)->gcFocusColor );
		GDDrawRect( hDraw, &grClient );
	}
#endif/* __GDELETE_PROP_FOCUS__ */

	/* ボックスおよびキャプションの領域取得 */
	GWGetVmt( GRadioButton_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	gbBoxBorder = *GRCLoadBorder( GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GRadioButton*)pSelf)->usBorderID );
#else /* _DISABLE_GLAYER_ */
	gbBoxBorder = *GRCLoadBorder( 1, 1, ((GRadioButton*)pSelf)->usBorderID );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
	GDDrawOvalBorder( hDraw, &grCheckBoxRect, &grInside, &gbBoxBorder, FALSE );

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
#ifndef __GDELETE_PROP_ENABLE__
	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE )
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GRadioButton*)pSelf)->gcDisableBoxColor );
	else
#endif/* __GDELETE_PROP_ENABLE__ */
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GRadioButton*)pSelf)->gcBoxColor );
	GDDrawOval( hDraw, &grInside );

	/* GRADIO_STATE_ON状態か確認 */
	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetStatus( pSelf ) == GRADIO_STATE_ON  
		|| GWGetVmt( GRadioButton_VMT, pSelf)->GetStatus( pSelf ) == GRADIO_STATE_ONSELECT ){ 
		GWGetVmt( GRadioButton_VMT, pSelf)->DrawPoint( pSelf, pDC, &grInside );
	}

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
	if( !( GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
		GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
		GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkStatus(pSelf) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
		if( GWGetVmt( GRadioButton_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE 
									&& ((GRadioButton*)pSelf)->usStringID != 0 ){
			gcCaption = ((GRadioButton*)pSelf)->gcCaption;
#ifndef __GDELETE_PROP_ENABLE__
			if( GWGetVmt( GRadioButton_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE )
				gcCaption.gcColor = ((GRadioButton*)pSelf)->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GRadioButton_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
										&gcCaption,GRCLoadString( ((GRadioButton*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grCaptionRect, &gcCaption, ((GRadioButton*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
		}
#ifndef __GDELETE_PROP_BLINK__
	}
#endif/* __GDELETE_PROP_BLINK__ */
	GFReleaseFont( hFont );
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkStatus(pSelf) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
#ifndef __GDELETE_PROP_CAPTION__
			hFont = GDSetSimpleFontResource( hDraw, ((GRadioButton*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GRadioButton*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GRadioButton_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
										&gcCaption, GRCLoadString( ((GRadioButton*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grCaptionRect, &gcCaption, ((GRadioButton*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
#endif/* __GDELETE_PROP_CAPTION__ */
		}else if( GWGetVmt( GRadioButton_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grCaptionRect );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

}
#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	CCRadioButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						直前状態がOFFの場合、GRADIO_STATE_OFFSELECT状態となる。
 *						既にGRADIO_STATE_ON状態なら変化しない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GRadioButton_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetStatus(pSelf) == GRADIO_STATE_OFF )
		GWGetVmt( GRadioButton_VMT, pSelf)->SetStatus( pSelf, GRADIO_STATE_OFFSELECT );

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
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GRadioButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *						直前の状態がGRADIO_STATE_OFFSELECTの場合、
 *						カーソル座標がクライアント範囲内なら
 *						GRADIO_STATE_ON状態となる。
 *						カーソル座標がクライアント範囲外なら
 *						GRADIO_STATE_OFF状態となる。
 *						既に、GRADIO_STATE_ON状態なら変化しない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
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

	/* クライアント領域取得 */
	if( GWGetVmt( GRadioButton_VMT, pSelf)->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		GWGetVmt( GRadioButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	}

	if( GRPointInRect( &gptPoint, &grClient ) == FALSE ){
		/* リリース位置がクライアント領域外 */
		if( GWGetVmt( GRadioButton_VMT, pSelf)->GetStatus(pSelf) == GRADIO_STATE_OFFSELECT )
			GWGetVmt( GRadioButton_VMT, pSelf)->SetStatus( pSelf, GRADIO_STATE_OFF );
	}else{
		/* リリース位置がクライアント領域内 */
		if( GWGetVmt( GRadioButton_VMT, pSelf)->GetStatus(pSelf) == GRADIO_STATE_OFFSELECT )
			GWGetVmt( GRadioButton_VMT, pSelf)->SetStatus( pSelf, GRADIO_STATE_ON );
	}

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
 *	<description>	:	GRadioButtonオブジェクトの状態を設定する。
 *						ucStatusは以下の値のいずれかを設定する。
 *						GRADIO_STATE_OFF:		OFF状態
 *						GRADIO_STATE_ON:		ON状態
 *						GRADIO_STATE_OFFSELECT:	OFF選択状態
 *						GRADIO_STATE_ONを設定した場合は、同じ画面内の他の
 *						ラジオボタンコントロールで同じグループ番号を設定し
 *						てあるコントロールをOFFにする。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *						範囲外の設定が行われた場合、強制変更は行わない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_SetStatus( void * pSelf, unsigned char ucStatus )
{
	GPanel *pParent;
	GBaseWindowList *pChildList;
	GBaseWindow *pChild;
	GRadioButton *pRadio;
	void *pvItem;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GRadioButton*)pSelf)->ucStatus == ucStatus ){
		return;
	}
#endif

	((GRadioButton*)pSelf)->ucStatus = ucStatus;
	if( ((GRadioButton*)pSelf)->ucStatus == GRADIO_STATE_ON ){
		pParent = (GPanel*)GWGetVmt( GRadioButton_VMT, pSelf )->GetParent( pSelf );
		if( pParent == NULL ){
			return;
		}
		pChildList = GWGetVmt( GPanel_VMT,pParent )->GetChildList( pParent );

		/* リストの検索位置を初期化 */
		if( (pvItem = FindFirstItemGBaseWindowList( pChildList )) != NULL ){
			/* リストの検索処理 */
			while( (pvItem = FindNextItemGBaseWindowList( pChildList, pvItem, &pChild )) != NULL  ){
				if( GWGetVmt( GBaseWindow_VMT,pChild )->GetType( pChild ) != GRADIOBUTTON ) continue;
				if( GWGetVmt( GRadioButton_VMT,pSelf )->GetID( pSelf ) == GWGetVmt( GBaseWindow_VMT,pChild )->GetID( pChild ) ) continue;
				pRadio = (GRadioButton*)pChild;
				if( GWGetVmt( GRadioButton_VMT,pSelf )->GetRadioGroup( pSelf ) != GWGetVmt( GRadioButton_VMT,pRadio )->GetRadioGroup( pRadio ) ) continue;
				GWGetVmt( GRadioButton_VMT,pRadio )->SetStatus( pRadio, GRADIO_STATE_OFF );
			}
		}
	}
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GRADIO_STATE_OFF:	OFF状態
 *						GRADIO_STATE_ON:	ON状態
 *						GRADIO_STATE_OFFSELECT:	OFF選択状態
 *						上記以外:	不定状態
 *
 *	<description>	:	GRadioButtonオブジェクトの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GRadioButton_GetStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GRadioButton*)pSelf)->ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス領域およびキャプション領域の矩形取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;			:描画コンテキスト
 *						(o)GRect *pBoxRect;	:ボックス矩形格納変数へのポインタ
 *						(o)GRect *pCaptionRect;:キャプション矩形格納変数
 *															へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンコントロール内のボックス矩形および
 *						キャプション矩形を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoxRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_GetBoxRect( void * pSelf, GWDC *pDC, GRect *pBoxRect, GRect *pCaptionRect )
{
	short usBoxSize;
	short nWidth;
	short nHeight;
	GRect grClient;
	GRect grBoxRect;
	unsigned char ucDirection = 0;/*	文字の読み方向 左 to 右*/
	HGDRAW hDraw;
	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );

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
#ifdef CHECK_PARAMETER
	if (pBoxRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaptionRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GRadioButton_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	nWidth = GWGetVmt( GRadioButton_VMT, pSelf)->GetWidth( pSelf );
	nHeight = GWGetVmt( GRadioButton_VMT, pSelf)->GetHeight( pSelf );
	usBoxSize = GWGetVmt( GRadioButton_VMT, pSelf)->GetBoxSize( pSelf );

	usBoxSize = (short)min( nWidth, usBoxSize );
	usBoxSize = (short)min( nHeight, usBoxSize );

	grBoxRect.nYmin = (short)(grClient.nYmin + (nHeight - usBoxSize) / 2);
	grBoxRect.nYmax = (short)(grBoxRect.nYmin + usBoxSize - 1);

	/* 文字の読み方向 */
	ucDirection = hDraw->hFont->pgfaAttribute->ucDirection;
	if(	ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){	
		grBoxRect.nXmin = (short)(grClient.nXmin + usBoxSize / 10);
		grBoxRect.nXmax = (short)(grBoxRect.nXmin + usBoxSize - 1);
	}else{
		grBoxRect.nXmax = (short)(grClient.nXmax - usBoxSize / 10);
		grBoxRect.nXmin = (short)(grBoxRect.nXmax - usBoxSize + 1);
	}

	if( pBoxRect ){
		*pBoxRect = grBoxRect;
	}

	if( pCaptionRect ){
		*pCaptionRect = grClient;
		if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
			pCaptionRect->nXmin = (short)(grBoxRect.nXmax + ( grBoxRect.nXmax - grBoxRect.nXmin ) / 10);
		}else{
			pCaptionRect->nXmax = (short)(grBoxRect.nXmin - ( grBoxRect.nXmax - grBoxRect.nXmin ) / 10);
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス内の中点描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;			:描画コンテキスト
 *						(i)GRect *pPointRect;	:中点矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンのボックス内に中点を描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GRadioButton_DrawPoint( void * pSelf, GWDC *pDC, GRect *pPointRect )
{
	GRect grOval;
	HGDRAW hDraw;
	long lOutSideWid;
	long lOutSideHei;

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
#ifdef CHECK_PARAMETER
	if (pPointRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	lOutSideWid = pPointRect->nXmax - pPointRect->nXmin;
	lOutSideHei = pPointRect->nYmax - pPointRect->nYmin;

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* 中点の外接矩形算出 */
	grOval.nXmin = (short)( pPointRect->nXmin + lOutSideWid / 4 );
	grOval.nXmax = (short)( pPointRect->nXmax - lOutSideWid / 4 );
	grOval.nYmin = (short)( pPointRect->nYmin + lOutSideHei / 4 );
	grOval.nYmax = (short)( pPointRect->nYmax - lOutSideHei / 4 );

	/* 中点描画 */
#ifndef __GDELETE_PROP_CAPTION__
	GDSetPenColor( hDraw, GWGetVmt( GRadioButton_VMT, pSelf)->GetCaption(pSelf)->gcColor );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GWGetVmt( GRadioButton_VMT, pSelf)->GetCaption(pSelf)->gcColor );
#else/* __GDELETE_PROP_CAPTION__ */
	GDSetPenColor( hDraw, 0 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, 0 );
#endif/* __GDELETE_PROP_CAPTION__ */
	GDDrawOval( hDraw, &grOval );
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
void GRadioButton_SetFocusStatus( void *pSelf, short fStatus )
{
#ifndef __GDELETE_PROP_FOCUS__
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetVmt( GRadioButton_VMT, pSelf)->GetFocusStatus( pSelf ) == fStatus ){
		return;
	}
#endif
	GWGetVmt( GRadioButton_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GRadioButton_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
#endif/* __GDELETE_PROP_FOCUS__ */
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
short GRadioButton_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GPoint gptSize;
	GRect grCheckBoxRect;	/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GRadioButton*)pSelf)->usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GWGetVmt( GRadioButton_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GRadioButton*)pSelf)->usStringID )  );
	if( grCaptionRect.nXmax - grCaptionRect.nXmin + 1 - ( ((GRadioButton*)pSelf)->gcCaption.nLeftMargin + ((GRadioButton*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grCaptionRect.nYmax - grCaptionRect.nYmin + 1 - ( ((GRadioButton*)pSelf)->gcCaption.nTopMargin + ((GRadioButton*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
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
short GRadioButton_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	short nStringWidth,nAreaWidth;
	GRect grCheckBoxRect;	/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/

	if( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GRadioButton*)pSelf)->usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GWGetVmt( GRadioButton_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( ((GRadioButton*)pSelf)->usStringID )  );
	nAreaWidth = (short)((grCaptionRect.nXmax - grCaptionRect.nXmin + 1) - ( ((GRadioButton*)pSelf)->gcCaption.nLeftMargin + ((GRadioButton*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GRadioButton*)pSelf)->gcCaption.ucHPosition ){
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


