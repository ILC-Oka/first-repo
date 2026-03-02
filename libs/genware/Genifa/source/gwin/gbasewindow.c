#include <stdlib.h>
#include <string.h>
#include <gbasewindow.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GBaseWindow用関数テーブル
 *
 *	<description>	:	GBaseWindowおよびその親クラスで定義している関数
 *						テーブル構造体である。GBaseWindowおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GBaseWindow_VMT vmt=
{
	GBaseWindow_MessageProcedure,
	GBaseWindow_CallBackMessageProcedure,
	GBaseWindow_GetType,
	GBaseWindow_GetID,
	GBaseWindow_GetXPosition,
	GBaseWindow_GetYPosition,
	GBaseWindow_GetPosition,
	GBaseWindow_GetWidth,
	GBaseWindow_GetHeight,
	GBaseWindow_GetSize,
	GBaseWindow_SetBounds,
	GBaseWindow_GetBounds,
	GBaseWindow_CalcClientRect,
	GBaseWindow_GetClientRect,
	GBaseWindow_ClientToScreen,
	GBaseWindow_GetStyle,
	GBaseWindow_SetVisibleStatus,
	GBaseWindow_GetVisibleStatus,
	GBaseWindow_SetEnableStatus,
	GBaseWindow_GetEnableStatus,
	GBaseWindow_SetConsumableStatus,
	GBaseWindow_GetConsumableStatus,
	GBaseWindow_SetCaptionStatus,
	GBaseWindow_GetCaptionStatus,
	GBaseWindow_SetFocusStatus,
	GBaseWindow_GetFocusStatus,
	GBaseWindow_SetStyleStatus,
	GBaseWindow_GetStyleStatus,
	GBaseWindow_SetParent,
	GBaseWindow_GetParent,
	GBaseWindow_SetFocusInformation,
	GBaseWindow_GetFocusInformation,
	GBaseWindow_Create,
	GBaseWindow_Delete,
	GBaseWindow_ImportProperty,
	GBaseWindow_ExportProperty,
	GBaseWindow_Paint,
	GBaseWindow_OnDraw,
	GBaseWindow_OnNcDraw,
	GBaseWindow_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GBaseWindow_MouseMove,
	GBaseWindow_OnMouseMove,
	GBaseWindow_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GBaseWindow_LButtonPress,
	GBaseWindow_OnLButtonPress,
	GBaseWindow_OnNcLButtonPress,
	GBaseWindow_LButtonRelease,
	GBaseWindow_OnLButtonRelease,
	GBaseWindow_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GBaseWindow_RButtonPress,
	GBaseWindow_OnRButtonPress,
	GBaseWindow_OnNcRButtonPress,
	GBaseWindow_RButtonRelease,
	GBaseWindow_OnRButtonRelease,
	GBaseWindow_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GBaseWindow_KeyPress,
	GBaseWindow_KeyRelease,
	GBaseWindow_SetFocus,
	GBaseWindow_KillFocus,
	GBaseWindow_Timer,
	GBaseWindow_User,
	GBaseWindow_Char,
	GBaseWindow_Close,
	GBaseWindow_DeleteChild,
	GBaseWindow_SetMemorySpace,
	GBaseWindow_GetMemorySpace,
	GBaseWindow_SetDrawForceStatus,
	GBaseWindow_GetDrawForceStatus,
	GBaseWindow_SetRedrawStatus,
	GBaseWindow_GetRedrawStatus,
	GBaseWindow_ClearDrawStatus,
	GBaseWindow_AddDirtyRect,
	GBaseWindow_SetPrevTimerObject,
	GBaseWindow_GetPrevTimerObject,
	GBaseWindow_SetNextTimerObject,
	GBaseWindow_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GBaseWindow_AddDirtyRectLayer,
	GBaseWindow_SetDrawForceStatusLayer,
	GBaseWindow_GetDrawForceStatusLayer,
	GBaseWindow_SetRedrawStatusLayer,
	GBaseWindow_GetRedrawStatusLayer,
	GBaseWindow_SetLayerID,
	GBaseWindow_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GBaseWindow_HoldImageData,
	GBaseWindow_GetImageData,
	GBaseWindow_CleanImageData,
	GBaseWindow_Active,
	GBaseWindow_OnActive,
	GBaseWindow_SetActiveStatus,
	GBaseWindow_GetActiveStatus,

	GBaseWindow_OnCreate,
	GBaseWindow_PreDelete,
	GBaseWindow_PreKeyPress,
	GBaseWindow_PreKeyRelease,
	GBaseWindow_OnUser,
	GBaseWindow_PrePress,
	GBaseWindow_PreRelease,
	GBaseWindow_PrePaint,
	GBaseWindow_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GBaseWindow_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GBaseWindow_OnUpdateDB,	/* GUIデータベース対応 */
	GBaseWindow_IsMousePointInBounds,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GBaseWindow関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GBaseWindowオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GBaseWindow_VMT *GWGetGBaseWindowVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GBaseWindowオブジェクトのメモリを確保し、初期化を実施する。
 */
GBaseWindow* GWNewGBaseWindow( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GBaseWindow *pNewObject;

/* 	pNewObject = (GBaseWindow*)malloc(sizeof(GBaseWindow)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GBaseWindow*)GMMemoryAlloc( ucType, ucPlane, sizeof(GBaseWindow));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GBaseWindow) );

	GWInitGBaseWindow( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GBaseWindow* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GBaseWindowオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGBaseWindow( GBaseWindow* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGObject( (GObject*)pSelf );
	((GObject*)pSelf)->vmt = (GObject_VMT*)&vmt;

	pSelf->usType = GBASEWINDOW;
	pSelf->usID = 0;
	pSelf->nX = 0;
	pSelf->nY = 0;
	pSelf->nWidth = 0;
	pSelf->nHeight = 0;
	pSelf->ulStyle = 0;
	pSelf->pParent = NULL;
	pSelf->pFocusInfo = NULL;
#ifndef	_DISABLE_GLAYER_
	pSelf->ulLayerDrawFlag = 0;
#endif /* _DISABLE_GLAYER_ */

	pSelf->fTransformBounds = FALSE;
	GDMZeroClear( &pSelf->grTransformBounds, sizeof(GRect) );

	pSelf->pvImageData = NULL;
	pSelf->pvAlphaData = NULL;
	pSelf->nActive = 0;

#if		(_USE_MULTI_COORDINATE_ != 0)
	pSelf->pgbCoords = NULL;		/* 複数座標値配列へ	*/
									/* のポインタ		*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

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
 *						GBaseWindowでは、
 *							GM_PAINT,
 *							GM_MOUSEMOVE,
 *							GM_LBUTTONPRESS,
 *							GM_LBUTTONRELEASE,
 *							GM_RBUTTONPRESS,
 *							GM_RBUTTONRELEASE,
 *							GM_KEYPRESS,
 *							GM_KEYRELEASE,
 *							GM_CHAR,
 *							GM_TIMER,
 *							GM_USER,
 *							GM_DELETECHILD,
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GBaseWindow )
	GDef_GM_PAINT( GBaseWindow )
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GDef_GM_MOUSEMOVE( GBaseWindow )
#endif /* _ENABLE_MOUSEMOVE_ */
	GDef_GM_LBUTTONPRESS( GBaseWindow )
	GDef_GM_LBUTTONRELEASE( GBaseWindow )
#ifdef _ENABLE_RBUTTON_
	GDef_GM_RBUTTONPRESS( GBaseWindow )
	GDef_GM_RBUTTONRELEASE( GBaseWindow )
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GDef_GM_KEYPRESS( GBaseWindow )
	GDef_GM_KEYRELEASE( GBaseWindow )
	GDef_GM_CHAR( GBaseWindow )
	GDef_GM_TIMER( GBaseWindow )
	GDef_GM_USER( GBaseWindow )
	GDef_GM_DELETECHILD( GBaseWindow )
	GDef_GM_SETTRANSFORMBOUNDS( GBaseWindow )
	GDef_GM_GETTRANSFORMBOUNDS( GBaseWindow )
	GDef_GM_GETTRANSFORMCLIENTRECT( GBaseWindow )
	/* GUIデータベース対応	*/
	GDef_GM_DB_NOTIFY_UPDATE( GBaseWindow )
GInheritMP( GObject )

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
 *	<description>	:	外部からのコールバックメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GBaseWindowでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GBaseWindow )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの種類を取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの種類。
 *
 *	<description>	:	オブジェクトの種類を取得する。
 *
 *	<in/out>:		in:
 *						void* pSelf:オブジェクト
 *							NULLの場合:異常処理
 *
 *					out:
 *						戻り値:オブジェクトの種類
 *							
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GBaseWindow_GetType( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->usType;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトのIDを取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトのID
 *
 *	<description>	:	オブジェクトのIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GBaseWindow_GetID( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->usID;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	横方向の位置を取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	横方向の位置
 *
 *	<description>	:	オブジェクトの横方向の位置を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GBaseWindow_GetXPosition( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->nX;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	縦方向の位置を取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	縦方向の位置
 *
 *	<description>	:	オブジェクトの縦方向の位置を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GBaseWindow_GetYPosition( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->nY;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	位置を取得
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(o)GPoint *pPosition;	:オブジェクトの位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの位置を点構造体で取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPositionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_GetPosition( void* pSelf, GPoint *pPosition )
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
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GPTSetPoint( pPosition, ((GBaseWindow*)pSelf)->nX, ((GBaseWindow*)pSelf)->nY );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	幅を取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	幅
 *
 *	<description>	:	オブジェクトの幅を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GBaseWindow_GetWidth( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->nWidth;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	高さを取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	高さ
 *
 *	<description>	:	オブジェクトの高さを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GBaseWindow_GetHeight( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->nHeight;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	大きさを取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GPoint *pSize;	:サイズを格納する点構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの大きさを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pSizeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_GetSize( void* pSelf, GPoint *pSize )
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
	if (pSize == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GPTSetPoint( pSize, ((GBaseWindow*)pSelf)->nWidth, ((GBaseWindow*)pSelf)->nHeight );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	親オブジェクト内での相対位置を設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GRect *pBounds;	:設定する外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	親オブジェクト内でのオブジェクトの相対位置を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetBounds( void* pSelf, GRect *pBounds )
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
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GBaseWindow*)pSelf)->nX = pBounds->nXmin;
	((GBaseWindow*)pSelf)->nY = pBounds->nYmin;
	((GBaseWindow*)pSelf)->nWidth = (short)min( 32767, pBounds->nXmax - pBounds->nXmin + 1);
	((GBaseWindow*)pSelf)->nHeight = (short)min( 32767, pBounds->nYmax - pBounds->nYmin + 1);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	親オブジェクト内での相対位置を取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GRect *pBounds;	:外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの親オブジェクト内での相対位置を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_GetBounds( void* pSelf, GRect *pBounds )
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
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GRSetRect( pBounds,	((GBaseWindow*)pSelf)->nX,
						((GBaseWindow*)pSelf)->nY,
						(short)(((GBaseWindow*)pSelf)->nX + ((GBaseWindow*)pSelf)->nWidth - 1),
						(short)(((GBaseWindow*)pSelf)->nY + ((GBaseWindow*)pSelf)->nHeight - 1));
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域の座標位置を取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GRect *pClinet;	:クライアント領域の座標
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域をオブジェクトの左上を
 *						原点として取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_CalcClientRect( void*pSelf, GRect *pClient )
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
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GRSetRect( pClient, 0, 0, (short)(((GBaseWindow*)pSelf)->nWidth - 1), (short)(((GBaseWindow*)pSelf)->nHeight - 1) );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトのクライアント領域取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GRect *pClient;	:クライアント領域 
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域を取得する。
 *						オブジェクトの左上を原点として矩形を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_GetClientRect( void* pSelf, GRect *pClient )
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
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GRSetRect( pClient, 0, 0, 
		(short)(((GBaseWindow*)pSelf)->nWidth - 1), 
		(short)(((GBaseWindow*)pSelf)->nHeight - 1));
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトのクライアント領域からスクリーン領域変換
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GRect *pRect;	:変換する矩形 
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域を取得する。
 *						オブジェクトの左上を原点として矩形を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_ClientToScreen( void* pSelf, GRect *pRect )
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
	if (pRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GROffsetRect( pRect, ((GBaseWindow*)pSelf)->nX, ((GBaseWindow*)pSelf)->nY );
	if( ((GBaseWindow*)pSelf)->pParent == NULL )	return;
	GWGetVmt( GBaseWindow_VMT, ((GBaseWindow*)pSelf)->pParent)->ClientToScreen( ((GBaseWindow*)pSelf)->pParent, pRect );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	スタイル一括取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スタイル
 *
 *	<description>	:	オブジェクトのスタイルを一括で取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned long GBaseWindow_GetStyle(  void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->ulStyle;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示/非表示の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	非表示
 *												TRUE:	表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示/非表示状態を設定する。
 *						表示/非表示を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetVisibleStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GBaseWindow_VMT, pSelf )->GetVisibleStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GBaseWindow_SetStyleStatus( pSelf, GW_STYLE_VISIBLE, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GBaseWindow_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示/非表示の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	表示/非表示状態
 *							FALSE:	非表示
 *							TRUE:	表示
 *
 *	<description>	:	オブジェクトの表示/非表示状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_GetVisibleStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_VISIBLE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	制御可/制御不可の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:制御可/制御不可の状態
 *												FALSE:	制御不可
 *												TRUE:	制御可
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの制御可/制御不可状態を設定する。
 *						このフラグでマウス入力及びキー入力による制御の
 *						可/不可を決定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetEnableStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GBaseWindow_VMT, pSelf )->GetEnableStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_ENABLE, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GBaseWindow_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );	
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	制御可/制御不可の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	制御可/制御不可状態
 *						FALSE:	制御不可
 *						TRUE:	制御可
 *
 *	<description>	:	オブジェクトの制御可/制御不可状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_GetEnableStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_ENABLE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	入力イベント消費する/入力イベント消費しないの状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:消費する/しないの状態
 *												FALSE:	消費しない
 *												TRUE:	消費する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトが制御不可状態でのイベント消費
 *						する/しないを設定する。このフラグでこのオブジェクトに
 *						対するイベントを消費するかしないかを制御する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetConsumableStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_CONSUMABLE, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	入力イベント消費する/入力イベント消費しないの状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	消費する/しないの状態
 *						FALSE:	消費しない
 *						TRUE:	消費する
 *
 *	<description>	:	入力イベント消費する/入力イベント消費しないの状態を
 *						取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_GetConsumableStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_CONSUMABLE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション表示状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	表示
 *												TRUE:	非表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのキャプション表示の状態を設定する。この設定
 *						に応じて、銘板を持っているオブジェクトは、銘板の
 *						表示/非表示を切り替える。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetCaptionStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GBaseWindow_VMT, pSelf )->GetCaptionStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_CAPTION, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GBaseWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );	
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション表示状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャプション表示状態
 *						FALSE:	表示
 *						TRUE:	非表示
 *
 *	<description>	:	オブジェクトのキャプション表示の状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_GetCaptionStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_CAPTION );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)short fStatus;		:フォーカスあり/なしの状態
 *													FALSE:	フォーカスなし
 *													TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetFocusStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GBaseWindow_VMT, pSelf )->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );

#if 0
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GBaseWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );	
#else
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GBaseWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );	
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォーカス状態
 *						FALSE:	フォーカスなし
 *						TRUE:	フォーカスあり
 *
 *	<description>	:	オブジェクトのフォーカス状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_GetFocusStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_FOCUS );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	スタイルの設定
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)unsigned long ulStyle;	:設定するスタイル
 *						(i)short fStatus;			:指定スタイルの状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスタイルを設定する。
 *						このメソッドでは、設定のみを行うため、再描画が
 *						必要な場合は再描画を行う必要がある。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetStyleStatus( void* pSelf, unsigned long ulStyle, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( fStatus == FALSE )
		((GBaseWindow*)pSelf)->ulStyle &= ~ulStyle;
	else if( fStatus == TRUE )
		((GBaseWindow*)pSelf)->ulStyle |= ulStyle;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	スタイルの取得
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)unsigned long ulStyle;	:取得するスタイル
 *
 *	<return>		:	指定スタイルの状態
 *
 *	<description>	:	オブジェクトの指定スタイルの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE 
 */
short GBaseWindow_GetStyleStatus( void* pSelf, unsigned long ulStyle )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if((((GBaseWindow*)pSelf)->ulStyle & ulStyle) == 0 ){
		return FALSE;
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	親オブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSeld;				:オブジェクト
 *						(i)GBaseWindow *pParent;	:設定する親オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの親オブジェクトを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetParent( void* pSelf, GBaseWindow *pParent )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pParent == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	((GBaseWindow*)pSelf)->pParent = pParent;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	親オブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSeld;		:オブジェクト
 *
 *	<return>		:	NULL:		親オブジェクトなし
 *						NULL以外:	親オブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトに関連付けられている親オブジェクト
 *						を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow* GBaseWindow_GetParent( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->pParent;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *								Y.Myoi						 (2005.03.20)
 *						- パネル生成時にGScreenの座標系を無視して0番の座標系を
 *						  適応してしまう不具合を修正
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をオブジェクトの設定として取り込む。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pPropertyがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_ImportProperty( void* pSelf, const GBaseWindowProperty *pProperty )
{
#if		(_USE_MULTI_COORDINATE_ != 0)
	short			nActiveCoordNo;
	short			nNumCoordinate;
	unsigned char	ucType, ucPlane;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GBaseWindow*)pSelf)->usType = pProperty->usType;			/* 種類 			*/
	((GBaseWindow*)pSelf)->usID = pProperty->usID;				/* ID				*/

#if		(_USE_MULTI_COORDINATE_ == 0)
	((GBaseWindow*)pSelf)->nX = pProperty->nX;					/* 横位置			*/
	((GBaseWindow*)pSelf)->nY = pProperty->nY;					/* 縦位置			*/
	((GBaseWindow*)pSelf)->nWidth = pProperty->nWidth;			/* 横幅				*/
	((GBaseWindow*)pSelf)->nHeight = pProperty->nHeight;		/* 縦幅				*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	if(pProperty->pgbCoords != NULL) {
		/* GScreenから座標値数と現在アクティブな座標値を取得	*/
		nActiveCoordNo = GWGetVmt(GScreen_VMT, GWGetScreen())->GetActiveCoordinate(GWGetScreen());
		nNumCoordinate = GWGetVmt(GScreen_VMT, GWGetScreen())->GetNumCoordinate(GWGetScreen());

		/* 座標値格納場所を取得し、プロパティからコピー	*/
		GWGetVmt(GScreen_VMT, GWGetScreen())->GetMemorySpace(GWGetScreen(), &ucType, &ucPlane);
		((GBaseWindow *)pSelf)->pgbCoords = (GBound *)GMMemoryAlloc(ucType, ucPlane, (sizeof(GBound) * nNumCoordinate));
		if(((GBaseWindow *)pSelf)->pgbCoords == NULL) {
			/* メモリ取得失敗	*/
			return FALSE;
		}
		GDMMemCopy(((GBaseWindow *)pSelf)->pgbCoords, pProperty->pgbCoords, (sizeof(GBound) * nNumCoordinate));

		((GBaseWindow*)pSelf)->nX      = pProperty->pgbCoords[nActiveCoordNo].nX;	/* 横位置	*/
		((GBaseWindow*)pSelf)->nY      = pProperty->pgbCoords[nActiveCoordNo].nY;	/* 縦位置	*/
		((GBaseWindow*)pSelf)->nWidth  = pProperty->pgbCoords[nActiveCoordNo].nWidth; /* 横幅	*/
		((GBaseWindow*)pSelf)->nHeight = pProperty->pgbCoords[nActiveCoordNo].nHeight;/* 縦幅	*/
	}
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/

	((GBaseWindow*)pSelf)->ulStyle = pProperty->ulStyle;		/* 形状				*/
	((GBaseWindow*)pSelf)->pFocusInfo = pProperty->pFocusInfo;	/* フォーカス情報	*/
#ifndef	_DISABLE_GLAYER_
	((GBaseWindow*)pSelf)->usLayerID = pProperty->usLayerID;	/* レイヤID			*/
#endif /* _DISABLE_GLAYER_ */

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの設定をプロパティ構造体に排出する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pParentがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_ExportProperty( void* pSelf, GBaseWindowProperty *pProperty )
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
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pProperty->usType = ((GBaseWindow*)pSelf)->usType;			/* 種類 			*/
	pProperty->usID = ((GBaseWindow*)pSelf)->usID;				/* ID				*/
#if		(_USE_MULTI_COORDINATE_ == 0)
	pProperty->nX = ((GBaseWindow*)pSelf)->nX;					/* 横位置			*/
	pProperty->nY = ((GBaseWindow*)pSelf)->nY;					/* 縦位置			*/
	pProperty->nWidth = ((GBaseWindow*)pSelf)->nWidth;			/* 横幅				*/
	pProperty->nHeight = ((GBaseWindow*)pSelf)->nHeight;		/* 縦幅				*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	 pProperty->pgbCoords = ((GBaseWindow*)pSelf)->pgbCoords;	/* 複数座標値配列へ	*/
																/* のポインタ		*/
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
	pProperty->ulStyle = ((GBaseWindow*)pSelf)->ulStyle;		/* 形状				*/
	pProperty->pFocusInfo = ((GBaseWindow*)pSelf)->pFocusInfo;	/* フォーカス情報	*/
#ifndef	_DISABLE_GLAYER_
	pProperty->usLayerID = ((GBaseWindow*)pSelf)->usLayerID;	/* レイヤID			*/
#endif /* _DISABLE_GLAYER_ */
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBaseWindow_Create( void* pSelf, GBaseWindow *pParent )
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

	/* 親オブジェクトの設定 */
	GWGetVmt( GBaseWindow_VMT, pSelf)->SetParent(pSelf, pParent);
	GWGetVmt( GBaseWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_Delete( void* pSelf )
{
#if		(_USE_MULTI_COORDINATE_ != 0)
	unsigned char ucType,ucPlane;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* イメージデータ領域開放 */
	if(((GBaseWindow *)pSelf)->pvImageData != NULL)
	{
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GBaseWindow *)pSelf)->pvImageData);
		((GBaseWindow *)pSelf)->pvImageData = NULL;
	}
	/* α値データ領域開放 */
	if(((GBaseWindow *)pSelf)->pvAlphaData != NULL)
	{
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GBaseWindow *)pSelf)->pvAlphaData);
		((GBaseWindow *)pSelf)->pvAlphaData = NULL;
	}

	/* フォーカスを持っていた場合、フォーカスを消滅させる */
	if( GWGetVmt( GScreen_VMT, GWGetScreen())->GetFocus( GWGetScreen() ) == pSelf ){
		GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), NULL );
	}

	/* KeyPressオブジェクトとして登録されている場合消滅させる */
	if( GWGetVmt( GScreen_VMT, GWGetScreen())->GetKeyPressObject( GWGetScreen() ) == pSelf ){
		GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeKeyPressObject( GWGetScreen(), NULL );
	}


#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 座標値テーブル開放	*/
	if(((GBaseWindow *)pSelf)->pgbCoords != NULL) {
		GWGetVmt(GScreen_VMT, GWGetScreen())->GetMemorySpace(GWGetScreen(), &ucType, &ucPlane);
		GMMemoryFree(ucType, ucPlane, ((GBaseWindow *)pSelf)->pgbCoords);
		((GBaseWindow *)pSelf)->pgbCoords = NULL;
	}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	GEClearTargetEvent( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。GCBaseWindowクラスでは、特にクライアント領域と
 *						非クライアント領域の区別がないため、クライアント領域の
 *						描画呼び出しのみを行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_Paint(  void *pSelf, GWDC *pDC )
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
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE && 
		GWGetVmt( GWDC_VMT, pDC )->GetLayer( pDC ) != 0xFFFF &&
		GWGetVmt( GWDC_VMT, pDC )->GetLayer( pDC ) != (( GBaseWindow*)pSelf)->usLayerID ){
		return;
	}
#endif /* _DISABLE_GLAYER_ */
	GWGetVmt( GBaseWindow_VMT, pSelf)->OnDraw( pSelf, pDC );

	if( ((GBaseWindow*)pSelf)->nActive == 0 ){
		((GBaseWindow*)pSelf)->nActive = 1;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCBaseWindowクラスでは、特にクライアント領域と
 *						非クライアント領域の区別がないため、クライアント領域の
 *						呼び出しのみ行われる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnDraw(  void *pSelf, GWDC *pDC )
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
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域の描画処理を行う。
 *						GCBaseWindowクラスでは、特にクライアント領域と
 *						非クライアント領域の区別がないため、非クライアント
 *						領域の呼び出しは行わない。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnNcDraw(  void * pSelf, GWDC *pDC )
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
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GRect *pRefresh;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short nErase;	:背景描画有無(将来拡張用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。nEraseにより背景の再描画の有無を選択
 *						する *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRefreshがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_AddRefreshRect( void* pSelf, GRect *pRefresh, short fErase )
{
	GRect grRefresh;
	GBaseWindow *pParent;
	GPoint gptPos;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pRefresh == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	if( GWGetVmt( GBaseWindow_VMT, pSelf )->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grRefresh, 0  ) == TRUE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
		 fErase = GW_REFRESH_BGERASE;
#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			((GBaseWindow*)pSelf)->ulLayerDrawFlag |= 0x0000FFFF; 
			((GBaseWindow*)pSelf)->ulLayerDrawFlag |= 0xFFFF0000; 
		}
#endif /* _DISABLE_GLAYER_ */
	}else{
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
		}
#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			((GBaseWindow*)pSelf)->ulLayerDrawFlag |= 0x0000FFFF; 
			if( fErase != GW_REFRESH_BGNOERASE ){
				((GBaseWindow*)pSelf)->ulLayerDrawFlag |= 0xFFFF0000; 
			}
		}
#endif /* _DISABLE_GLAYER_ */
	}

	if( pRefresh == NULL ){
		if( GWGetVmt( GBaseWindow_VMT, pSelf )->MessageProcedure( pSelf, GM_GETTRANSFORMCLIENTRECT, (long)&grRefresh, 0  ) == FALSE ){
			GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh  );
		}
	}else{
		grRefresh = *pRefresh;
	}

#ifdef _OLD_REFRESH_
	GWGetVmt( GBaseWindow_VMT, pSelf )->ClientToScreen( pSelf, &grRefresh );
	GWGetVmt( GScreen_VMT, GWGetScreen() )->AddRefreshRect( GWGetScreen(), &grRefresh, fErase );
#else
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == FALSE ){
#endif /* _DISABLE_GLAYER_ */
		pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
		if( pParent != NULL ){
			GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
			GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
			GWGetVmt( GBaseWindow_VMT, pParent)->AddDirtyRect( pParent, &grRefresh, fErase );
		}
#ifndef	_DISABLE_GLAYER_
	}else{
		pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
		if( pParent != NULL ){
			GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
			GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
			GWGetVmt( GBaseWindow_VMT, pParent)->AddDirtyRectLayer( pParent, ((GBaseWindow*)pSelf)->usLayerID, &grRefresh, fErase );
		}
	}
#endif /* _DISABLE_GLAYER_ */
#endif

}

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GBaseWindow_MouseMove(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->OnMouseMove( pSelf, ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GBaseWindow_OnMouseMove(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ポインティングデバイス非クライアント領域移動処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GBaseWindow_OnNcMouseMove(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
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
long GBaseWindow_LButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->OnLButtonPress( pSelf, ulStatus, gptPoint );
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
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBaseWindow_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費するしない場合にはFALSEを、
 *						マウスイベントを消費しない場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBaseWindow_OnNcLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						クライアント領域に対する左マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_LButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->OnLButtonRelease( pSelf, ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnNcLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

#ifdef _ENABLE_RBUTTON_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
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
long GBaseWindow_RButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	return GWGetVmt( GBaseWindow_VMT, pSelf )->OnRButtonPress( pSelf, ulStatus, gptPoint );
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
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBaseWindow_OnRButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費するしない場合にはFALSEを、
 *						マウスイベントを消費しない場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBaseWindow_OnNcRButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						クライアント領域に対する左マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_RButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->OnRButtonRelease( pSelf, ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnRButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_OnNcRButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						キーイベントを消費しない場合にはFALSEを、
 *						消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBaseWindow_KeyPress(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_KeyRelease(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetFocus(  void * pSelf )
{
	GBaseWindow *pParent;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetFocusStatus( pSelf, TRUE );

	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	while( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pParent )->SetFocusStatus( pParent, TRUE );
		pParent = GWGetVmt( GBaseWindow_VMT, pParent )->GetParent( pParent );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_KillFocus(  void * pSelf )
{
	GBaseWindow *pParent;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetFocusStatus( pSelf, FALSE );
	
	/* 親オブジェクトに子オブジェクトがフォーカスを持っていないことを通知する */
	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	while( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pParent )->SetFocusStatus( pParent, FALSE );
		pParent = GWGetVmt( GBaseWindow_VMT, pParent )->GetParent( pParent );
	}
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
void GBaseWindow_Timer(  void * pSelf, unsigned short usTimerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ユーザ処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	-1:対応する処理が存在しない
 *						>=0:任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						無処理。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
long GBaseWindow_User(  void * pSelf, long lLParam, long lUParam )
{
	long lReturnValue = -1;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	GWGetVmt( GBaseWindow_VMT, pSelf )->OnUser( pSelf, lLParam, lUParam, &lReturnValue );
	return lReturnValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス情報設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GFocusInformation pFocusInfo;	;フォーカス情報
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス移動情報を設定する。
 *						オブジェクトに対するキー操作でオブジェクトが受け
 *						取らない仮想キーコードの場合は、この設定に従い
 *						フォーカスの移動を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pFocusInfoがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_SetFocusInformation( void * pSelf, GFocusInformation *pFocusInfo )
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
	if (pFocusInfo == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GBaseWindow*)pSelf)->pFocusInfo = pFocusInfo;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス情報取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォーカス情報へのポインタ
 *
 *	<description>	:	オブジェクトに対するフォーカス移動情報を取得する。
 *						オブジェクトに対するキー操作でオブジェクトが受け
 *						取らない仮想キーコードの場合は、この設定に従い
 *						フォーカスの移動を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GFocusInformation *GBaseWindow_GetFocusInformation( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->pFocusInfo;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usCharCode;	:文字コード
 *						(i)unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						文字コードとして1バイト分の文字がusCharCode
 *						に設定されている場合には、半角文字として処理し
 *						2バイト分の文字が設定されている場合には全角文字
 *						として処理する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_Char( void * pSelf, unsigned short usCharCode, unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクト終了処理要求発行
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている親オブジェクトに対し、
 *						自オブジェクトの終了処理要求を発行する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_Close( void * pSelf )
{
	GBaseWindow *pParent;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	GESetEvent( GECreateEventMessage( GM_DELETECHILD, pParent, (long)pSelf, 0 ), FALSE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)void *pChild:	;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、
 *						削除処理を実施する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBaseWindow_DeleteChild( void * pSelf, GBaseWindow *pChild )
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
	if (pChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ情報設定
 *
 *	<parameter>		:	void *pSelf;			:オブジェクト
 *						unsigned char ucType;	:メモリ管理情報種類
 *						unsigned char ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理情報を設定する。
 *
 */
void GBaseWindow_SetMemorySpace( void * pSelf, unsigned char ucType, unsigned char ucPlane )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GBaseWindow*)pSelf)->ucMemorySpaceType = ucType;
	((GBaseWindow*)pSelf)->ucMemorySpacePlane = ucPlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ情報取得
 *
 *	<parameter>		:	void *pSelf;			:オブジェクト
 *						unsigned char *ucType;	:メモリ管理情報種類
 *						unsigned char *ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理取得を設定する。
 *
 */
void GBaseWindow_GetMemorySpace( void * pSelf, unsigned char *ucType, unsigned char *ucPlane )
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
	if (ucType == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucPlane == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	*ucType = ((GBaseWindow*)pSelf)->ucMemorySpaceType;
	*ucPlane = ((GBaseWindow*)pSelf)->ucMemorySpacePlane;
}

/*  高速描画版処理追加 2003/07/15 >> */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:強制描画の状態
 *												FALSE:	強制描画なし
 *												TRUE:	強制描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの強制描画の状態を設定する。
 */
void GBaseWindow_SetDrawForceStatus( void *pSelf, short fStatus )
{
	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	強制描画状態
 *							FALSE:	強制描画なし
 *							TRUE:	強制描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GBaseWindow_GetDrawForceStatus( void *pSelf )
{
	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:再描画の状態
 *												FALSE:	再描画なし
 *												TRUE:	再描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの再描画の状態を設定する。
 */
void GBaseWindow_SetRedrawStatus( void *pSelf, short fStatus )
{
	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	再描画状態
 *							FALSE:	再描画なし
 *							TRUE:	再描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GBaseWindow_GetRedrawStatus( void *pSelf )
{
	return GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_REDRAW );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画状態クリア
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの描画状態をクリアする。
 */
void GBaseWindow_ClearDrawStatus( void *pSelf )
{
	GWGetVmt( GBaseWindow_VMT, pSelf )->SetRedrawStatus( pSelf, FALSE );
	GWGetVmt( GBaseWindow_VMT, pSelf )->SetDrawForceStatus( pSelf, FALSE );

#ifndef	_DISABLE_GLAYER_
	((GBaseWindow*)pSelf)->ulLayerDrawFlag = 0;
#endif /* _DISABLE_GLAYER_ */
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
void GBaseWindow_AddDirtyRect(	 void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, fErase );
	}
}
/*  高速描画版処理追加 2003/07/15 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GBaseWindow *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GBaseWindow_SetPrevTimerObject( void *pSelf, GBaseWindow *pbwPrev )
{
	((GBaseWindow*)pSelf)->gcbwPrevTimerObject = pbwPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	タイマ双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */

GBaseWindow* GBaseWindow_GetPrevTimerObject( void *pSelf )
{
	return ((GBaseWindow*)pSelf)->gcbwPrevTimerObject;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GBaseWindow *pbwNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GBaseWindow_SetNextTimerObject( void *pSelf, GBaseWindow *pbwNext  )
{
	((GBaseWindow*)pSelf)->gcbwNextTimerObject = pbwNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	タイマ双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GBaseWindow* GBaseWindow_GetNextTimerObject( void *pSelf )
{
	return ((GBaseWindow*)pSelf)->gcbwNextTimerObject;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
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
void GBaseWindow_AddDirtyRectLayer(	void *pSelf, unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRectLayer( pParent, usLayerID, &grRefresh, fErase );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayerID;	:対象レイヤ
 *						(i)short fStatus;	:強制描画の状態
 *												FALSE:	強制描画なし
 *												TRUE:	強制描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの強制描画の状態を設定する。
 */
void GBaseWindow_SetDrawForceStatusLayer( void *pSelf, unsigned short usLayerID, short nStatus )
{
	unsigned long ulDrawForce =	0x00010000;
	if( nStatus == TRUE ){
		((GBaseWindow*)pSelf)->ulLayerDrawFlag = (((GBaseWindow*)pSelf)->ulLayerDrawFlag & (~(ulDrawForce << ( usLayerID - 1 )))) | ( ulDrawForce << ( usLayerID - 1 ) );
	}else{
		((GBaseWindow*)pSelf)->ulLayerDrawFlag = (((GBaseWindow*)pSelf)->ulLayerDrawFlag & (~(ulDrawForce << ( usLayerID - 1 ))));
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayerID;	:対象レイヤ
 *
 *	<return>		:	強制描画状態
 *							FALSE:	強制描画なし
 *							TRUE:	強制描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GBaseWindow_GetDrawForceStatusLayer( void *pSelf, unsigned short usLayerID )
{
	unsigned long ulDrawForce =	0x00010000;
	if( ((GBaseWindow*)pSelf)->ulLayerDrawFlag & (ulDrawForce << ( usLayerID - 1 )) ){
		return TRUE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayerID;	:対象レイヤ
 *						(i)short fStatus;	:再描画の状態
 *												FALSE:	再描画なし
 *												TRUE:	再描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの再描画の状態を設定する。
 */
void GBaseWindow_SetRedrawStatusLayer( void *pSelf, unsigned short usLayerID, short nStatus )
{
	unsigned long ulRedraw =	0x00000001;
	if( nStatus == TRUE ){
		((GBaseWindow*)pSelf)->ulLayerDrawFlag = (((GBaseWindow*)pSelf)->ulLayerDrawFlag & (~(ulRedraw << ( usLayerID - 1 )))) | ( ulRedraw << ( usLayerID - 1 ) );
	}else{
		((GBaseWindow*)pSelf)->ulLayerDrawFlag = (((GBaseWindow*)pSelf)->ulLayerDrawFlag & (~(ulRedraw << ( usLayerID - 1 ))));
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayerID;	:対象レイヤ
 *
 *	<return>		:	再描画状態
 *							FALSE:	再描画なし
 *							TRUE:	再描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GBaseWindow_GetRedrawStatusLayer(	void *pSelf, unsigned short usLayerID )
{
	unsigned long ulRedraw =	0x00000001;
	if( ((GBaseWindow*)pSelf)->ulLayerDrawFlag & (ulRedraw << ( usLayerID - 1 )) ){
		return TRUE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayerID;	:レイヤID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのレイヤIDを設定する。
 */
void GBaseWindow_SetLayerID( void *pSelf, unsigned short usLayerID )
{
	((GBaseWindow*)pSelf)->usLayerID = usLayerID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	レイヤID
 *
 *	<description>	:	オブジェクトのレイヤIDを取得する。
 */
unsigned short GBaseWindow_GetLayerID( void *pSelf )
{
	return ((GBaseWindow*)pSelf)->usLayerID;
}
#endif /* _DISABLE_GLAYER_ */

short GBaseWindow_SetTransformBounds( void *pSelf, GRect *pRect )
{
	((GBaseWindow*)pSelf)->fTransformBounds = TRUE;
	memcpy( &((GBaseWindow*)pSelf)->grTransformBounds, pRect, sizeof(GRect) );
	return ((GBaseWindow*)pSelf)->fTransformBounds;
}

short GBaseWindow_GetTransformBounds( void *pSelf, GRect *pRect )
{
	memcpy( pRect, &((GBaseWindow*)pSelf)->grTransformBounds, sizeof(GRect) );
	return ((GBaseWindow*)pSelf)->fTransformBounds;
}

/*
 *	<histroy>		:	2005.03.01	K. Hara
 *						- 原点座標がかならず0になっていたのでエフェクト結果が
 *						  反映されるよう修正（回転・傾斜等のアニメーション時に
 *						  クリッピング範囲がずれる不具合に対応）
 *
 */
short GBaseWindow_GetTransformClientRect( void *pSelf, GRect *pRect )
{
	*pRect = ((GBaseWindow*)pSelf)->grTransformBounds;
	GROffsetRect( pRect, (short)(-((GBaseWindow*)pSelf)->nX), (short)(-((GBaseWindow*)pSelf)->nY) );

	return ((GBaseWindow*)pSelf)->fTransformBounds;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画イメージデータの保持
 *
 *	<parameter>		:	(i)void *pSelf				:　自オブジェクトへのポインタ
 *						(i)HGVRAM hGVram			:　VRAMハンドル
 *						(i)GBitBltSrc tBitBltSrc	:　アニメーション用BitBlt元パラメータ
 *
 *
 *	<return>		:	NULL以外	：　保持成功
 *						NULL		：	保持失敗（メモリ不足等）
 *
 *	<description>	:	フレームバッファ上に描画されているコントロールのイメージを
 *						GENIFA2が管理するヒープメモリ上にコピーし、
 *						オブジェクト内で保持する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						hGVramがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *
 */
void *GBaseWindow_HoldImageData(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc)
{
	short	nLoop;
	void	*pSrcImage;
	void	*pDstImage;
	void	*pSrcAlpha;
	void	*pDstAlpha;
	int		nBpp;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifdef CHECK_PARAMETER
	if (hGVram == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	nBpp = hGVram->nBitsPerPixel / 8;

	/* イメージデータ領域確保 */
	((GBaseWindow *)pSelf)->pvImageData = (void *)GMMemoryAlloc(GMEM_SPACE_USER, 0, (tBitBltSrc.nDrawHeight * tBitBltSrc.nDrawWidth * nBpp));
	if( ((GBaseWindow *)pSelf)->pvImageData == NULL ){
/*#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif*/
		return NULL;
	}

	/* α値データ領域確保 */
	((GBaseWindow *)pSelf)->pvAlphaData = (void *)GMMemoryAlloc(GMEM_SPACE_USER, 0, (tBitBltSrc.nDrawHeight * tBitBltSrc.nDrawWidth));
	if( ((GBaseWindow *)pSelf)->pvAlphaData == NULL ){
/*#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif*/
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GBaseWindow *)pSelf)->pvImageData);
		((GBaseWindow *)pSelf)->pvImageData = NULL;
		return NULL;
	}

	for(nLoop = 0 ; nLoop < tBitBltSrc.nDrawHeight ; nLoop++)
	{
		/* イメージデータ保持 */
		pSrcImage = ((unsigned char *)hGVram->pcFrameBuffer)
			+ (nLoop * hGVram->nWidth        * nBpp);
		pDstImage = ((unsigned char *)((GBaseWindow *)pSelf)->pvImageData)
			+ (nLoop * tBitBltSrc.nDrawWidth * nBpp);
		memcpy(pDstImage, pSrcImage, (tBitBltSrc.nDrawWidth * nBpp));

		/* α値データ保持 */
		pSrcAlpha = ((unsigned char *)hGVram->pcAlphaFrameBuffer)
			+ (nLoop * hGVram->nWidth);
		pDstAlpha = ((unsigned char *)((GBaseWindow *)pSelf)->pvAlphaData)
			+ (nLoop * tBitBltSrc.nDrawWidth);
		memcpy(pDstAlpha, pSrcAlpha, tBitBltSrc.nDrawWidth);
	}

	return ((GBaseWindow *)pSelf)->pvImageData;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画イメージデータの取得
 *
 *	<parameter>		:	(i)void *pSelf				:　自オブジェクトへのポインタ
 *						(i)HGVRAM hGVram			:　VRAMハンドル
 *						(i)GBitBltSrc tBitBltSrc	:　アニメーション用BitBlt元パラメータ
 *
 *
 *	<return>		:	NULL以外	：　保持データ有り
 *						NULL		：	保持データ無し
 *
 *	<description>	:	コントロールオブジェクト内に保持されている
 *						描画結果のイメージを呼び出し元に返却する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						hGVramがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *
 */
void *GBaseWindow_GetImageData(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc)
{
	short	nLoop;
	void	*pSrcImage;
	void	*pDstImage;
	void	*pSrcAlpha;
	void	*pDstAlpha;
	int		nBpp;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifdef CHECK_PARAMETER
	if (hGVram == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	nBpp = hGVram->nBitsPerPixel / 8;

	if((((GBaseWindow *)pSelf)->pvImageData != NULL) && (((GBaseWindow *)pSelf)->pvAlphaData != NULL))
	{
		for(nLoop = 0 ; nLoop < tBitBltSrc.nHeight ; nLoop++)
		{
			/* イメージデータ取得 */
			pDstImage = hGVram->pcFrameBuffer + (nLoop * hGVram->nWidth * nBpp);
			pSrcImage = (unsigned char *)((GBaseWindow *)pSelf)->pvImageData + (nLoop * tBitBltSrc.nDrawWidth * nBpp);
			memcpy(pDstImage, pSrcImage, (tBitBltSrc.nDrawWidth * nBpp));

			/* α値データ取得 */
			pDstAlpha = hGVram->pcAlphaFrameBuffer + (nLoop * hGVram->nWidth);
			pSrcAlpha = (unsigned char *)((GBaseWindow *)pSelf)->pvAlphaData + (nLoop * tBitBltSrc.nDrawWidth);
			memcpy(pDstAlpha, pSrcAlpha, tBitBltSrc.nDrawWidth);
		}
	}

	return ((GBaseWindow *)pSelf)->pvImageData;
}

/*
 *	<histroy>		:  1.60          関数作成
 *
 *	<summary>		:	描画イメージデータの破棄
 *
 *	<parameter>		:	(i)void *pSelf;		:自オブジェクトへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロールオブジェクト内に保持されている描画結果の
 *						イメージを破棄する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *
 */
void GBaseWindow_CleanImageData(void *pSelf)
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* イメージデータ領域開放 */
	if(((GBaseWindow *)pSelf)->pvImageData != NULL) {
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GBaseWindow *)pSelf)->pvImageData);
		((GBaseWindow *)pSelf)->pvImageData = NULL;
	}

	/* α値データ領域開放 */
	if(((GBaseWindow *)pSelf)->pvAlphaData != NULL) {
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GBaseWindow *)pSelf)->pvAlphaData);
		((GBaseWindow *)pSelf)->pvAlphaData = NULL;
	}

	return;
}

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
void GBaseWindow_Active( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GBaseWindow*)pSelf)->nActive == 1 ){
		GWGetVmt( GBaseWindow_VMT, pSelf)->OnActive( pSelf );
		((GBaseWindow*)pSelf)->nActive = 2;
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト初回表示後コールバック処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェク
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの初回表示処理後に呼び出される関数。
 */
void GBaseWindow_OnActive( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	Active状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)short nActive:	:アクティブ状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	Active状態を設定する。
 *							0:初回表示未実施
 *							1:初回表示実施、OnActive呼出し未実施
 *							2:初回表示実施、OnActive呼出し実施
 */
void GBaseWindow_SetActiveStatus( void *pSelf, short nActive )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GBaseWindow*)pSelf)->nActive = nActive;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	Active状態取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *
 *	<return>		:	Active状態
 *							0:初回表示未実施
 *							1:初回表示実施、OnActive呼出し未実施
 *							2:初回表示実施、OnActive呼出し実施
 *
 *	<description>	:	Active状態を取得する。
 */
short GBaseWindow_GetActiveStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GBaseWindow*)pSelf)->nActive;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのCreate処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)GBaseWindow *pParent;	:親オブジェクト
 *						(o)short *pReturnValue;	:Create戻り値格納
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのCreate処理の最後に呼び出されるコールバック処理。
 */
void GBaseWindow_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 */
void GBaseWindow_PreDelete( void *pSelf )
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPreKeyPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *						(o)long * pReturnValue;		:KeyPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GBaseWindow_PreKeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPreKeyRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GBaseWindow_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのUser処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェク
 *						(i)long lLParam;		:付加情報
 *						(i)long lUParam;		:付加情報
 *						(o)long * pReturnValue;	:Userの戻り値を格納する変数のポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのUser処理の最後に呼び出されるコールバック処理。
 */
void GBaseWindow_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue )
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GBaseWindow_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GBaseWindow_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPaint処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)GWDC *pDC;				:描画デバイスコンテキスト
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのPaint処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GBaseWindow_PrePaint( void *pSelf, GWDC *pDC )
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのTimer処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)unsigned short usTimerID;:タイマID
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのTimer処理の最後に呼び出されるコールバック処理。
 */
void GBaseWindow_OnTimer( void *pSelf, unsigned short usTimerID )
{
}

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)void *pSelf;			:自オブジェクトへのポインタ
 *						(i)short nActive;		:使用する座標値番号(0～255)
 *
 *	<return>		:	TRUE :正常終了
 *						FALSE:異常終了(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	2005.11.30	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GBaseWindow_SetActiveCoordinate(void *pSelf, short nActive)
{
	GBaseWindow *	pBaseWindow = (GBaseWindow *)pSelf;

	if(pSelf == NULL) {
#ifdef	CHECK_PARAMETER
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
#endif/*CHECK_PARAMETER*/
		/* 異常終了		*/
		return FALSE;
	}
	if(nActive < 0 || nActive > MAX_NUM_COORDINATE) {
#ifdef	CHECK_PARAMETER
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
#endif/*CHECK_PARAMETER*/
		/* 異常終了		*/
		return FALSE;
	}

	/* 初期化(インポート)の確認		*/
	if(pBaseWindow->pgbCoords == NULL) {
		/* 異常終了		*/
		return FALSE;
	}

	/* 座標値を複数座標配列からオブジェクト内にコピーして使用する	*/
	pBaseWindow->nX      = pBaseWindow->pgbCoords[nActive].nX;		/*		*/
	pBaseWindow->nY      = pBaseWindow->pgbCoords[nActive].nY;		/*		*/
	pBaseWindow->nWidth  = pBaseWindow->pgbCoords[nActive].nWidth;	/*		*/
	pBaseWindow->nHeight = pBaseWindow->pgbCoords[nActive].nHeight;	/*		*/

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/


//  GUIデータベース対応 >>
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 */
void GBaseWindow_OnUpdateDB( void* pSelf, void* pParam )
{
}
//  GUIデータベース対応 <<

short GBaseWindow_IsMousePointInBounds( void* pSelf, GPoint gptPoint )
{
	GRect grClient;

	/* 不感領域の計算 */
	/* クライアント領域の矩形座標値を取得 */
	if( GWGetVmt(GBaseWindow_VMT, pSelf)->MessageProcedure(pSelf, GM_GETTRANSFORMBOUNDS, (long)&grClient, 0)){
		/* GCFrameAnimationPanel::OnLButtonRelease内でgptPointがクライアント*/
		/* 矩形の左上座標を原点にするようにオフセットされているのでここでは	*/
		/* クライアント領域をオフセットさせて調整する						*/
		grClient.nXmin -= grClient.nXmin;
		grClient.nXmax -= grClient.nXmin;
		grClient.nYmin -= grClient.nYmin;
		grClient.nYmax -= grClient.nYmin;
	}
	else {
		GWGetVmt( GBaseWindow_VMT,pSelf )->GetClientRect(pSelf, &grClient);
	}

	return GRPointInRect( &gptPoint, &grClient );
}

