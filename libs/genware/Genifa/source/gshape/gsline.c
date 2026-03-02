#include <stdlib.h>
#include <string.h>
#include <gsline.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSLine用関数テーブル
 *
 *	<description>	:	GSLineおよびその親クラスで定義している関数
 *						テーブル構造体である。GSLineおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSLine_VMT vmt=
{
	/* GSLineShape	>> */
	/* GBaseWindow	>> */
	GSLine_MessageProcedure,
	GSLine_CallBackMessageProcedure,
	GSLine_GetType,
	GSLine_GetID,
	GSLine_GetXPosition,
	GSLine_GetYPosition,
	GSLine_GetPosition,
	GSLine_GetWidth,
	GSLine_GetHeight,
	GSLine_GetSize,
	GSLine_SetBounds,
	GSLine_GetBounds,
	GSLine_CalcClientRect,
	GSLine_GetClientRect,
	GSLine_ClientToScreen,
	GSLine_GetStyle,
	GSLine_SetVisibleStatus,
	GSLine_GetVisibleStatus,
	GSLine_SetEnableStatus,
	GSLine_GetEnableStatus,
	GSLine_SetConsumableStatus,
	GSLine_GetConsumableStatus,
	GSLine_SetCaptionStatus,
	GSLine_GetCaptionStatus,
	GSLine_SetFocusStatus,
	GSLine_GetFocusStatus,
	GSLine_SetStyleStatus,
	GSLine_GetStyleStatus,
	GSLine_SetParent,
	GSLine_GetParent,
	GSLine_SetFocusInformation,
	GSLine_GetFocusInformation,
	GSLine_Create,
	GSLine_Delete,
	GSLine_ImportProperty,
	GSLine_ExportProperty,
	GSLine_Paint,
	GSLine_OnDraw,
	GSLine_OnNcDraw,
	GSLine_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSLine_MouseMove,
	GSLine_OnMouseMove,
	GSLine_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSLine_LButtonPress,
	GSLine_OnLButtonPress,
	GSLine_OnNcLButtonPress,
	GSLine_LButtonRelease,
	GSLine_OnLButtonRelease,
	GSLine_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSLine_RButtonPress,
	GSLine_OnRButtonPress,
	GSLine_OnNcRButtonPress,
	GSLine_RButtonRelease,
	GSLine_OnRButtonRelease,
	GSLine_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSLine_KeyPress,
	GSLine_KeyRelease,
	GSLine_SetFocus,
	GSLine_KillFocus,
	GSLine_Timer,
	GSLine_User,
	GSLine_Char,
	GSLine_Close,
	GSLine_DeleteChild,
	GSLine_SetMemorySpace,
	GSLine_GetMemorySpace,
	GSLine_SetDrawForceStatus,
	GSLine_GetDrawForceStatus,
	GSLine_SetRedrawStatus,
	GSLine_GetRedrawStatus,
	GSLine_ClearDrawStatus,
	GSLine_AddDirtyRect,
	GSLine_SetPrevTimerObject,
	GSLine_GetPrevTimerObject,
	GSLine_SetNextTimerObject,
	GSLine_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSLine_AddDirtyRectLayer,
	GSLine_SetDrawForceStatusLayer,
	GSLine_GetDrawForceStatusLayer,
	GSLine_SetRedrawStatusLayer,
	GSLine_GetRedrawStatusLayer,
	GSLine_SetLayerID,
	GSLine_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSLine_HoldImageData,
	GSLine_GetImageData,
	GSLine_CleanImageData,
	GSLine_Active,
	GSLine_OnActive,
	GSLine_SetActiveStatus,
	GSLine_GetActiveStatus,

	GSLine_OnCreate,
	GSLine_PreDelete,
	GSLine_PreKeyPress,
	GSLine_PreKeyRelease,
	GSLine_OnUser,
	GSLine_PrePress,
	GSLine_PreRelease,
	GSLine_PrePaint,
	GSLine_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSLine_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSLine_OnUpdateDB,	/* GUIデータベース対応 */
	GSLine_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSLine_SetPenColor,
	GSLine_GetPenColor,
	GSLine_SetPenDash,
	GSLine_GetPenDash,
	GSLine_SetPenSize,
	GSLine_GetPenSize,
	GSLine_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSLine_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GSLineShape	<< */

	GSLine_SetLine,
	GSLine_GetLine,
	GSLine_SetStartPoint,
	GSLine_GetStartPoint,
	GSLine_SetEndPoint,
	GSLine_GetEndPoint,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSLine関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSLineオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSLine_VMT *GWGetGSLineVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSLineオブジェクトのメモリを確保し、初期化を実施する。
 */
GSLine* GWNewGSLine( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSLine *pNewObject;

/* 	pNewObject = (GSLine*)malloc(sizeof(GSLine)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSLine*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSLine));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSLine) );

	GWInitGSLine( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSLine* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSLineオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSLine( GSLine* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGLineShape( (GLineShape*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GSLINE;

	GDMZeroClear( &pSelf->glLine, sizeof(GLine) );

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
 *						GSLineでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSLine )
GInheritMP( GLineShape )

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
 *						GSLineでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSLine )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形直線設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GLine *pLine;	:直線図形の直線
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の直線を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pLineがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_SetLine( void * pSelf, GLine *pLine )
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
	if (pLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GSLine*)pSelf)->glLine = *pLine;

	GWGetVmt( GSLine_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形直線設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GLine *pLine;	:直線図形の直線
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の直線を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pLineがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_GetLine( void * pSelf, GLine *pLine )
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
	if (pLine == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*pLine = ((GSLine*)pSelf)->glLine;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形始点設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint *pPoint;	:直線図形の始点
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の始点を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_SetStartPoint( void *pSelf, GPoint *pPoint )
{
	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( ((GSLine*)pSelf)->glLine.nX1 == pPoint->nX ) &&
		( ((GSLine*)pSelf)->glLine.nY1 == pPoint->nY ) ){
		return;
	}
#endif

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GSLine_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );

	/* 始点取得 */
	GPTGetPoint( pPoint, &((GSLine*)pSelf)->glLine.nX1, &((GSLine*)pSelf)->glLine.nY1 );

	/* 始点と終点で外周矩形再構築 */
	GRSetRect( &grBounds,	((GSLine*)pSelf)->glLine.nX1, ((GSLine*)pSelf)->glLine.nY1, 
							((GSLine*)pSelf)->glLine.nX2, ((GSLine*)pSelf)->glLine.nY2 );

	/* 外周矩形設定 */
	GWGetVmt( GSLine_VMT, pSelf)->SetBounds( pSelf, &grBounds );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GSLine_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形始点取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GPoint *pPoint;	:直線図形の始点を格納する
 *											 変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の始点を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_GetStartPoint( void *pSelf, GPoint *pPoint)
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
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GPTSetPoint( pPoint, ((GSLine*)pSelf)->glLine.nX1, ((GSLine*)pSelf)->glLine.nY1 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形終点設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint *pPoint;	直線の始点
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の終点を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_SetEndPoint( void *pSelf, GPoint *pPoint )
{
	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( ((GSLine*)pSelf)->glLine.nX2 == pPoint->nX ) &&
		( ((GSLine*)pSelf)->glLine.nY2 == pPoint->nY ) ){
		return;
	}
#endif

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GSLine_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );

	/* 始点取得 */
	GPTGetPoint( pPoint, &((GSLine*)pSelf)->glLine.nX2, &((GSLine*)pSelf)->glLine.nY2 );

	/* 始点と終点で外周矩形再構築 */
	GRSetRect( &grBounds,	((GSLine*)pSelf)->glLine.nX1, ((GSLine*)pSelf)->glLine.nY1, 
							((GSLine*)pSelf)->glLine.nX2, ((GSLine*)pSelf)->glLine.nY2 );

	/* 外周矩形設定 */
	GWGetVmt( GSLine_VMT, pSelf)->SetBounds( pSelf, &grBounds );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GSLine_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線終点取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GPoint *pPoint;	直線図形の終点を格納する
 *											変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の終点を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_GetEndPoint(void *pSelf, GPoint *pPoint)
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
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GPTSetPoint( pPoint, ((GSLine*)pSelf)->glLine.nX2, ((GSLine*)pSelf)->glLine.nY2 );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSLineProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGSLineオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSLineProperty*にキャストしている。
 *						GSLineProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSLine_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport )
{
	GSLineProperty *pProperty;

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

	if(	GWGetGLineShapeVMT()->ImportProperty( (GLineShape*)pSelf, pImport ) == FALSE )
		return FALSE;

	pProperty = (GSLineProperty*)pImport;

	((GSLine*)pSelf)->glLine = pProperty->glLine;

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
 *											 GSLineProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GSLineオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSLineProperty*にキャストしている。
 *						引数にはGSLineProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GSLineProperty *pProperty;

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

	GWGetGLineShapeVMT()->ExportProperty( (GLineShape*)pSelf, pExport );

	pProperty = (GSLineProperty*)pExport;

	pProperty->glLine = ((GSLine*)pSelf)->glLine;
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
 *	<description>	:	GSLineオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLine_OnDraw( void * pSelf, GWDC *pDC )
{
	GRect grClient;
	HGDRAW hDraw;
#if		(_USE_MULTI_COORDINATE_ != 0)
	short nX1,nX2,nY1,nY2;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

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
	GWGetVmt( GSLine_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSLine_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

#if		(_USE_MULTI_COORDINATE_ != 0)

	if( ((GSLine*)pSelf)->glLine.nX1 < ((GSLine*)pSelf)->glLine.nX2 ){
		nX1 = grClient.nXmin;	
		nX2 = grClient.nXmax;	
	}
	else{
		nX1 = grClient.nXmax;	
		nX2 = grClient.nXmin;	
	}

	if( ((GSLine*)pSelf)->glLine.nY1 < ((GSLine*)pSelf)->glLine.nY2 ){
		nY1 = grClient.nYmin;	
		nY2 = grClient.nYmax;	
	}
	else{
		nY1 = grClient.nYmax;	
		nY2 = grClient.nYmin;	
	}

	GDMoveTo( hDraw, nX1, nY1 );
	GDLineTo(  hDraw, nX2, nY2 );
#else

	GDMoveTo( hDraw, (short)(((GSLine*)pSelf)->glLine.nX1 - GWGetVmt( GSLine_VMT, pSelf)->GetXPosition( pSelf )), (short)(((GSLine*)pSelf)->glLine.nY1 - GWGetVmt( GSLine_VMT, pSelf)->GetYPosition( pSelf )) );
	GDLineTo(  hDraw, (short)(((GSLine*)pSelf)->glLine.nX2 - GWGetVmt( GSLine_VMT, pSelf)->GetXPosition( pSelf )), (short)(((GSLine*)pSelf)->glLine.nY2 - GWGetVmt( GSLine_VMT, pSelf)->GetYPosition( pSelf )) );

#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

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
void GSLine_SetBounds( void* pSelf, GRect *pBounds )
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

	if( ((GSLine*)pSelf)->glLine.nX1 < ((GSLine*)pSelf)->glLine.nX2 ){
		((GSLine*)pSelf)->glLine.nX1 = pBounds->nXmin;	
		((GSLine*)pSelf)->glLine.nX2 = pBounds->nXmax;	
	}
	else{
		((GSLine*)pSelf)->glLine.nX1 = pBounds->nXmax;	
		((GSLine*)pSelf)->glLine.nX2 = pBounds->nXmin;	
	}

	if( ((GSLine*)pSelf)->glLine.nY1 < ((GSLine*)pSelf)->glLine.nY2 ){
		((GSLine*)pSelf)->glLine.nY1 = pBounds->nYmin;	
		((GSLine*)pSelf)->glLine.nY2 = pBounds->nYmax;	
	}
	else{
		((GSLine*)pSelf)->glLine.nY1 = pBounds->nYmax;	
		((GSLine*)pSelf)->glLine.nY2 = pBounds->nYmin;	
	}
}
