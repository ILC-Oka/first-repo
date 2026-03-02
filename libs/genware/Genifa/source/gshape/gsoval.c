#include <stdlib.h>
#include <string.h>
#include <gsoval.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSOval用関数テーブル
 *
 *	<description>	:	GSOvalおよびその親クラスで定義している関数
 *						テーブル構造体である。GSOvalおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSOval_VMT vmt=
{
	/* GShape	>> */
	/* GBaseWindow	>> */
	GSOval_MessageProcedure,
	GSOval_CallBackMessageProcedure,
	GSOval_GetType,
	GSOval_GetID,
	GSOval_GetXPosition,
	GSOval_GetYPosition,
	GSOval_GetPosition,
	GSOval_GetWidth,
	GSOval_GetHeight,
	GSOval_GetSize,
	GSOval_SetBounds,
	GSOval_GetBounds,
	GSOval_CalcClientRect,
	GSOval_GetClientRect,
	GSOval_ClientToScreen,
	GSOval_GetStyle,
	GSOval_SetVisibleStatus,
	GSOval_GetVisibleStatus,
	GSOval_SetEnableStatus,
	GSOval_GetEnableStatus,
	GSOval_SetConsumableStatus,
	GSOval_GetConsumableStatus,
	GSOval_SetCaptionStatus,
	GSOval_GetCaptionStatus,
	GSOval_SetFocusStatus,
	GSOval_GetFocusStatus,
	GSOval_SetStyleStatus,
	GSOval_GetStyleStatus,
	GSOval_SetParent,
	GSOval_GetParent,
	GSOval_SetFocusInformation,
	GSOval_GetFocusInformation,
	GSOval_Create,
	GSOval_Delete,
	GSOval_ImportProperty,
	GSOval_ExportProperty,
	GSOval_Paint,
	GSOval_OnDraw,
	GSOval_OnNcDraw,
	GSOval_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSOval_MouseMove,
	GSOval_OnMouseMove,
	GSOval_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSOval_LButtonPress,
	GSOval_OnLButtonPress,
	GSOval_OnNcLButtonPress,
	GSOval_LButtonRelease,
	GSOval_OnLButtonRelease,
	GSOval_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSOval_RButtonPress,
	GSOval_OnRButtonPress,
	GSOval_OnNcRButtonPress,
	GSOval_RButtonRelease,
	GSOval_OnRButtonRelease,
	GSOval_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSOval_KeyPress,
	GSOval_KeyRelease,
	GSOval_SetFocus,
	GSOval_KillFocus,
	GSOval_Timer,
	GSOval_User,
	GSOval_Char,
	GSOval_Close,
	GSOval_DeleteChild,
	GSOval_SetMemorySpace,
	GSOval_GetMemorySpace,
	GSOval_SetDrawForceStatus,
	GSOval_GetDrawForceStatus,
	GSOval_SetRedrawStatus,
	GSOval_GetRedrawStatus,
	GSOval_ClearDrawStatus,
	GSOval_AddDirtyRect,
	GSOval_SetPrevTimerObject,
	GSOval_GetPrevTimerObject,
	GSOval_SetNextTimerObject,
	GSOval_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSOval_AddDirtyRectLayer,
	GSOval_SetDrawForceStatusLayer,
	GSOval_GetDrawForceStatusLayer,
	GSOval_SetRedrawStatusLayer,
	GSOval_GetRedrawStatusLayer,
	GSOval_SetLayerID,
	GSOval_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSOval_HoldImageData,
	GSOval_GetImageData,
	GSOval_CleanImageData,
	GSOval_Active,
	GSOval_OnActive,
	GSOval_SetActiveStatus,
	GSOval_GetActiveStatus,

	GSOval_OnCreate,
	GSOval_PreDelete,
	GSOval_PreKeyPress,
	GSOval_PreKeyRelease,
	GSOval_OnUser,
	GSOval_PrePress,
	GSOval_PreRelease,
	GSOval_PrePaint,
	GSOval_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSOval_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSOval_OnUpdateDB,	/* GUIデータベース対応 */
	GSOval_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSOval_SetPenColor,
	GSOval_GetPenColor,
	GSOval_SetPenDash,
	GSOval_GetPenDash,
	GSOval_SetPenSize,
	GSOval_GetPenSize,
	GSOval_SetBrush,
	GSOval_GetBrush,
	GSOval_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSOval_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSOval関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSOvalオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSOval_VMT *GWGetGSOvalVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSOvalオブジェクトのメモリを確保し、初期化を実施する。
 */
GSOval* GWNewGSOval( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSOval *pNewObject;

/* 	pNewObject = (GSOval*)malloc(sizeof(GSOval)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSOval*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSOval));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSOval) );

	GWInitGSOval( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSOval* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSOvalオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSOval( GSOval* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSOVAL;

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
 *						GSOvalでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSOval )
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
 *						GSOvalでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSOval )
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
 *	<description>	:	GSOvalオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSOval_OnDraw( void *pSelf, GWDC *pDC )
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
	GWGetVmt( GSOval_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSOval_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDDrawOval( hDraw, &grClient );
}

