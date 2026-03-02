#include <stdlib.h>
#include <string.h>
#include <gsrect.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSRect用関数テーブル
 *
 *	<description>	:	GSRectおよびその親クラスで定義している関数
 *						テーブル構造体である。GSRectおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSRect_VMT vmt=
{
	/* GShape	>> */
	/* GBaseWindow	>> */
	GSRect_MessageProcedure,
	GSRect_CallBackMessageProcedure,
	GSRect_GetType,
	GSRect_GetID,
	GSRect_GetXPosition,
	GSRect_GetYPosition,
	GSRect_GetPosition,
	GSRect_GetWidth,
	GSRect_GetHeight,
	GSRect_GetSize,
	GSRect_SetBounds,
	GSRect_GetBounds,
	GSRect_CalcClientRect,
	GSRect_GetClientRect,
	GSRect_ClientToScreen,
	GSRect_GetStyle,
	GSRect_SetVisibleStatus,
	GSRect_GetVisibleStatus,
	GSRect_SetEnableStatus,
	GSRect_GetEnableStatus,
	GSRect_SetConsumableStatus,
	GSRect_GetConsumableStatus,
	GSRect_SetCaptionStatus,
	GSRect_GetCaptionStatus,
	GSRect_SetFocusStatus,
	GSRect_GetFocusStatus,
	GSRect_SetStyleStatus,
	GSRect_GetStyleStatus,
	GSRect_SetParent,
	GSRect_GetParent,
	GSRect_SetFocusInformation,
	GSRect_GetFocusInformation,
	GSRect_Create,
	GSRect_Delete,
	GSRect_ImportProperty,
	GSRect_ExportProperty,
	GSRect_Paint,
	GSRect_OnDraw,
	GSRect_OnNcDraw,
	GSRect_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSRect_MouseMove,
	GSRect_OnMouseMove,
	GSRect_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSRect_LButtonPress,
	GSRect_OnLButtonPress,
	GSRect_OnNcLButtonPress,
	GSRect_LButtonRelease,
	GSRect_OnLButtonRelease,
	GSRect_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSRect_RButtonPress,
	GSRect_OnRButtonPress,
	GSRect_OnNcRButtonPress,
	GSRect_RButtonRelease,
	GSRect_OnRButtonRelease,
	GSRect_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSRect_KeyPress,
	GSRect_KeyRelease,
	GSRect_SetFocus,
	GSRect_KillFocus,
	GSRect_Timer,
	GSRect_User,
	GSRect_Char,
	GSRect_Close,
	GSRect_DeleteChild,
	GSRect_SetMemorySpace,
	GSRect_GetMemorySpace,
	GSRect_SetDrawForceStatus,
	GSRect_GetDrawForceStatus,
	GSRect_SetRedrawStatus,
	GSRect_GetRedrawStatus,
	GSRect_ClearDrawStatus,
	GSRect_AddDirtyRect,
	GSRect_SetPrevTimerObject,
	GSRect_GetPrevTimerObject,
	GSRect_SetNextTimerObject,
	GSRect_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSRect_AddDirtyRectLayer,
	GSRect_SetDrawForceStatusLayer,
	GSRect_GetDrawForceStatusLayer,
	GSRect_SetRedrawStatusLayer,
	GSRect_GetRedrawStatusLayer,
	GSRect_SetLayerID,
	GSRect_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSRect_HoldImageData,
	GSRect_GetImageData,
	GSRect_CleanImageData,
	GSRect_Active,
	GSRect_OnActive,
	GSRect_SetActiveStatus,
	GSRect_GetActiveStatus,

	GSRect_OnCreate,
	GSRect_PreDelete,
	GSRect_PreKeyPress,
	GSRect_PreKeyRelease,
	GSRect_OnUser,
	GSRect_PrePress,
	GSRect_PreRelease,
	GSRect_PrePaint,
	GSRect_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSRect_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSRect_OnUpdateDB,	/* GUIデータベース対応 */
	GSRect_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSRect_SetPenColor,
	GSRect_GetPenColor,
	GSRect_SetPenDash,
	GSRect_GetPenDash,
	GSRect_SetPenSize,
	GSRect_GetPenSize,
	GSRect_SetBrush,
	GSRect_GetBrush,
	GSRect_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSRect_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSRect関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSRectオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSRect_VMT *GWGetGSRectVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSRectオブジェクトのメモリを確保し、初期化を実施する。
 */
GSRect* GWNewGSRect( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSRect *pNewObject;

/* 	pNewObject = (GSRect*)malloc(sizeof(GSRect)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSRect*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSRect));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSRect) );

	GWInitGSRect( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSRect* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSRectオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSRect( GSRect* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGShape( (GShape*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GSRECT;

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
 *						GSRectでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSRect )
GInheritMP( GShape )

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
 *						GSRectでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSRect )
GEndClassCBMP()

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
 *	<description>	:	GSRectオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSRect_OnDraw( void *pSelf, GWDC *pDC )
{
	GRect grClient;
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
	GWGetVmt( GSRect_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSRect_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDDrawRect( hDraw, &grClient );
}

