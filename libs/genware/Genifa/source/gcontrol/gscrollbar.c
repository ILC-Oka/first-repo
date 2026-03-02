#include <stdlib.h>
#include <string.h>
#include "gscrollbar.h"
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GScrollBar用関数テーブル
 *
 *	<description>	:	GScrollBarおよびその親クラスで定義している関数
 *						テーブル構造体である。GScrollBarおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GScrollBar_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GScrollBar_MessageProcedure,
	GScrollBar_CallBackMessageProcedure,
	GScrollBar_GetType,
	GScrollBar_GetID,
	GScrollBar_GetXPosition,
	GScrollBar_GetYPosition,
	GScrollBar_GetPosition,
	GScrollBar_GetWidth,
	GScrollBar_GetHeight,
	GScrollBar_GetSize,
	GScrollBar_SetBounds,
	GScrollBar_GetBounds,
	GScrollBar_CalcClientRect,
	GScrollBar_GetClientRect,
	GScrollBar_ClientToScreen,
	GScrollBar_GetStyle,
	GScrollBar_SetVisibleStatus,
	GScrollBar_GetVisibleStatus,
	GScrollBar_SetEnableStatus,
	GScrollBar_GetEnableStatus,
	GScrollBar_SetConsumableStatus,
	GScrollBar_GetConsumableStatus,
	GScrollBar_SetCaptionStatus,
	GScrollBar_GetCaptionStatus,
	GScrollBar_SetFocusStatus,
	GScrollBar_GetFocusStatus,
	GScrollBar_SetStyleStatus,
	GScrollBar_GetStyleStatus,
	GScrollBar_SetParent,
	GScrollBar_GetParent,
	GScrollBar_SetFocusInformation,
	GScrollBar_GetFocusInformation,
	GScrollBar_Create,
	GScrollBar_Delete,
	GScrollBar_ImportProperty,
	GScrollBar_ExportProperty,
	GScrollBar_Paint,
	GScrollBar_OnDraw,
	GScrollBar_OnNcDraw,
	GScrollBar_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GScrollBar_MouseMove,
	GScrollBar_OnMouseMove,
	GScrollBar_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GScrollBar_LButtonPress,
	GScrollBar_OnLButtonPress,
	GScrollBar_OnNcLButtonPress,
	GScrollBar_LButtonRelease,
	GScrollBar_OnLButtonRelease,
	GScrollBar_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GScrollBar_RButtonPress,
	GScrollBar_OnRButtonPress,
	GScrollBar_OnNcRButtonPress,
	GScrollBar_RButtonRelease,
	GScrollBar_OnRButtonRelease,
	GScrollBar_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GScrollBar_KeyPress,
	GScrollBar_KeyRelease,
	GScrollBar_SetFocus,
	GScrollBar_KillFocus,
	GScrollBar_Timer,
	GScrollBar_User,
	GScrollBar_Char,
	GScrollBar_Close,
	GScrollBar_DeleteChild,
	GScrollBar_SetMemorySpace,
	GScrollBar_GetMemorySpace,
	GScrollBar_SetDrawForceStatus,
	GScrollBar_GetDrawForceStatus,
	GScrollBar_SetRedrawStatus,
	GScrollBar_GetRedrawStatus,
	GScrollBar_ClearDrawStatus,
	GScrollBar_AddDirtyRect,
	GScrollBar_SetPrevTimerObject,
	GScrollBar_GetPrevTimerObject,
	GScrollBar_SetNextTimerObject,
	GScrollBar_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GScrollBar_AddDirtyRectLayer,
	GScrollBar_SetDrawForceStatusLayer,
	GScrollBar_GetDrawForceStatusLayer,
	GScrollBar_SetRedrawStatusLayer,
	GScrollBar_GetRedrawStatusLayer,
	GScrollBar_SetLayerID,
	GScrollBar_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GScrollBar_HoldImageData,
	GScrollBar_GetImageData,
	GScrollBar_CleanImageData,
	GScrollBar_Active,
	GScrollBar_OnActive,
	GScrollBar_SetActiveStatus,
	GScrollBar_GetActiveStatus,

	GScrollBar_OnCreate,
	GScrollBar_PreDelete,
	GScrollBar_PreKeyPress,
	GScrollBar_PreKeyRelease,
	GScrollBar_OnUser,
	GScrollBar_PrePress,
	GScrollBar_PreRelease,
	GScrollBar_PrePaint,
	GScrollBar_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GScrollBar_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GScrollBar_OnUpdateDB,	/* GUIデータベース対応 */
	GScrollBar_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GScrollBar_CallBackMessage,
	GScrollBar_SetPrevBlinkControl,
	GScrollBar_GetPrevBlinkControl,
	GScrollBar_SetNextBlinkControl,
	GScrollBar_GetNextBlinkControl,
	GScrollBar_SetBlinkStatus,
	GScrollBar_GetBlinkStatus,
	GScrollBar_SetBlinkEnableStatus,
	GScrollBar_GetBlinkEnableStatus,
	GScrollBar_StartCaptionBlink,
	GScrollBar_StopCaptionBlink,
	GScrollBar_SetBlinkType,
	GScrollBar_GetBlinkType,
	GScrollBar_SetPrevScrollControl,
	GScrollBar_GetPrevScrollControl,
	GScrollBar_SetNextScrollControl,
	GScrollBar_GetNextScrollControl,
	GScrollBar_StartCaptionScroll,
	GScrollBar_StopCaptionScroll,
	GScrollBar_PauseCaptionScroll,
	GScrollBar_RestartCaptionScroll,
	GScrollBar_SetCaptionScrollStatus,
	GScrollBar_GetCaptionScrollStatus,
	GScrollBar_IsCaptionOutOfBounds,
	GScrollBar_SetCaptionScrollDelayTime,
	GScrollBar_GetCaptionScrollDelayTime,
	GScrollBar_SetCaptionScrollRefreshTime,
	GScrollBar_GetCaptionScrollRefreshTime,
	GScrollBar_SetCaptionScrollMovementValue,
	GScrollBar_GetCaptionScrollMovementValue,
	GScrollBar_SetCaptionScrollStartPosition,
	GScrollBar_GetCaptionScrollStartPosition,
	GScrollBar_SetCaptionScrollPosition,
	GScrollBar_GetCaptionScrollPosition,
	GScrollBar_IsCaptionScrollFinish,
	GScrollBar_SetCaptionScrollEnable,
	GScrollBar_GetCaptionScrollEnable,
	GScrollBar_UpdateScroll,
	GScrollBar_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GScrollBar_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GScrollBarメソッド */
	GScrollBar_SetScrollPosition,
	GScrollBar_GetScrollPosition,
	GScrollBar_SetRange,
	GScrollBar_GetRange,
	GScrollBar_DrawArrowMark,
	GScrollBar_GetScrollPartsRect,
	GScrollBar_GetPart,
#ifndef __GDELETE_PROP_BORDER__
	GScrollBar_SetBorderID,
	GScrollBar_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GScrollBar_SetScrollButtonColor,
	GScrollBar_GetScrollButtonColor,
	GScrollBar_SetScrollBarColor,
	GScrollBar_GetScrollBarColor,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GScrollBar関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GScrollBarオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用します。
 */
const GScrollBar_VMT *GWGetGScrollBarVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GScrollBarオブジェクトのメモリを確保し、初期化を実施する。
 */
GScrollBar* GWNewGScrollBar( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GScrollBar *pNewObject;

/* 	pNewObject = (GScrollBar*)malloc(sizeof(GScrollBar)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GScrollBar*)GMMemoryAlloc( ucType, ucPlane, sizeof(GScrollBar));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GScrollBar) );

	GWInitGScrollBar( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GScrollBar* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GScrollBarオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGScrollBar( GScrollBar* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSCROLLBAR;
	pSelf->gcScrollButtonColor = 0;
	pSelf->gcScrollBarColor = 0;
	pSelf->lMin = 0;
	pSelf->lMax = 0;
	pSelf->lPos = 0;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ。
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
 *						GScrollBarでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GScrollBar )
GInheritMP( GControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ。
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
 *						GScrollBarでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GScrollBar )
GEndClassCBMP()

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
void GScrollBar_SetBorderID( void *pSelf, unsigned short usID )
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
	if( ((GScrollBar*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GScrollBar*)pSelf)->usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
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
unsigned short GScrollBar_GetBorderID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBar*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:スクロールボタン色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールボタン色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_SetScrollButtonColor( void *pSelf, GColor gcColor )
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
	if( ((GScrollBar*)pSelf)->gcScrollButtonColor == gcColor ){
		return;
	}
#endif

	((GScrollBar*)pSelf)->gcScrollButtonColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールボタン色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScrollBar_GetScrollButtonColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return((GScrollBar*)pSelf)->gcScrollButtonColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:スクロールバー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_SetScrollBarColor( void *pSelf, GColor gcColor )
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
	if( ((GScrollBar*)pSelf)->gcScrollBarColor == gcColor ){
		return;
	}
#endif

	((GScrollBar*)pSelf)->gcScrollBarColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールバー色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScrollBar_GetScrollBarColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return((GScrollBar*)pSelf)->gcScrollBarColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー範囲設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lMin;	:最小値
 *						(i)long lMax;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの範囲を設定する。
 *						最小値と最大値の設定が逆転している場合は、
 *						入れ替える。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_SetRange( void * pSelf, long lMin, long lMax )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GScrollBar*)pSelf)->lMin = min( lMin, lMax);
	((GScrollBar*)pSelf)->lMax = max( lMin, lMax);

	/* 現在位置設定 */
	GWGetVmt( GScrollBar_VMT, pSelf)->SetScrollPosition( pSelf, ((GScrollBar*)pSelf)->lPos );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー範囲取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)long *pMin;	:最小値格納変数へのポインタ
 *						(o)long *pMax;	:最大値格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの範囲を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						lMinがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						lMaxがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_GetRange( void * pSelf, long *lMin, long *lMax )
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
	if (lMin == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (lMax == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*lMin = ((GScrollBar*)pSelf)->lMin;
	*lMax = ((GScrollBar*)pSelf)->lMax;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー現在位置設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lPosition;	:現在位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの現在位置を設定する。
 *						最大値および最小値の範囲を超える値を設定した場合、
 *						最大値および最小値に設定される。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_SetScrollPosition( void * pSelf, long lPosition )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GScrollBar*)pSelf)->lPos = max( ((GScrollBar*)pSelf)->lMin,lPosition);
	((GScrollBar*)pSelf)->lPos = min( ((GScrollBar*)pSelf)->lMax,((GScrollBar*)pSelf)->lPos);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー現在位置取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在位置
 *
 *	<description>	:	スクロールバーの現在位置を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
long GScrollBar_GetScrollPosition( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBar*)pSelf)->lPos;
}

/*
 *	<summary>		:	プロパティ設定の取り込み。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGScrollBarオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarProperty*にキャストしている。
 *						引数にはGScrollBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.00          関数作成
 *
 *						1.64('07.06.16)	K. Hara
 *							- スクロールバー位置(lPos)が最大値(lMax)/最小値(lMin)
 *							  の範囲外になってしまう条件があるので、必ず最小値(lMin)
 *							  で初期化するようにした
 *
 */
short GScrollBar_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GScrollBarProperty *pProperty;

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

	pProperty = (GScrollBarProperty*)pImport;

#ifndef __GDELETE_PROP_BORDER__
	((GScrollBar*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	((GScrollBar*)pSelf)->gcScrollButtonColor = pProperty->gcScrollButtonColor;
	((GScrollBar*)pSelf)->gcScrollBarColor = pProperty->gcScrollBarColor;

	((GScrollBar*)pSelf)->lMin = min(pProperty->lMin,pProperty->lMax);
	((GScrollBar*)pSelf)->lMax = max(pProperty->lMin,pProperty->lMax);
	((GScrollBar*)pSelf)->lPos = ((GScrollBar*)pSelf)->lMin;	/* スクロール位置を最小値で初期化 */

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出。(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GScrollBarオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarProperty*にキャストしている。
 *						引数にはGScrollBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GScrollBarProperty *pProperty;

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

	pProperty = (GScrollBarProperty*)pExport;

#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GScrollBar*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	pProperty->gcScrollButtonColor = ((GScrollBar*)pSelf)->gcScrollButtonColor;
	
	pProperty->gcScrollBarColor = ((GScrollBar*)pSelf)->gcScrollBarColor;

	pProperty->lMin = ((GScrollBar*)pSelf)->lMin;
	pProperty->lMax = ((GScrollBar*)pSelf)->lMax;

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
 *	<description>	:	GScrollBarオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_DrawControl(  void * pSelf, GWDC *pDC )
{
	GRect grClient;
	GRect grInside;
	GRect grPrevButton;
	GRect grNextButton;
	GRect grBar;
#ifndef __GDELETE_PROP_BORDER__
	GBorder gbScroll;
#endif/* __GDELETE_PROP_BORDER__ */
	short fStatus;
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
	GWGetVmt( GScrollBar_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* スクロールボタン、バーのエリア取得 */
	GWGetVmt( GScrollBar_VMT, pSelf)->GetScrollPartsRect( pSelf, &grClient, &grPrevButton, &grNextButton, &grBar );

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠作成 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	gbScroll = *GRCLoadBorder(  GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GScrollBar*)pSelf)->usBorderID );
#else /* _DISABLE_GLAYER_ */
	gbScroll = *GRCLoadBorder( 1, 1, ((GScrollBar*)pSelf)->usBorderID );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
	gbScroll.nSize = 3;
#endif/* __GDELETE_PROP_BORDER__ */

	/* スクロールボタン描画 */
	fStatus = (short)(( ((GScrollBar*)pSelf)->ucPressParts == GSBAR_PART_PREV ) ? (short)TRUE: (short)FALSE);
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grPrevButton, &grInside, &gbScroll, fStatus );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grPrevButton;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBar*)pSelf)->gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
	GWGetVmt( GScrollBar_VMT, pSelf)->DrawArrowMark( pSelf, pDC, GSBAR_ARROW_UP, &grInside );

	fStatus = (short)(( ((GScrollBar*)pSelf)->ucPressParts == GSBAR_PART_NEXT ) ? (short)TRUE: (short)FALSE);
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grNextButton, &grInside, &gbScroll, fStatus );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grNextButton;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBar*)pSelf)->gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
	GWGetVmt( GScrollBar_VMT, pSelf)->DrawArrowMark( pSelf, pDC, GSBAR_ARROW_DOWN, &grInside );

	/* スクロールバー描画 */
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grBar, &grInside, &gbScroll, FALSE );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grBar;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBar*)pSelf)->gcScrollBarColor );
	GDDrawRect( hDraw, &grInside );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン内のマーク描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;			:描画コンテキスト
 *						(i)unsigned char usMarkType;
 *											:描画マーク
 *						(i)GRect *pRect;		:描画矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	チェックボックスのボックス内にチェックを描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_DrawArrowMark( void * pSelf, GWDC *pDC, unsigned char usMarkType, GRect *pRect )
{
	GPoint ptPoints[4];		/* 矢印頂点座標 */
	GPoly plArrow;
	short nHeight;
	short nWidth;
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
	if (pRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* 幅と高さ取得 */
	nWidth = (short)(pRect->nXmax - pRect->nXmin);
	nHeight = (short)(pRect->nYmax - pRect->nYmin);

	/* 多角形情報設定 */
	plArrow.nNumPoints = 4;
	plArrow.pgptPoints = ptPoints;
	GRDuplicateRect(pRect, &plArrow.grBounds );

	switch(usMarkType) {
		case GSBAR_ARROW_UP:
			ptPoints[0].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[0].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[1].nX = (short)(pRect->nXmin + nWidth / 4);
			ptPoints[1].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[2].nX = (short)(pRect->nXmax - nWidth / 4 + 1);
			ptPoints[2].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[3].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[3].nY = (short)(pRect->nYmin + nHeight / 3);
			break;

		case GSBAR_ARROW_DOWN:
			ptPoints[0].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[0].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[1].nX = (short)(pRect->nXmin + nWidth / 4);
			ptPoints[1].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[2].nX = (short)(pRect->nXmax - nWidth / 4 + 1);
			ptPoints[2].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[3].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[3].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			break;
		default:
			break;
	}

	/* 描画 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ARROW_COLOR );
	GDDrawPoly( hDraw, &plArrow );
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
 *	<description>	:	GScrollBarオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						プレス位置に応じて親部品に対してコールバック処理
 *						を要求する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScrollBar_OnLButtonPress(	void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GScrollBar*)pSelf)->ucPressParts = GWGetVmt( GScrollBar_VMT, pSelf)->GetPart( pSelf, &gptPoint );
	switch( ((GScrollBar*)pSelf)->ucPressParts ){
		case GSBAR_PART_NOTHING:
			break;
		default:
			GWGetVmt( GScrollBar_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBar*)pSelf)->ucPressParts, 0 );
			break;
	}

	if( ((GScrollBar*)pSelf)->ucPressParts != GSBAR_PART_NOTHING )
		GWGetVmt( GScrollBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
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
 *	<description>	:	GScrollBarオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_OnLButtonRelease(	void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( ((GScrollBar*)pSelf)->ucPressParts != GSBAR_PART_NOTHING )
		GWGetVmt( GScrollBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
	((GScrollBar*)pSelf)->ucPressParts = GSBAR_PART_NOTHING;
}
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーのパート矩形取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pInside;			:矩形領域
 *						(o)GRect *pPrevButton;		:前ボタン領域
 *						(o)GRect *pNextButton;		:次ボタン領域
 *						(o)GRect *pBar;				:バー領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの構成要素の各エリアを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pInsideがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPrevButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pNextButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBar_GetScrollPartsRect( void * pSelf, GRect *pInside, GRect *pPrevButton, GRect *pNextButton, GRect *pBar )
{
	GRect grClient;
	short nBtnHeight;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pInside == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPrevButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNextButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* クライアント領域取得 */
	GWGetVmt( GScrollBar_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	nBtnHeight = GWGetVmt( GScrollBar_VMT, pSelf)->GetWidth( pSelf );
	if(nBtnHeight * 3 > GWGetVmt( GScrollBar_VMT, pSelf)->GetHeight( pSelf ) ) 
		nBtnHeight = (short)(GWGetVmt( GScrollBar_VMT, pSelf)->GetHeight( pSelf ) / 3);

	GRSetRect(pPrevButton, grClient.nXmin, grClient.nYmin, grClient.nXmax, (short)(grClient.nYmin + nBtnHeight - 1));
	GRSetRect(pNextButton, grClient.nXmin, (short)(grClient.nYmax - nBtnHeight + 1), grClient.nXmax, grClient.nYmax);
	GRSetRect(pBar, grClient.nXmin, (short)(pPrevButton->nYmax+1), grClient.nXmax, (short)(pNextButton->nYmin-1));
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	指定座標のパート取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint *pPoint;			:座標
 *
 *	<return>		:	GSBAR_PART_PREV		:前ボタン位置
 *						GSBAR_PART_NEXT		:次ボタン位置
 *						GSBAR_PART_NOTHING	:上記以外
 *
 *	<description>	:	指定座標にあるスクロールバーの構成要素を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GScrollBar_GetPart( void * pSelf, GPoint *pPoint )
{
	GRect grClient;
	GRect grPrevButton;
	GRect grNextButton;
	GRect grBar;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* クライアント領域取得 */
	GWGetVmt( GScrollBar_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 構成要素の矩形領域取得 */
	GWGetVmt( GScrollBar_VMT, pSelf)->GetScrollPartsRect( pSelf, &grClient, &grPrevButton, &grNextButton, &grBar );
	/* 前ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grPrevButton ) == TRUE ){
		return GSBAR_PART_PREV;
	}
	/* 次ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grNextButton ) == TRUE ){
		return GSBAR_PART_NEXT;
	}
	/* 該当無し */
	return GSBAR_PART_NOTHING;
}
