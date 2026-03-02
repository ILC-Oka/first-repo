#include <stdlib.h>
#include <string.h>
#include <gcheckbox.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GCheckBox用関数テーブル
 *
 *	<description>	:	GCheckBoxおよびその親クラスで定義している関数
 *						テーブル構造体である。GCheckBoxおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GCheckBox_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GCheckBox_MessageProcedure,
	GCheckBox_CallBackMessageProcedure,
	GCheckBox_GetType,
	GCheckBox_GetID,
	GCheckBox_GetXPosition,
	GCheckBox_GetYPosition,
	GCheckBox_GetPosition,
	GCheckBox_GetWidth,
	GCheckBox_GetHeight,
	GCheckBox_GetSize,
	GCheckBox_SetBounds,
	GCheckBox_GetBounds,
	GCheckBox_CalcClientRect,
	GCheckBox_GetClientRect,
	GCheckBox_ClientToScreen,
	GCheckBox_GetStyle,
	GCheckBox_SetVisibleStatus,
	GCheckBox_GetVisibleStatus,
	GCheckBox_SetEnableStatus,
	GCheckBox_GetEnableStatus,
	GCheckBox_SetConsumableStatus,
	GCheckBox_GetConsumableStatus,
	GCheckBox_SetCaptionStatus,
	GCheckBox_GetCaptionStatus,
	GCheckBox_SetFocusStatus,
	GCheckBox_GetFocusStatus,
	GCheckBox_SetStyleStatus,
	GCheckBox_GetStyleStatus,
	GCheckBox_SetParent,
	GCheckBox_GetParent,
	GCheckBox_SetFocusInformation,
	GCheckBox_GetFocusInformation,
	GCheckBox_Create,
	GCheckBox_Delete,
	GCheckBox_ImportProperty,
	GCheckBox_ExportProperty,
	GCheckBox_Paint,
	GCheckBox_OnDraw,
	GCheckBox_OnNcDraw,
	GCheckBox_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GCheckBox_MouseMove,
	GCheckBox_OnMouseMove,
	GCheckBox_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GCheckBox_LButtonPress,
	GCheckBox_OnLButtonPress,
	GCheckBox_OnNcLButtonPress,
	GCheckBox_LButtonRelease,
	GCheckBox_OnLButtonRelease,
	GCheckBox_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GCheckBox_RButtonPress,
	GCheckBox_OnRButtonPress,
	GCheckBox_OnNcRButtonPress,
	GCheckBox_RButtonRelease,
	GCheckBox_OnRButtonRelease,
	GCheckBox_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GCheckBox_KeyPress,
	GCheckBox_KeyRelease,
	GCheckBox_SetFocus,
	GCheckBox_KillFocus,
	GCheckBox_Timer,
	GCheckBox_User,
	GCheckBox_Char,
	GCheckBox_Close,
	GCheckBox_DeleteChild,
	GCheckBox_SetMemorySpace,
	GCheckBox_GetMemorySpace,
	GCheckBox_SetDrawForceStatus,
	GCheckBox_GetDrawForceStatus,
	GCheckBox_SetRedrawStatus,
	GCheckBox_GetRedrawStatus,
	GCheckBox_ClearDrawStatus,
	GCheckBox_AddDirtyRect,
	GCheckBox_SetPrevTimerObject,
	GCheckBox_GetPrevTimerObject,
	GCheckBox_SetNextTimerObject,
	GCheckBox_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GCheckBox_AddDirtyRectLayer,
	GCheckBox_SetDrawForceStatusLayer,
	GCheckBox_GetDrawForceStatusLayer,
	GCheckBox_SetRedrawStatusLayer,
	GCheckBox_GetRedrawStatusLayer,
	GCheckBox_SetLayerID,
	GCheckBox_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GCheckBox_HoldImageData,
	GCheckBox_GetImageData,
	GCheckBox_CleanImageData,
	GCheckBox_Active,
	GCheckBox_OnActive,
	GCheckBox_SetActiveStatus,
	GCheckBox_GetActiveStatus,

	GCheckBox_OnCreate,
	GCheckBox_PreDelete,
	GCheckBox_PreKeyPress,
	GCheckBox_PreKeyRelease,
	GCheckBox_OnUser,
	GCheckBox_PrePress,
	GCheckBox_PreRelease,
	GCheckBox_PrePaint,
	GCheckBox_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GCheckBox_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GCheckBox_OnUpdateDB,	/* GUIデータベース対応 */
	GCheckBox_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GCheckBox_CallBackMessage,
	GCheckBox_SetPrevBlinkControl,
	GCheckBox_GetPrevBlinkControl,
	GCheckBox_SetNextBlinkControl,
	GCheckBox_GetNextBlinkControl,
	GCheckBox_SetBlinkStatus,
	GCheckBox_GetBlinkStatus,
	GCheckBox_SetBlinkEnableStatus,
	GCheckBox_GetBlinkEnableStatus,
	GCheckBox_StartCaptionBlink,
	GCheckBox_StopCaptionBlink,
	GCheckBox_SetBlinkType,
	GCheckBox_GetBlinkType,
	GCheckBox_SetPrevScrollControl,
	GCheckBox_GetPrevScrollControl,
	GCheckBox_SetNextScrollControl,
	GCheckBox_GetNextScrollControl,
	GCheckBox_StartCaptionScroll,
	GCheckBox_StopCaptionScroll,
	GCheckBox_PauseCaptionScroll,
	GCheckBox_RestartCaptionScroll,
	GCheckBox_SetCaptionScrollStatus,
	GCheckBox_GetCaptionScrollStatus,
	GCheckBox_IsCaptionOutOfBounds,
	GCheckBox_SetCaptionScrollDelayTime,
	GCheckBox_GetCaptionScrollDelayTime,
	GCheckBox_SetCaptionScrollRefreshTime,
	GCheckBox_GetCaptionScrollRefreshTime,
	GCheckBox_SetCaptionScrollMovementValue,
	GCheckBox_GetCaptionScrollMovementValue,
	GCheckBox_SetCaptionScrollStartPosition,
	GCheckBox_GetCaptionScrollStartPosition,
	GCheckBox_SetCaptionScrollPosition,
	GCheckBox_GetCaptionScrollPosition,
	GCheckBox_IsCaptionScrollFinish,
	GCheckBox_SetCaptionScrollEnable,
	GCheckBox_GetCaptionScrollEnable,
	GCheckBox_UpdateScroll,
	GCheckBox_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GCheckBox_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GCheckBoxメソッド */
	GCheckBox_SetBorderID,
	GCheckBox_GetBorderID,
#ifndef __GDELETE_PROP_CAPTION__
	GCheckBox_SetFontID,
	GCheckBox_GetFontID,
	GCheckBox_SetStringID,
	GCheckBox_GetStringID,
	GCheckBox_SetCaption,
	GCheckBox_GetCaption,
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	GCheckBox_SetFocusColor,
	GCheckBox_GetFocusColor,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GCheckBox_SetDisableBoxColor,
	GCheckBox_GetDisableCaptionColor,
	GCheckBox_SetDisableCaptionColor,
	GCheckBox_GetDisableBoxColor,
#endif/* __GDELETE_PROP_ENABLE__ */
	GCheckBox_SetBoxColor,
	GCheckBox_GetBoxColor,
	GCheckBox_SetBoxSize,
	GCheckBox_GetBoxSize,
#ifndef __GDELETE_PROP_FOCUS__
	GCheckBox_SetFocusEffect,
	GCheckBox_GetFocusEffect,
#endif/* __GDELETE_PROP_FOCUS__ */
	GCheckBox_SetStatus,
	GCheckBox_GetStatus,

	GCheckBox_GetBoxRect,
	GCheckBox_DrawCheck,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GCheckBox関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GCheckBoxオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GCheckBox_VMT *GWGetGCheckBoxVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GCheckBoxオブジェクトのメモリを確保し、初期化を実施する。
 */
GCheckBox* GWNewGCheckBox( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GCheckBox *pNewObject;

/* 	pNewObject = (GCheckBox*)malloc(sizeof(GCheckBox)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GCheckBox*)GMMemoryAlloc( ucType, ucPlane, sizeof(GCheckBox));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GCheckBox) );

	GWInitGCheckBox( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GCheckBox* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GCheckBoxオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGCheckBox( GCheckBox *  pSelf )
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

	((GBaseWindow*)pSelf)->usType = GCHECKBOX;

	pSelf->usBorderID	= 0;
#ifndef __GDELETE_PROP_CAPTION__
	pSelf->usFontID		= 0;
	pSelf->usStringID	= 0;
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	pSelf->ucFocusEffect = GFOCUS_EFFECT_CHG_COLOR;
	pSelf->gcFocusColor	= 0;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pSelf->gcDisableBoxColor = 0;
	pSelf->gcDisableCaptionColor = 0;
#endif/* __GDELETE_PROP_ENABLE__ */
	pSelf->usBoxSize = 16;
	pSelf->gcBoxColor = 0;

#ifndef __GDELETE_PROP_CAPTION__
	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));
#endif/* __GDELETE_PROP_CAPTION__ */

	pSelf->ucStatus		= GCHK_STATE_OFF;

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
 *						チェックボックスコントロールではGM_SETSTATEに
 *						対応する。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GCheckBox )
	GDef_GM_SETSTATUS( GCheckBox )
GInheritMP( GControl )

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
 *	<description>	:	コールバックイベントメッセージに対応する関数の呼び出しを行う。
 *						GCheckBoxでは無処理である。
 */
GClassCBMP( GCheckBox )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ボックスサイズ設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:チェックボックスサイズ
 *
 *	<return>		:	なし
 *
 *	<description>	:	チェックボックスサイズを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_SetBoxSize( void * pSelf, unsigned short usBoxSize )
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
	if( ((GCheckBox*)pSelf)->usBoxSize == usBoxSize ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->usBoxSize = usBoxSize;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ボックスサイズ取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						
 *	<return>		:	ボックスサイズ
 *
 *	<description>	:	チェックボックスサイズを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCheckBox_GetBoxSize( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->usBoxSize;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsined short usID;	:リソースID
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
void GCheckBox_SetBorderID( void * pSelf, unsigned short usID )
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
	if( ((GCheckBox*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						
 *	<return>		:	リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCheckBox_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->usBorderID;
}

#ifndef __GDELETE_PROP_CAPTION__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsined short usID;	:リソースID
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
void GCheckBox_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GCheckBox*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->usFontID = usID;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsined short usID;	:リソースID
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCheckBox_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->usFontID;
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
void GCheckBox_SetStringID( void * pSelf, unsigned short usID )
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
	if( ((GCheckBox*)pSelf)->usStringID == usID ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->usStringID = usID;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
unsigned short GCheckBox_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->usStringID;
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
 *	<description>	:	キャプション情報にpCaptionを設定する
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
void GCheckBox_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if( &((GCheckBox*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GCheckBox*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GCheckBox*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GCheckBox*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GCheckBox*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GCheckBox*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GCheckBox*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GCheckBox*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GCheckBox*)pSelf)->gcCaption = *pCaption;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
GCaption *GCheckBox_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GCheckBox*)pSelf)->gcCaption;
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
void GCheckBox_SetBoxColor( void * pSelf, GColor gcColor )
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
	if( ((GCheckBox*)pSelf)->gcBoxColor == gcColor ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->gcBoxColor = gcColor;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
GColor GCheckBox_GetBoxColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->gcBoxColor;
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
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLOR
 *						の時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_SetFocusColor( void *pSelf, GColor gcColor )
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
	if( ((GCheckBox*)pSelf)->gcFocusColor == gcColor ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->gcFocusColor = gcColor;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLOR
 *						の時の背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GCheckBox_GetFocusColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->gcFocusColor;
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
void GCheckBox_SetDisableCaptionColor( void * pSelf, GColor gcColor )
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
	if( ((GCheckBox*)pSelf)->gcDisableCaptionColor == gcColor ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->gcDisableCaptionColor = gcColor;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
GColor GCheckBox_GetDisableCaptionColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->gcDisableCaptionColor;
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
void GCheckBox_SetDisableBoxColor( void * pSelf, GColor gcColor )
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
	if( ((GCheckBox*)pSelf)->gcDisableBoxColor == gcColor ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->gcDisableBoxColor = gcColor;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
GColor GCheckBox_GetDisableBoxColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->gcDisableBoxColor;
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
void GCheckBox_SetFocusEffect( void * pSelf, unsigned char ucFocusEffect )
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
	if( ((GCheckBox*)pSelf)->ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->ucFocusEffect = ucFocusEffect;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	フォーカス時効果の設定を取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GCheckBox_GetFocusEffect( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->ucFocusEffect;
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
 *											 GCheckBoxProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCheckBoxオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCheckBoxProperty*にキャストしている。
 *						引数にはGCheckBoxProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCheckBox_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GCheckBoxProperty *pProperty;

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

	pProperty = (GCheckBoxProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	((GCheckBox*)pSelf)->usStringID = pProperty->usStringID;
	((GCheckBox*)pSelf)->usFontID = pProperty->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
	((GCheckBox*)pSelf)->usBorderID = pProperty->usBorderID;

#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &((GCheckBox*)pSelf)->gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	((GCheckBox*)pSelf)->ucFocusEffect = pProperty->ucFocusEffect;
	((GCheckBox*)pSelf)->gcFocusColor = pProperty->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	((GCheckBox*)pSelf)->gcDisableBoxColor = pProperty->gcDisableBoxColor;
#endif/* __GDELETE_PROP_ENABLE__ */
	((GCheckBox*)pSelf)->usBoxSize = pProperty->usBoxSize;
	((GCheckBox*)pSelf)->gcBoxColor = pProperty->gcBoxColor;
#ifndef __GDELETE_PROP_ENABLE__
	((GCheckBox*)pSelf)->gcDisableCaptionColor = pProperty->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */

#ifndef __GDELETE_PROP_SCROLL__
	((GControl*)pSelf)->gcsScroll.gcspProperty = pProperty->gcspProperty;
#endif/* __GDELETE_PROP_SCROLL__ */

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &((GControl*)pSelf)->gcbBlink,  &pProperty->gcbpProperty );
#endif/* __GDELETE_PROP_BLINK__ */

	if( GWGetVmt( GControl_VMT, pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
		if( pPanel != NULL ){
			GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, pSelf );
		}
	}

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
 *											 GCheckBoxProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCheckBoxオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCheckBoxProperty*にキャストしている。
 *						引数にはGCheckBoxProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GCheckBoxProperty *pProperty;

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

	pProperty = (GCheckBoxProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = ((GCheckBox*)pSelf)->usStringID;
	pProperty->usFontID = ((GCheckBox*)pSelf)->usFontID;
#endif/* __GDELETE_PROP_CAPTION__ */
	pProperty->usBorderID = ((GCheckBox*)pSelf)->usBorderID;

#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &((GCheckBox*)pSelf)->gcCaption, sizeof(GCaption) );
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	pProperty->ucFocusEffect = ((GCheckBox*)pSelf)->ucFocusEffect;
	pProperty->gcFocusColor = ((GCheckBox*)pSelf)->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableBoxColor = ((GCheckBox*)pSelf)->gcDisableBoxColor;
#endif/* __GDELETE_PROP_ENABLE__ */
	pProperty->usBoxSize = ((GCheckBox*)pSelf)->usBoxSize;
	pProperty->gcBoxColor = ((GCheckBox*)pSelf)->gcBoxColor;
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableCaptionColor = ((GCheckBox*)pSelf)->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */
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
 *	<description>	:	GCheckBoxオブジェクトのクライアント領域の
 *						描画処理を行う。
 *						動作設定および状態が不正な設定の場合は、OFF状態
 *						の表示になる。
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
void GCheckBox_DrawControl(  void * pSelf, GWDC *pDC )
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
	if( GWGetVmt( GCheckBox_VMT, pSelf)->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		GWGetVmt( GCheckBox_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	}

	/* キャプション文字列設定 */
#ifndef __GDELETE_PROP_CAPTION__
	hFont = GDSetSimpleFontResource( hDraw, ((GCheckBox*)pSelf)->usFontID );
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_FOCUS__
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE 
		&& GWGetVmt( GCheckBox_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_CHG_COLOR){
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GCheckBox*)pSelf)->gcFocusColor );
		GDDrawRect( hDraw, &grClient );
	}
#endif/* __GDELETE_PROP_FOCUS__ */

	GWGetVmt( GCheckBox_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	gbBoxBorder = *GRCLoadBorder( GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
									((GBaseWindow*)pSelf)->usLayerID,
									((GCheckBox*)pSelf)->usBorderID );
#else /* _DISABLE_GLAYER_ */
	gbBoxBorder = *GRCLoadBorder( 1, 1,((GCheckBox*)pSelf)->usBorderID );

#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
	GDDrawRectBorder( hDraw, &grCheckBoxRect, &grInside, &gbBoxBorder, FALSE );

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
#ifndef __GDELETE_PROP_ENABLE__
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE )
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GCheckBox*)pSelf)->gcDisableBoxColor );
	else
#endif/* __GDELETE_PROP_ENABLE__ */
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GCheckBox*)pSelf)->gcBoxColor );
	GDDrawRect( hDraw, &grInside );

	/* GRADIO_STATE_ON状態か確認 */
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GCHK_STATE_ON 
			|| GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GCHK_STATE_ONSELECT ){
		GWGetVmt( GCheckBox_VMT, pSelf)->DrawCheck( pSelf, pDC, &grInside );
	}

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション文字列表示 */
/* 2004.10.21 H.Matsuo ブリンク(文字表示/非表示切替)が行われない件に対応>> */
#ifndef __GDELETE_PROP_BLINK__
	if( !( GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
		GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
		GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
/* 2004.10.21 H.Matsuo ブリンク(文字表示/非表示切替)が行われない件に対応<< */
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE 
									&& ((GCheckBox*)pSelf)->usStringID != 0 ){
		gcCaption = ((GCheckBox*)pSelf)->gcCaption;
#ifndef __GDELETE_PROP_ENABLE__
		if( GWGetVmt( GCheckBox_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE )
			gcCaption.gcColor = ((GCheckBox*)pSelf)->gcDisableCaptionColor;
#endif/* __GDELETE_PROP_ENABLE__ */
		GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
		if( GWGetVmt( GCheckBox_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
			GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
									&gcCaption,GRCLoadString( ((GCheckBox*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
		}else{
#endif/* __GDELETE_PROP_SCROLL__ */
			GDDrawCaptionStringResource( hDraw, &grCaptionRect, &gcCaption, ((GCheckBox*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
		}
#endif/* __GDELETE_PROP_SCROLL__ */
	}
	GFReleaseFont( hFont );
#endif/* __GDELETE_PROP_CAPTION__ */

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkStatus(pSelf) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
#ifndef __GDELETE_PROP_CAPTION__
			hFont = GDSetSimpleFontResource( hDraw, ((GCheckBox*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GCheckBox*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GCheckBox_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
										&gcCaption, GRCLoadString( ((GCheckBox*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grCaptionRect, &gcCaption, ((GCheckBox*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
#endif/* __GDELETE_PROP_CAPTION__ */
		}else if( GWGetVmt( GCheckBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grCaptionRect );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
/* 2004.10.21 H.Matsuo ブリンク(文字表示/非表示切替)が行われない件に対応>> */
#ifndef __GDELETE_PROP_BLINK__
	}
#endif/* __GDELETE_PROP_BLINK__ */
/* 2004.10.21 H.Matsuo ブリンク(文字表示/非表示切替)が行われない件に対応<< */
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
 *	<description>	:	GCheckBoxオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						直前状態がGCHK_STATE_OFFの場合、
 *						GCHK_STATE_OFFSELECT状態となる。
 *						直前状態がGCHK_STATE_ONの場合、
 *						GCHK_STATE_ONSELECT状態となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCheckBox_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_OFF )
		GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf,GBTN_STATE_OFFSELECT );
	else if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus(pSelf) == GBTN_STATE_ON )
		GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf,GBTN_STATE_ONSELECT );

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
 *	<description>	:	GCheckBoxオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *						直前の状態がGCHK_STATE_OFFSELECTの場合、
 *						カーソル座標がクライアント範囲内なら
 *						GCHK_STATE_ON状態となる。
 *						カーソル座標がクライアント範囲外なら
 *						GCHK_STATE_OFF状態となる。
 *						直前の状態がGCHK_STATE_ONSELECTの場合、
 *						カーソル座標がクライアント範囲内なら
 *						GCHK_STATE_OFF状態となる。
 *						カーソル座標がクライアント範囲外なら
 *						GCHK_STATE_ON状態となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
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
	if( GWGetVmt( GCheckBox_VMT, pSelf)->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		GWGetVmt( GCheckBox_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	}

	if( GRPointInRect( &gptPoint, &grClient ) == FALSE ){
		/* リリース位置がクライアント領域外 */
		if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GBTN_STATE_OFFSELECT )
			GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
		else if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GBTN_STATE_ONSELECT )
			GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ON );
	}else{
		/* リリース位置がクライアント領域内 */
		if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GBTN_STATE_OFFSELECT )
			GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_ON );
		else if( GWGetVmt( GCheckBox_VMT, pSelf)->GetStatus( pSelf ) == GBTN_STATE_ONSELECT )
			GWGetVmt( GCheckBox_VMT, pSelf)->SetStatus( pSelf, GBTN_STATE_OFF );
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
 *	<description>	:	GCheckBoxオブジェクトの状態を設定する。
 *						ucStatusは以下の値のいずれかを設定する。
 *						GCHK_STATE_OFF:		OFF状態
 *						GCHK_STATE_ON:		ON状態
 *						GCHK_STATE_OFFSELECT:	OFF選択状態
 *						GCHK_STATE_ONSELECT:	ON選択状態
 *						範囲外の設定が行われた場合、強制変更は行わない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_SetStatus( void * pSelf, unsigned char ucStatus )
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
	if( ((GCheckBox*)pSelf)->ucStatus == ucStatus ){
		return;
	}
#endif

	((GCheckBox*)pSelf)->ucStatus = ucStatus;
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GCHK_STATE_OFF:	OFF状態
 *						GCHK_STATE_ON:	ON状態
 *						GCHK_STATE_OFFSELECT:	OFF選択状態
 *						GCHK_STATE_ONSELECT:	ON選択状態
 *						上記以外:	不定状態
 *
 *	<description>	:	GCheckBoxオブジェクトの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GCheckBox_GetStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GCheckBox*)pSelf)->ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス領域およびキャプション領域の矩形取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;			:描画コンテキスト
 *						(i)GRect *pBoxRect;	:ボックス矩形格納変数へのポインタ
 *						(i)GRect *pCaptionRect;:キャプション矩形格納変数
 *															へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCCheckBox内のボックス矩形および
 *						キャプション矩形を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCheckBoxRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_GetBoxRect( void * pSelf, GWDC *pDC, GRect *pCheckBoxRect, GRect *pCaptionRect )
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
	if (pCheckBoxRect == NULL) {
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
	/* クライアント領域取得 */
	GWGetVmt( GCheckBox_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	nWidth = GWGetVmt( GCheckBox_VMT, pSelf)->GetWidth( pSelf );
	nHeight = GWGetVmt( GCheckBox_VMT, pSelf)->GetHeight( pSelf );
	usBoxSize = GWGetVmt( GCheckBox_VMT, pSelf)->GetBoxSize( pSelf );

	usBoxSize = (short)min( nWidth, usBoxSize );
	usBoxSize = (short)min( nHeight, usBoxSize );

	grBoxRect.nYmin = (short)(grClient.nYmin + (nHeight - usBoxSize) / 2);
	grBoxRect.nYmax = (short)(grBoxRect.nYmin + usBoxSize - 1);


	/* 文字の読み方向 >>*/
	ucDirection = hDraw->hFont->pgfaAttribute->ucDirection;
	
	if(	ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){	
		grBoxRect.nXmin = (short)(grClient.nXmin + usBoxSize / 10);
		grBoxRect.nXmax = (short)(grBoxRect.nXmin + usBoxSize - 1);
	}else{
		grBoxRect.nXmax = (short)(grClient.nXmax - usBoxSize / 10);
		grBoxRect.nXmin = (short)(grBoxRect.nXmax - usBoxSize + 1);
	}

	if( pCheckBoxRect ){
		*pCheckBoxRect = grBoxRect;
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
 *	<summary>		:	ボックス内のチェック描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;			:描画コンテキスト
 *						(i)GRect *pPointRect;	:チェック矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCCheckBoxのボックス内にチェックを描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						grCheckRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCheckBox_DrawCheck( void * pSelf, GWDC *pDC, GRect *grCheckRect )
{
	GPoly plCheck;
	GPoint pts[6];
	long lWidth;
	long lHeight;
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
#ifdef CHECK_PARAMETER
	if (grCheckRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* 頂点の設定 */
	lWidth = (long)grCheckRect->nXmax - (long)grCheckRect->nXmin;
	lHeight = (long)grCheckRect->nYmax - (long)grCheckRect->nYmin;

	if( lWidth <= 2 || lHeight <= 2 ){
#ifndef __GDELETE_PROP_CAPTION__
		GDSetPenColor( hDraw, GWGetVmt( GCheckBox_VMT, pSelf)->GetCaption(pSelf)->gcColor );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GWGetVmt( GCheckBox_VMT, pSelf)->GetCaption(pSelf)->gcColor );
#else/* __GDELETE_PROP_CAPTION__ */
		GDSetPenColor( hDraw, 0 );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, 0 );
#endif/* __GDELETE_PROP_CAPTION__ */
		GDDrawRect( hDraw, grCheckRect );
	}else{
		plCheck.nNumPoints = 6;
		plCheck.grBounds  = *grCheckRect;

		pts[0].nX = (short)(grCheckRect->nXmin + lWidth * 4 / 27);
		pts[0].nY = (short)(grCheckRect->nYmin + ( lHeight * 3 / 9 ));

		pts[1].nX = pts[0].nX;
		pts[1].nY = (short)(grCheckRect->nYmin + ( lHeight * 16 / 27 ));

		pts[2].nX = (short)(grCheckRect->nXmin + ( lWidth * 4 / 9 ));
		pts[2].nY = (short)(grCheckRect->nYmin + ( lHeight * 17 / 18 ));

		pts[3].nX = (short)(grCheckRect->nXmin + ( lWidth * 17 / 18 ));
		pts[3].nY = (short)(grCheckRect->nYmin + ( lHeight * 8 / 18 ));;

		pts[4].nX = pts[3].nX;
		pts[4].nY = (short)(grCheckRect->nYmin + ( lHeight * 3 / 18 ));

		pts[5].nX = pts[2].nX;
		pts[5].nY = (short)(grCheckRect->nYmin + ( lHeight * 11 / 18 ));
		plCheck.pgptPoints = pts;

		/* チェック描画 */
#ifndef __GDELETE_PROP_CAPTION__
		GDSetPenColor( hDraw, GWGetVmt( GCheckBox_VMT, pSelf)->GetCaption(pSelf)->gcColor );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GWGetVmt( GCheckBox_VMT, pSelf)->GetCaption(pSelf)->gcColor );
#else/* __GDELETE_PROP_CAPTION__ */
		GDSetPenColor( hDraw, 0 );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, 0 );
#endif/* __GDELETE_PROP_CAPTION__ */
		GDDrawPoly( hDraw, &plCheck );
	}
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
void GCheckBox_SetFocusStatus( void *pSelf, short fStatus )
{
#ifndef __GDELETE_PROP_FOCUS__
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetVmt( GCheckBox_VMT, pSelf)->GetFocusStatus( pSelf ) == fStatus ){
		return;
	}
#endif
	GWGetVmt( GCheckBox_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCheckBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
short GCheckBox_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GPoint gptSize;
	GRect grCheckBoxRect;	/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GCheckBox*)pSelf)->usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GWGetVmt( GCheckBox_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GCheckBox*)pSelf)->usStringID )  );
	if( grCaptionRect.nXmax - grCaptionRect.nXmin + 1 - ( ((GCheckBox*)pSelf)->gcCaption.nLeftMargin + ((GCheckBox*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grCaptionRect.nYmax - grCaptionRect.nYmin + 1 - ( ((GCheckBox*)pSelf)->gcCaption.nTopMargin + ((GCheckBox*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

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
short GCheckBox_IsCaptionScrollFinish( void *pSelf )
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
	hFont = GDSetSimpleFontResource( hDraw, ((GCheckBox*)pSelf)->usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GWGetVmt( GCheckBox_VMT, pSelf)->GetBoxRect( pSelf, pDC, &grCheckBoxRect, &grCaptionRect );

	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( ((GCheckBox*)pSelf)->usStringID )  );
	nAreaWidth = (short)((grCaptionRect.nXmax - grCaptionRect.nXmin + 1) - ( ((GCheckBox*)pSelf)->gcCaption.nLeftMargin + ((GCheckBox*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GCheckBox*)pSelf)->gcCaption.ucHPosition ){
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
