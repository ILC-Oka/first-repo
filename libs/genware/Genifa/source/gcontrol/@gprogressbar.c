#include <stdlib.h>
#include <string.h>
#include "gprogressbar.h"
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GProgressBar用関数テーブル
 *
 *	<description>	:	GProgressBarおよびその親クラスで定義している関数
 *						テーブル構造体である。GProgressBarおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GProgressBar_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GProgressBar_MessageProcedure,
	GProgressBar_CallBackMessageProcedure,
	GProgressBar_GetType,
	GProgressBar_GetID,
	GProgressBar_GetXPosition,
	GProgressBar_GetYPosition,
	GProgressBar_GetPosition,
	GProgressBar_GetWidth,
	GProgressBar_GetHeight,
	GProgressBar_GetSize,
	GProgressBar_SetBounds,
	GProgressBar_GetBounds,
	GProgressBar_CalcClientRect,
	GProgressBar_GetClientRect,
	GProgressBar_ClientToScreen,
	GProgressBar_GetStyle,
	GProgressBar_SetVisibleStatus,
	GProgressBar_GetVisibleStatus,
	GProgressBar_SetEnableStatus,
	GProgressBar_GetEnableStatus,
	GProgressBar_SetConsumableStatus,
	GProgressBar_GetConsumableStatus,
	GProgressBar_SetCaptionStatus,
	GProgressBar_GetCaptionStatus,
	GProgressBar_SetFocusStatus,
	GProgressBar_GetFocusStatus,
	GProgressBar_SetStyleStatus,
	GProgressBar_GetStyleStatus,
	GProgressBar_SetParent,
	GProgressBar_GetParent,
	GProgressBar_SetFocusInformation,
	GProgressBar_GetFocusInformation,
	GProgressBar_Create,
	GProgressBar_Delete,
	GProgressBar_ImportProperty,
	GProgressBar_ExportProperty,
	GProgressBar_Paint,
	GProgressBar_OnDraw,
	GProgressBar_OnNcDraw,
	GProgressBar_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GProgressBar_MouseMove,
	GProgressBar_OnMouseMove,
	GProgressBar_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GProgressBar_LButtonPress,
	GProgressBar_OnLButtonPress,
	GProgressBar_OnNcLButtonPress,
	GProgressBar_LButtonRelease,
	GProgressBar_OnLButtonRelease,
	GProgressBar_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GProgressBar_RButtonPress,
	GProgressBar_OnRButtonPress,
	GProgressBar_OnNcRButtonPress,
	GProgressBar_RButtonRelease,
	GProgressBar_OnRButtonRelease,
	GProgressBar_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GProgressBar_KeyPress,
	GProgressBar_KeyRelease,
	GProgressBar_SetFocus,
	GProgressBar_KillFocus,
	GProgressBar_Timer,
	GProgressBar_User,
	GProgressBar_Char,
	GProgressBar_Close,
	GProgressBar_DeleteChild,
	GProgressBar_SetMemorySpace,
	GProgressBar_GetMemorySpace,
	GProgressBar_SetDrawForceStatus,
	GProgressBar_GetDrawForceStatus,
	GProgressBar_SetRedrawStatus,
	GProgressBar_GetRedrawStatus,
	GProgressBar_ClearDrawStatus,
	GProgressBar_AddDirtyRect,
	GProgressBar_SetPrevTimerObject,
	GProgressBar_GetPrevTimerObject,
	GProgressBar_SetNextTimerObject,
	GProgressBar_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GProgressBar_AddDirtyRectLayer,
	GProgressBar_SetDrawForceStatusLayer,
	GProgressBar_GetDrawForceStatusLayer,
	GProgressBar_SetRedrawStatusLayer,
	GProgressBar_GetRedrawStatusLayer,
	GProgressBar_SetLayerID,
	GProgressBar_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GProgressBar_HoldImageData,
	GProgressBar_GetImageData,
	GProgressBar_CleanImageData,
	GProgressBar_Active,
	GProgressBar_OnActive,
	GProgressBar_SetActiveStatus,
	GProgressBar_GetActiveStatus,

	GProgressBar_OnCreate,
	GProgressBar_PreDelete,
	GProgressBar_PreKeyPress,
	GProgressBar_PreKeyRelease,
	GProgressBar_OnUser,
	GProgressBar_PrePress,
	GProgressBar_PreRelease,
	GProgressBar_PrePaint,
	GProgressBar_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GProgressBar_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GProgressBar_OnUpdateDB,	/* GUIデータベース対応 */
	GProgressBar_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GProgressBar_CallBackMessage,
	GProgressBar_SetPrevBlinkControl,
	GProgressBar_GetPrevBlinkControl,
	GProgressBar_SetNextBlinkControl,
	GProgressBar_GetNextBlinkControl,
	GProgressBar_SetBlinkStatus,
	GProgressBar_GetBlinkStatus,
	GProgressBar_SetBlinkEnableStatus,
	GProgressBar_GetBlinkEnableStatus,
	GProgressBar_StartCaptionBlink,
	GProgressBar_StopCaptionBlink,
	GProgressBar_SetBlinkType,
	GProgressBar_GetBlinkType,
	GProgressBar_SetPrevScrollControl,
	GProgressBar_GetPrevScrollControl,
	GProgressBar_SetNextScrollControl,
	GProgressBar_GetNextScrollControl,
	GProgressBar_StartCaptionScroll,
	GProgressBar_StopCaptionScroll,
	GProgressBar_PauseCaptionScroll,
	GProgressBar_RestartCaptionScroll,
	GProgressBar_SetCaptionScrollStatus,
	GProgressBar_GetCaptionScrollStatus,
	GProgressBar_IsCaptionOutOfBounds,
	GProgressBar_SetCaptionScrollDelayTime,
	GProgressBar_GetCaptionScrollDelayTime,
	GProgressBar_SetCaptionScrollRefreshTime,
	GProgressBar_GetCaptionScrollRefreshTime,
	GProgressBar_SetCaptionScrollMovementValue,
	GProgressBar_GetCaptionScrollMovementValue,
	GProgressBar_SetCaptionScrollStartPosition,
	GProgressBar_GetCaptionScrollStartPosition,
	GProgressBar_SetCaptionScrollPosition,
	GProgressBar_GetCaptionScrollPosition,
	GProgressBar_IsCaptionScrollFinish,
	GProgressBar_SetCaptionScrollEnable,
	GProgressBar_GetCaptionScrollEnable,
	GProgressBar_UpdateScroll,
	GProgressBar_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GProgressBar_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GProgressBarメソッド */
	GProgressBar_SetRange,
	GProgressBar_GetRange,
	GProgressBar_SetBackGroundDesign,
	GProgressBar_GetBackGroundDesign,
	GProgressBar_SetBarDesign,
	GProgressBar_GetBarDesign,
	GProgressBar_SetDirection,
	GProgressBar_GetDirection,
	GProgressBar_SetValue,
	GProgressBar_GetValue,
	GProgressBar_CheckBGEraseStatus,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GProgressBar関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GProgressBarオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GProgressBar_VMT *GWGetGProgressBarVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GProgressBarオブジェクトのメモリを確保し、初期化を実施する。
 */
GProgressBar* GWNewGProgressBar( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GProgressBar *pNewObject;

/* 	pNewObject = (GProgressBar*)malloc(sizeof(GProgressBar)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GProgressBar*)GMMemoryAlloc( ucType, ucPlane, sizeof(GProgressBar));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GProgressBar) );

	GWInitGProgressBar( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GProgressBar* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GProgressBarオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGProgressBar( GProgressBar* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GPROGRESSBAR;

	GDMZeroClear( &pSelf->gdBackGroundDesign, sizeof(GDesign) );
	GDMZeroClear( &pSelf->gdBarDesign, sizeof(GDesign) );

	pSelf->ucDirection = GPROG_DIR_LEFT2RIGHT;
	pSelf->lMin = GPROG_DEFAULT_MIN;
	pSelf->lMax = GPROG_DEFAULT_MAX;

	pSelf->lValue = 0;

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
 *						GProgressBarでは、無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GProgressBar )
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
 *						GProgressBarでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GProgressBar )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバー背景のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_SetBackGroundDesign( void * pSelf, GDesign *pDesign )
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
	if( &((GProgressBar*)pSelf)->gdBackGroundDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GProgressBar*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GProgressBar*)pSelf)->gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GProgressBar*)pSelf)->gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GProgressBar*)pSelf)->gdBackGroundDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GProgressBar*)pSelf)->gdBackGroundDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GProgressBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GProgressBar_VMT, pSelf)->CheckBGEraseStatus( pSelf ) );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	プログレスバー背景のデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign *GProgressBar_GetBackGroundDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GProgressBar*)pSelf)->gdBackGroundDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	バーデザイン設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーのデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_SetBarDesign( void * pSelf, GDesign *pDesign )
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
	if( &((GProgressBar*)pSelf)->gdBarDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GProgressBar*)pSelf)->gdBarDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GProgressBar*)pSelf)->gdBarDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GProgressBar*)pSelf)->gdBarDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GProgressBar*)pSelf)->gdBarDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GProgressBar*)pSelf)->gdBarDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GProgressBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GProgressBar_VMT, pSelf)->CheckBGEraseStatus( pSelf ) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	バーデザイン取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	プログレスバーのデザインを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign *GProgressBar_GetBarDesign( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GProgressBar*)pSelf)->gdBarDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰し方向設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucDirection;	:塗潰し方向
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの塗潰し方向を設定する。
 *						ucDirectionは以下のいずれかを設定する・
 *							GPROG_DIR_LEFT2RIGHT:	左->右
 *							GPROG_DIR_RIGHT2LEFT:	右->左
 *							GPROG_DIR_TOP2BOTTOM:	上->下
 *							GPROG_DIR_BOTTOM2TOP:	下->上
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_SetDirection( void * pSelf, unsigned char ucDirection )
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
	if( ((GProgressBar*)pSelf)->ucDirection == ucDirection ){
		return;
	}
#endif

	((GProgressBar*)pSelf)->ucDirection = ucDirection;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GProgressBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GProgressBar_VMT, pSelf)->CheckBGEraseStatus( pSelf ) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰し方向取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GPROG_DIR_LEFT2RIGHT:	左->右
 *						GPROG_DIR_RIGHT2LEFT:	右->左
 *						GPROG_DIR_TOP2BOTTOM:	上->下
 *						GPROG_DIR_BOTTOM2TOP:	下->上
 *						上記以外:不正な表示設定
 *
 *	<description>	:	塗潰し方向設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GProgressBar_GetDirection( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GProgressBar*)pSelf)->ucDirection;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー範囲設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short lMin;	:最小値
 *						(i)short lMax;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの範囲を設定する。
 *						最小値と最大値の設定が逆転している場合は、入れ替える。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_SetRange( void * pSelf, short nMin, short nMax )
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
	if( ((GProgressBar*)pSelf)->lMin == min( nMin, nMax) && ((GProgressBar*)pSelf)->lMax == max( nMin, nMax) ){
		return;
	}
#endif

	((GProgressBar*)pSelf)->lMin = min( nMin, nMax);
	((GProgressBar*)pSelf)->lMax = max( nMin, nMax);

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GProgressBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GProgressBar_VMT, pSelf)->CheckBGEraseStatus( pSelf ) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー範囲取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)short *lMin;	:最小値格納変数へのポインタ
 *						(o)short *lMax;	:最大値格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの範囲を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pMinがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pMaxがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_GetRange( void * pSelf, short *pMin, short *pMax )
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
	if (pMin == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pMax == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*pMin = (short)((GProgressBar*)pSelf)->lMin;
	*pMax = (short)((GProgressBar*)pSelf)->lMax;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GProgressBarProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGProgressBarオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGProgressBarProperty*にキャストしている。
 *						引数にはGProgressBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GProgressBar_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GProgressBarProperty *pProperty;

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

	pProperty = (GProgressBarProperty*)pImport;

	/* 各種デザイン */
	memcpy( &((GProgressBar*)pSelf)->gdBackGroundDesign, &pProperty->gdBackGroundDesign, 
														sizeof(GDesign) );
	memcpy( &((GProgressBar*)pSelf)->gdBarDesign, &pProperty->gdBarDesign, sizeof(GDesign) );

	((GProgressBar*)pSelf)->ucDirection = pProperty->ucDirection;
	((GProgressBar*)pSelf)->lMin = min( pProperty->nMin,pProperty->nMax ) ;
	((GProgressBar*)pSelf)->lMax = max( pProperty->nMin,pProperty->nMax ) ;

	/* 現在値を範囲内に収める */
	GWGetVmt( GProgressBar_VMT, pSelf)->SetValue( pSelf, (short)((GProgressBar*)pSelf)->lValue );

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
 *											 GProgressBarProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GProgressBarオブジェクトの設定をプロパティ構造体
 *						に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGProgressBarProperty*にキャストしている。
 *						引数にはGProgressBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GProgressBarProperty *pProperty;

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

	pProperty = (GProgressBarProperty*)pExport;

	/* 各種デザイン */
	memcpy( &pProperty->gdBackGroundDesign, &((GProgressBar*)pSelf)->gdBackGroundDesign, 
														sizeof(GDesign) );
	memcpy( &pProperty->gdBarDesign, &((GProgressBar*)pSelf)->gdBarDesign, sizeof(GDesign) );

	pProperty->ucDirection = ((GProgressBar*)pSelf)->ucDirection;
	pProperty->nMin = (short)((GProgressBar*)pSelf)->lMin;
	pProperty->nMax = (short)((GProgressBar*)pSelf)->lMax;

}

/*
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCProgressBarオブジェクトのクライアント領域の描画処理
 *						を行う。
 *						なお、塗潰し方向の設定が不正な場合は、プログレスバーの
 *						描画は行わない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.00					関数作成
 *						'05.07.21	K. Hara		最大値と最小値プロパティが同値の場合に
 *												発生するゼロ除算を対策
 */
void GProgressBar_DrawControl(  void * pSelf, GWDC *pDC )
{
	short nLength=0;
	GRect grClient;
	GRect grBar;
	long lValue;
	HGDRAW hDraw;
	/*  浮動小数禁止対応 >> */
	long lLength;
	/*  浮動小数禁止対応 << */
	long lRange;	/* 最大値と最小値の間隔		*/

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
	GWGetVmt( GProgressBar_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 中身表示 */
	/* 背景描画 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetBrush( hDraw, &((GProgressBar*)pSelf)->gdBackGroundDesign.gbBrush );
	GDDrawRect( hDraw, &grClient );

	lRange = ((GProgressBar*)pSelf)->lMax - ((GProgressBar*)pSelf)->lMin;
	lValue = min( ((GProgressBar*)pSelf)->lMax, ((GProgressBar*)pSelf)->lValue );
	lValue = max( ((GProgressBar*)pSelf)->lMin, lValue );

	if( ((GProgressBar*)pSelf)->ucDirection == GPROG_DIR_LEFT2RIGHT 
			|| ((GProgressBar*)pSelf)->ucDirection == GPROG_DIR_RIGHT2LEFT )
	/*  浮動小数禁止対応 >> */
	{
		lLength = (long)GWGetVmt( GProgressBar_VMT, pSelf)->GetWidth(pSelf);
		if(lRange == 0L) {
			nLength = 0;
		} else {
			nLength = (short)(lLength*(lValue - ((GProgressBar*)pSelf)->lMin)/lRange);
		}
	}
	/*  浮動小数禁止対応 << */
	else if( ((GProgressBar*)pSelf)->ucDirection == GPROG_DIR_TOP2BOTTOM 
			|| ((GProgressBar*)pSelf)->ucDirection == GPROG_DIR_BOTTOM2TOP )
	/*  浮動小数禁止対応 >> */
	{
		lLength = (long)GWGetVmt( GProgressBar_VMT, pSelf)->GetHeight(pSelf);
		if(lRange == 0L) {
			nLength = 0;
		} else {
			nLength = (short)(lLength*(lValue - ((GProgressBar*)pSelf)->lMin)/lRange);
		}
	}

	if( nLength != 0 ){
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetBrush( hDraw, &((GProgressBar*)pSelf)->gdBarDesign.gbBrush );
		switch( ((GProgressBar*)pSelf)->ucDirection ){
			case GPROG_DIR_LEFT2RIGHT:	/* 左->右 */
				GRSetRect( &grBar, 	grClient.nXmin, 
									grClient.nYmin, 
									(short)min( grClient.nXmin + nLength, 
													grClient.nXmax ),
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
			case GPROG_DIR_RIGHT2LEFT:	/* 右->左 */
				GRSetRect( &grBar,  (short)max( grClient.nXmax - nLength, 
												grClient.nXmin ),
									grClient.nYmin, 
									grClient.nXmax, 
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
			case  GPROG_DIR_TOP2BOTTOM:	/* 上->下 */
				GRSetRect( &grBar,  grClient.nXmin, 
									grClient.nYmin, 
									grClient.nXmax, 
									(short)min( grClient.nYmin + nLength, 
													grClient.nYmax ));
				GDDrawRect( hDraw, &grBar );
				break;
			case GPROG_DIR_BOTTOM2TOP:	/* 下->上 */
				GRSetRect( &grBar,  grClient.nXmin, 
									(short)max( grClient.nYmax - nLength, 
													grClient.nYmin ),
									grClient.nXmax, 
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
		}
	}

}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー現在値設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lValue;	:現在値
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの現在値を設定する。
 *						設定可能範囲は、SetRangeで指定する範囲であり、
 *						範囲外の値は、最大値もしくは最小値になる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GProgressBar_SetValue( void * pSelf, short nValue )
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
	if( ((GProgressBar*)pSelf)->lValue == nValue ){
		return;
	}
#endif

	nValue = (short)min( ((GProgressBar*)pSelf)->lMax, nValue );
	nValue = (short)max( ((GProgressBar*)pSelf)->lMin, nValue );
	((GProgressBar*)pSelf)->lValue = nValue;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GProgressBar_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GProgressBar_VMT, pSelf)->CheckBGEraseStatus( pSelf ) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー現在値取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在値
 *
 *	<description>	:	プログレスバーの現在値を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GProgressBar_GetValue( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (short)((GProgressBar*)pSelf)->lValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景色の変化から背景の再描画状態を取得する。
 */
short GProgressBar_CheckBGEraseStatus( void *pSelf )
{
	if( ((GProgressBar*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}
