#include <stdlib.h>
#include <string.h>
#include <gspoly.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSPoly用関数テーブル
 *
 *	<description>	:	GSPolyおよびその親クラスで定義している関数
 *						テーブル構造体である。GSPolyおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSPoly_VMT vmt=
{
	/* GShape	>> */
	/* GBaseWindow	>> */
	GSPoly_MessageProcedure,
	GSPoly_CallBackMessageProcedure,
	GSPoly_GetType,
	GSPoly_GetID,
	GSPoly_GetXPosition,
	GSPoly_GetYPosition,
	GSPoly_GetPosition,
	GSPoly_GetWidth,
	GSPoly_GetHeight,
	GSPoly_GetSize,
	GSPoly_SetBounds,
	GSPoly_GetBounds,
	GSPoly_CalcClientRect,
	GSPoly_GetClientRect,
	GSPoly_ClientToScreen,
	GSPoly_GetStyle,
	GSPoly_SetVisibleStatus,
	GSPoly_GetVisibleStatus,
	GSPoly_SetEnableStatus,
	GSPoly_GetEnableStatus,
	GSPoly_SetConsumableStatus,
	GSPoly_GetConsumableStatus,
	GSPoly_SetCaptionStatus,
	GSPoly_GetCaptionStatus,
	GSPoly_SetFocusStatus,
	GSPoly_GetFocusStatus,
	GSPoly_SetStyleStatus,
	GSPoly_GetStyleStatus,
	GSPoly_SetParent,
	GSPoly_GetParent,
	GSPoly_SetFocusInformation,
	GSPoly_GetFocusInformation,
	GSPoly_Create,
	GSPoly_Delete,
	GSPoly_ImportProperty,
	GSPoly_ExportProperty,
	GSPoly_Paint,
	GSPoly_OnDraw,
	GSPoly_OnNcDraw,
	GSPoly_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSPoly_MouseMove,
	GSPoly_OnMouseMove,
	GSPoly_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSPoly_LButtonPress,
	GSPoly_OnLButtonPress,
	GSPoly_OnNcLButtonPress,
	GSPoly_LButtonRelease,
	GSPoly_OnLButtonRelease,
	GSPoly_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSPoly_RButtonPress,
	GSPoly_OnRButtonPress,
	GSPoly_OnNcRButtonPress,
	GSPoly_RButtonRelease,
	GSPoly_OnRButtonRelease,
	GSPoly_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSPoly_KeyPress,
	GSPoly_KeyRelease,
	GSPoly_SetFocus,
	GSPoly_KillFocus,
	GSPoly_Timer,
	GSPoly_User,
	GSPoly_Char,
	GSPoly_Close,
	GSPoly_DeleteChild,
	GSPoly_SetMemorySpace,
	GSPoly_GetMemorySpace,
	GSPoly_SetDrawForceStatus,
	GSPoly_GetDrawForceStatus,
	GSPoly_SetRedrawStatus,
	GSPoly_GetRedrawStatus,
	GSPoly_ClearDrawStatus,
	GSPoly_AddDirtyRect,
	GSPoly_SetPrevTimerObject,
	GSPoly_GetPrevTimerObject,
	GSPoly_SetNextTimerObject,
	GSPoly_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSPoly_AddDirtyRectLayer,
	GSPoly_SetDrawForceStatusLayer,
	GSPoly_GetDrawForceStatusLayer,
	GSPoly_SetRedrawStatusLayer,
	GSPoly_GetRedrawStatusLayer,
	GSPoly_SetLayerID,
	GSPoly_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSPoly_HoldImageData,
	GSPoly_GetImageData,
	GSPoly_CleanImageData,
	GSPoly_Active,
	GSPoly_OnActive,
	GSPoly_SetActiveStatus,
	GSPoly_GetActiveStatus,

	GSPoly_OnCreate,
	GSPoly_PreDelete,
	GSPoly_PreKeyPress,
	GSPoly_PreKeyRelease,
	GSPoly_OnUser,
	GSPoly_PrePress,
	GSPoly_PreRelease,
	GSPoly_PrePaint,
	GSPoly_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSPoly_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSPoly_OnUpdateDB,	/* GUIデータベース対応 */
	GSPoly_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSPoly_SetPenColor,
	GSPoly_GetPenColor,
	GSPoly_SetPenDash,
	GSPoly_GetPenDash,
	GSPoly_SetPenSize,
	GSPoly_GetPenSize,
	GSPoly_SetBrush,
	GSPoly_GetBrush,
	GSPoly_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSPoly_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */

	GSPoly_SetPoly,
	GSPoly_GetPoly,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSPoly関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSPolyオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSPoly_VMT *GWGetGSPolyVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSPolyオブジェクトのメモリを確保し、初期化を実施する。
 */
GSPoly* GWNewGSPoly( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSPoly *pNewObject;

/* 	pNewObject = (GSPoly*)malloc(sizeof(GSPoly)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSPoly*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSPoly));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSPoly) );

	GWInitGSPoly( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSPoly* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSPolyオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSPoly( GSPoly* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSPOLY;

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
 *						GSPolyでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSPoly )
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
 *						GSPolyでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSPoly )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	多角形設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoly *pPoly;	多角形へのポインタ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	多角形データを設定する。
 *						頂点データは内部データとしてメモリ確保して保持する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pPolyがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSPoly_SetPoly( void * pSelf, GPoly *pPoly )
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

	if( ((GSPoly*)pSelf)->gpPoly.pgptPoints != NULL ){
/* 		free( ((GSPoly*)pSelf)->gpPoly.pgptPoints ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GSPoly*)pSelf)->gpPoly.pgptPoints );
		((GSPoly*)pSelf)->gpPoly.pgptPoints = NULL;
	}

	((GSPoly*)pSelf)->gpPoly = *pPoly;
	((GSPoly*)pSelf)->gpPoly.pgptPoints = pPoint;

	GWGetVmt( GSPoly_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	多角形取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	多角形構造体へのポインタ
 *
 *	<description>	:	多角形データを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPoly* GSPoly_GetPoly( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GSPoly*)pSelf)->gpPoly;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSPolyProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGSPolyオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSPolyProperty*にキャストしている。
 *						GSPolyProperty*をGBaseWindowProperty*に変更して
 *						渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSPoly_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport )
{
	GSPolyProperty *pProperty;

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

	pProperty = (GSPolyProperty*)pImport;

	if( GWGetVmt( GSPoly_VMT, pSelf)->SetPoly( pSelf, &pProperty->gpPoly ) == FALSE ){
		return FALSE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSPolyProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GSPolyオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSPolyProperty*にキャストしている。
 *						引数にはGSPolyProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSPoly_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GSPolyProperty *pProperty;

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

	pProperty = (GSPolyProperty*)pExport;

	pProperty->gpPoly.nNumPoints	= ((GSPoly*)pSelf)->gpPoly.nNumPoints;
										/* 多角形の頂点数	*/
	pProperty->gpPoly.pgptPoints	= ((GSPoly*)pSelf)->gpPoly.pgptPoints;
										/* 多角形の頂点		*/
	pProperty->gpPoly.grBounds		= ((GSPoly*)pSelf)->gpPoly.grBounds;
										/* 多角形の外周矩形	*/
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
void GSPoly_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGShapeVMT()->Delete( pSelf );
	if( ((GSPoly*)pSelf)->gpPoly.pgptPoints != NULL ){
/* 		free( ((GSPoly*)pSelf)->gpPoly.pgptPoints ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GSPoly*)pSelf)->gpPoly.pgptPoints );
		((GSPoly*)pSelf)->gpPoly.pgptPoints = NULL;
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
 *	<description>	:	GSPolyオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSPoly_OnDraw( void * pSelf, GWDC *pDC )
{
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

	GWGetVmt( GSPoly_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDDrawPoly( hDraw, &((GSPoly*)pSelf)->gpPoly );
}

