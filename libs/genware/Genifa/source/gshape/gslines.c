#include <stdlib.h>
#include <string.h>
#include <gslines.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSLines用関数テーブル
 *
 *	<description>	:	GSLinesおよびその親クラスで定義している関数
 *						テーブル構造体である。GSLinesおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSLines_VMT vmt=
{
	/* GSLineShape	>> */
	/* GBaseWindow	>> */
	GSLines_MessageProcedure,
	GSLines_CallBackMessageProcedure,
	GSLines_GetType,
	GSLines_GetID,
	GSLines_GetXPosition,
	GSLines_GetYPosition,
	GSLines_GetPosition,
	GSLines_GetWidth,
	GSLines_GetHeight,
	GSLines_GetSize,
	GSLines_SetBounds,
	GSLines_GetBounds,
	GSLines_CalcClientRect,
	GSLines_GetClientRect,
	GSLines_ClientToScreen,
	GSLines_GetStyle,
	GSLines_SetVisibleStatus,
	GSLines_GetVisibleStatus,
	GSLines_SetEnableStatus,
	GSLines_GetEnableStatus,
	GSLines_SetConsumableStatus,
	GSLines_GetConsumableStatus,
	GSLines_SetCaptionStatus,
	GSLines_GetCaptionStatus,
	GSLines_SetFocusStatus,
	GSLines_GetFocusStatus,
	GSLines_SetStyleStatus,
	GSLines_GetStyleStatus,
	GSLines_SetParent,
	GSLines_GetParent,
	GSLines_SetFocusInformation,
	GSLines_GetFocusInformation,
	GSLines_Create,
	GSLines_Delete,
	GSLines_ImportProperty,
	GSLines_ExportProperty,
	GSLines_Paint,
	GSLines_OnDraw,
	GSLines_OnNcDraw,
	GSLines_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSLines_MouseMove,
	GSLines_OnMouseMove,
	GSLines_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSLines_LButtonPress,
	GSLines_OnLButtonPress,
	GSLines_OnNcLButtonPress,
	GSLines_LButtonRelease,
	GSLines_OnLButtonRelease,
	GSLines_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSLines_RButtonPress,
	GSLines_OnRButtonPress,
	GSLines_OnNcRButtonPress,
	GSLines_RButtonRelease,
	GSLines_OnRButtonRelease,
	GSLines_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSLines_KeyPress,
	GSLines_KeyRelease,
	GSLines_SetFocus,
	GSLines_KillFocus,
	GSLines_Timer,
	GSLines_User,
	GSLines_Char,
	GSLines_Close,
	GSLines_DeleteChild,
	GSLines_SetMemorySpace,
	GSLines_GetMemorySpace,
	GSLines_SetDrawForceStatus,
	GSLines_GetDrawForceStatus,
	GSLines_SetRedrawStatus,
	GSLines_GetRedrawStatus,
	GSLines_ClearDrawStatus,
	GSLines_AddDirtyRect,
	GSLines_SetPrevTimerObject,
	GSLines_GetPrevTimerObject,
	GSLines_SetNextTimerObject,
	GSLines_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSLines_AddDirtyRectLayer,
	GSLines_SetDrawForceStatusLayer,
	GSLines_GetDrawForceStatusLayer,
	GSLines_SetRedrawStatusLayer,
	GSLines_GetRedrawStatusLayer,
	GSLines_SetLayerID,
	GSLines_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSLines_HoldImageData,
	GSLines_GetImageData,
	GSLines_CleanImageData,
	GSLines_Active,
	GSLines_OnActive,
	GSLines_SetActiveStatus,
	GSLines_GetActiveStatus,

	GSLines_OnCreate,
	GSLines_PreDelete,
	GSLines_PreKeyPress,
	GSLines_PreKeyRelease,
	GSLines_OnUser,
	GSLines_PrePress,
	GSLines_PreRelease,
	GSLines_PrePaint,
	GSLines_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSLines_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSLines_OnUpdateDB,	/* GUIデータベース対応 */
	GSLines_IsMousePointInBounds,

	/* GBaseWindow	<< */

	GSLines_SetPenColor,
	GSLines_GetPenColor,
	GSLines_SetPenDash,
	GSLines_GetPenDash,
	GSLines_SetPenSize,
	GSLines_GetPenSize,
	GSLines_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSLines_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GSLineShape	<< */
	GSLines_SetPoly,
	GSLines_GetPoly,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSLines関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSLinesオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSLines_VMT *GWGetGSLinesVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSLinesオブジェクトのメモリを確保し、初期化を実施する。
 */
GSLines* GWNewGSLines( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSLines *pNewObject;

/* 	pNewObject = (GSLines*)malloc(sizeof(GSLines)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSLines*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSLines));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSLines) );

	GWInitGSLines( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSLines* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSLinesオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSLines( GSLines* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSLINES;
	
	GDMZeroClear( &pSelf->gpPoly, sizeof(GPoly) );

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
 *						GSLinesでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSLines )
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
GClassCBMP( GSLines )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	連続直線設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoly *pPoly;	多角形へのポインタ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	連続直線データを設定する。
 *						頂点データは内部データとしてメモリ確保して保持する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pPolyがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSLines_SetPoly( void * pSelf, GPoly *pPoly )
{
	GPoint *pPoint = NULL;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoly == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 	pPoint = (GPoint*)malloc( pPoly->nNumPoints * sizeof(GPoint) ); */
	pPoint = (GPoint*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, pPoly->nNumPoints * sizeof(GPoint) );

	if( pPoint == NULL ) return FALSE;
	memcpy( pPoint, pPoly->pgptPoints, pPoly->nNumPoints * sizeof(GPoint) );

	if( ((GSLines*)pSelf)->gpPoly.pgptPoints != NULL ){
/* 		free( ((GSLines*)pSelf)->gpPoly.pgptPoints ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GSLines*)pSelf)->gpPoly.pgptPoints );
		((GSLines*)pSelf)->gpPoly.pgptPoints = NULL;
	}

	((GSLines*)pSelf)->gpPoly = *pPoly;
	((GSLines*)pSelf)->gpPoly.pgptPoints = pPoint;

	GWGetVmt( GSLines_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	連続直線取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	多角形構造体へのポインタ
 *
 *	<description>	:	連続直線データを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPoly* GSLines_GetPoly( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GSLines*)pSelf)->gpPoly;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSLinesProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSPolyオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSLinesProperty*にキャストしている。
 *						GSLinesProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSLines_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport )
{
	GSLinesProperty *pProperty;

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

	pProperty = (GSLinesProperty*)pImport;

	GWGetVmt( GSLines_VMT, pSelf)->SetPoly( pSelf, &pProperty->gpPoly );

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
 *											 GSLinesProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSPolyオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSLinesProperty*にキャストしている。
 *						引数にはGSLinesProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLines_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GSLinesProperty *pProperty;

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

	pProperty = (GSLinesProperty*)pExport;

	pProperty->gpPoly = ((GSLines*)pSelf)->gpPoly;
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
void GSLines_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGLineShapeVMT()->Delete( pSelf );
	if( ((GSLines*)pSelf)->gpPoly.pgptPoints != NULL ){
/* 		free( ((GSLines*)pSelf)->gpPoly.pgptPoints ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GSLines*)pSelf)->gpPoly.pgptPoints );
		((GSLines*)pSelf)->gpPoly.pgptPoints = NULL;
	}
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
 *	<description>	:	GSLinesオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSLines_OnDraw( void * pSelf, GWDC *pDC )
{
	short n;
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
	GWGetVmt( GSLines_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSLines_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDMoveTo( hDraw, ((GSLines*)pSelf)->gpPoly.pgptPoints[0].nX, ((GSLines*)pSelf)->gpPoly.pgptPoints[0].nY );
	for( n = 1; n < ((GSLines*)pSelf)->gpPoly.nNumPoints; n++ ){
		GDLineTo( hDraw, ((GSLines*)pSelf)->gpPoly.pgptPoints[n].nX, ((GSLines*)pSelf)->gpPoly.pgptPoints[n].nY );
	}
}

