#include <stdlib.h>
#include <string.h>
#include <gsrrect.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSRRect用関数テーブル
 *
 *	<description>	:	GSRRectおよびその親クラスで定義している関数
 *						テーブル構造体である。GSRRectおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSRRect_VMT vmt=
{
	/* GShape	>> */
	/* GBaseWindow	>> */
	GSRRect_MessageProcedure,
	GSRRect_CallBackMessageProcedure,
	GSRRect_GetType,
	GSRRect_GetID,
	GSRRect_GetXPosition,
	GSRRect_GetYPosition,
	GSRRect_GetPosition,
	GSRRect_GetWidth,
	GSRRect_GetHeight,
	GSRRect_GetSize,
	GSRRect_SetBounds,
	GSRRect_GetBounds,
	GSRRect_CalcClientRect,
	GSRRect_GetClientRect,
	GSRRect_ClientToScreen,
	GSRRect_GetStyle,
	GSRRect_SetVisibleStatus,
	GSRRect_GetVisibleStatus,
	GSRRect_SetEnableStatus,
	GSRRect_GetEnableStatus,
	GSRRect_SetConsumableStatus,
	GSRRect_GetConsumableStatus,
	GSRRect_SetCaptionStatus,
	GSRRect_GetCaptionStatus,
	GSRRect_SetFocusStatus,
	GSRRect_GetFocusStatus,
	GSRRect_SetStyleStatus,
	GSRRect_GetStyleStatus,
	GSRRect_SetParent,
	GSRRect_GetParent,
	GSRRect_SetFocusInformation,
	GSRRect_GetFocusInformation,
	GSRRect_Create,
	GSRRect_Delete,
	GSRRect_ImportProperty,
	GSRRect_ExportProperty,
	GSRRect_Paint,
	GSRRect_OnDraw,
	GSRRect_OnNcDraw,
	GSRRect_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSRRect_MouseMove,
	GSRRect_OnMouseMove,
	GSRRect_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSRRect_LButtonPress,
	GSRRect_OnLButtonPress,
	GSRRect_OnNcLButtonPress,
	GSRRect_LButtonRelease,
	GSRRect_OnLButtonRelease,
	GSRRect_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSRRect_RButtonPress,
	GSRRect_OnRButtonPress,
	GSRRect_OnNcRButtonPress,
	GSRRect_RButtonRelease,
	GSRRect_OnRButtonRelease,
	GSRRect_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSRRect_KeyPress,
	GSRRect_KeyRelease,
	GSRRect_SetFocus,
	GSRRect_KillFocus,
	GSRRect_Timer,
	GSRRect_User,
	GSRRect_Char,
	GSRRect_Close,
	GSRRect_DeleteChild,
	GSRRect_SetMemorySpace,
	GSRRect_GetMemorySpace,
	GSRRect_SetDrawForceStatus,
	GSRRect_GetDrawForceStatus,
	GSRRect_SetRedrawStatus,
	GSRRect_GetRedrawStatus,
	GSRRect_ClearDrawStatus,
	GSRRect_AddDirtyRect,
	GSRRect_SetPrevTimerObject,
	GSRRect_GetPrevTimerObject,
	GSRRect_SetNextTimerObject,
	GSRRect_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSRRect_AddDirtyRectLayer,
	GSRRect_SetDrawForceStatusLayer,
	GSRRect_GetDrawForceStatusLayer,
	GSRRect_SetRedrawStatusLayer,
	GSRRect_GetRedrawStatusLayer,
	GSRRect_SetLayerID,
	GSRRect_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSRRect_HoldImageData,
	GSRRect_GetImageData,
	GSRRect_CleanImageData,
	GSRRect_Active,
	GSRRect_OnActive,
	GSRRect_SetActiveStatus,
	GSRRect_GetActiveStatus,

	GSRRect_OnCreate,
	GSRRect_PreDelete,
	GSRRect_PreKeyPress,
	GSRRect_PreKeyRelease,
	GSRRect_OnUser,
	GSRRect_PrePress,
	GSRRect_PreRelease,
	GSRRect_PrePaint,
	GSRRect_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSRRect_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSRRect_OnUpdateDB,	/* GUIデータベース対応 */
	GSRRect_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSRRect_SetPenColor,
	GSRRect_GetPenColor,
	GSRRect_SetPenDash,
	GSRRect_GetPenDash,
	GSRRect_SetPenSize,
	GSRRect_GetPenSize,
	GSRRect_SetBrush,
	GSRRect_GetBrush,
	GSRRect_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSRRect_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSRRect関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSRRectオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSRRect_VMT *GWGetGSRRectVMT()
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
 *	<description>	:	GSRRectオブジェクトのメモリを確保し、初期化を実施する。
 */
GSRRect* GWNewGSRRect()
{
	unsigned char ucType,ucPlane;
	GSRRect *pNewObject;

/* 	pNewObject = (GSRRect*)malloc(sizeof(GSRRect)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSRRect*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSRRect));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSRRect) );

	GWInitGSRRect( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSRRect* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSRRectオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSRRect( GSRRect* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSRRECT;
	pSelf->nRoundX = 0;
	pSelf->nRoundY = 0;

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
 *						GSRRectでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSRRect )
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
 *						GSRRectでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSRRect )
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
 *	<description>	:	GSRRectオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSRRect_OnDraw( void *pSelf, GWDC *pDC )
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
	GWGetVmt( GSRRect_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSRRect_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDDrawRRect( hDraw, &grClient, ((GSRRect*)pSelf)->nRoundX, ((GSRRect*)pSelf)->nRoundY );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の水平方向半径設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 * 						(i)short nRoundX:	;角の弧の水平方向半径
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の水平方向半径の設定を行う。
 *
 */
void GSRRect_SetRoundX( void *pSelf, short nRoundX )
{
	((GSRRect*)pSelf)->nRoundX = nRoundX;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の垂直方向半径設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nRoundY:	;角の弧の垂直方向半径
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の垂直方向半径の設定を行う。
 *
 */
void GSRRect_SetRoundY( void *pSelf, short nRoundY )
{
	((GSRRect*)pSelf)->nRoundY = nRoundY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の水平方向半径取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	角の弧の水平方向半径
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の水平方向半径の取得を行う。
 *
 */
short GSRRect_GetRoundX( void *pSelf )
{
	return ((GSRRect*)pSelf)->nRoundX;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の垂直方向半径取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	角の弧の垂直方向半径
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の垂直方向半径の取得を行う。
 *
 */
short GSRRect_GetRoundY(void *pSelf )
{
	return ((GSRRect*)pSelf)->nRoundY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSRRectProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGSRRectオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSRRectProperty*にキャストしている。
 *						GSRRectProperty*をGBaseWindowProperty*に変更して
 *						渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSRRect_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport )
{
	GSRRectProperty *pProperty;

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

	if(	GWGetGShapeVMT()->ImportProperty( (GShape*)pSelf, pImport ) == FALSE )
		return FALSE;

	pProperty = (GSRRectProperty*)pImport;
	((GSRRect*)pSelf)->nRoundX = pProperty->nRoundX;
	((GSRRect*)pSelf)->nRoundY = pProperty->nRoundY;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSRRectProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GSRRectオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSRRectProperty*にキャストしている。
 *						引数にはGSRRectProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSRRect_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GSRRectProperty *pProperty;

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

	GWGetGShapeVMT()->ExportProperty( (GShape*)pSelf, pExport );

	pProperty = (GSRRectProperty*)pExport;
	pProperty->nRoundX = ((GSRRect*)pSelf)->nRoundX;
	pProperty->nRoundY = ((GSRRect*)pSelf)->nRoundY;
}
