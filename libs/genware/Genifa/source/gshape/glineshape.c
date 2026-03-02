#include <stdlib.h>
#include <string.h>
#include <glineshape.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GLineShape用関数テーブル
 *
 *	<description>	:	GLineShapeおよびその親クラスで定義している関数
 *						テーブル構造体である。GLineShapeおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GLineShape_VMT vmt=
{
	/* GBaseWindow	>> */
	GLineShape_MessageProcedure,
	GLineShape_CallBackMessageProcedure,
	GLineShape_GetType,
	GLineShape_GetID,
	GLineShape_GetXPosition,
	GLineShape_GetYPosition,
	GLineShape_GetPosition,
	GLineShape_GetWidth,
	GLineShape_GetHeight,
	GLineShape_GetSize,
	GLineShape_SetBounds,
	GLineShape_GetBounds,
	GLineShape_CalcClientRect,
	GLineShape_GetClientRect,
	GLineShape_ClientToScreen,
	GLineShape_GetStyle,
	GLineShape_SetVisibleStatus,
	GLineShape_GetVisibleStatus,
	GLineShape_SetEnableStatus,
	GLineShape_GetEnableStatus,
	GLineShape_SetConsumableStatus,
	GLineShape_GetConsumableStatus,
	GLineShape_SetCaptionStatus,
	GLineShape_GetCaptionStatus,
	GLineShape_SetFocusStatus,
	GLineShape_GetFocusStatus,
	GLineShape_SetStyleStatus,
	GLineShape_GetStyleStatus,
	GLineShape_SetParent,
	GLineShape_GetParent,
	GLineShape_SetFocusInformation,
	GLineShape_GetFocusInformation,
	GLineShape_Create,
	GLineShape_Delete,
	GLineShape_ImportProperty,
	GLineShape_ExportProperty,
	GLineShape_Paint,
	GLineShape_OnDraw,
	GLineShape_OnNcDraw,
	GLineShape_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GLineShape_MouseMove,
	GLineShape_OnMouseMove,
	GLineShape_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GLineShape_LButtonPress,
	GLineShape_OnLButtonPress,
	GLineShape_OnNcLButtonPress,
	GLineShape_LButtonRelease,
	GLineShape_OnLButtonRelease,
	GLineShape_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GLineShape_RButtonPress,
	GLineShape_OnRButtonPress,
	GLineShape_OnNcRButtonPress,
	GLineShape_RButtonRelease,
	GLineShape_OnRButtonRelease,
	GLineShape_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GLineShape_KeyPress,
	GLineShape_KeyRelease,
	GLineShape_SetFocus,
	GLineShape_KillFocus,
	GLineShape_Timer,
	GLineShape_User,
	GLineShape_Char,
	GLineShape_Close,
	GLineShape_DeleteChild,
	GLineShape_SetMemorySpace,
	GLineShape_GetMemorySpace,
	GLineShape_SetDrawForceStatus,
	GLineShape_GetDrawForceStatus,
	GLineShape_SetRedrawStatus,
	GLineShape_GetRedrawStatus,
	GLineShape_ClearDrawStatus,
	GLineShape_AddDirtyRect,
	GLineShape_SetPrevTimerObject,
	GLineShape_GetPrevTimerObject,
	GLineShape_SetNextTimerObject,
	GLineShape_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GLineShape_AddDirtyRectLayer,
	GLineShape_SetDrawForceStatusLayer,
	GLineShape_GetDrawForceStatusLayer,
	GLineShape_SetRedrawStatusLayer,
	GLineShape_GetRedrawStatusLayer,
	GLineShape_SetLayerID,
	GLineShape_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GLineShape_HoldImageData,
	GLineShape_GetImageData,
	GLineShape_CleanImageData,
	GLineShape_Active,
	GLineShape_OnActive,
	GLineShape_SetActiveStatus,
	GLineShape_GetActiveStatus,

	GLineShape_OnCreate,
	GLineShape_PreDelete,
	GLineShape_PreKeyPress,
	GLineShape_PreKeyRelease,
	GLineShape_OnUser,
	GLineShape_PrePress,
	GLineShape_PreRelease,
	GLineShape_PrePaint,
	GLineShape_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GLineShape_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GLineShape_OnUpdateDB,	/* GUIデータベース対応 */
	GLineShape_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GLineShape_SetPenColor,
	GLineShape_GetPenColor,
	GLineShape_SetPenDash,
	GLineShape_GetPenDash,
	GLineShape_SetPenSize,
	GLineShape_GetPenSize,
	GLineShape_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GLineShape_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GLineShape関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GLineShapeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GLineShape_VMT *GWGetGLineShapeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GLineShapeオブジェクトのメモリを確保し、初期化を実施する。
 */
GLineShape* GWNewGLineShape( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GLineShape *pNewObject;

/* 	pNewObject = (GLineShape*)malloc(sizeof(GLineShape)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GLineShape*)GMMemoryAlloc( ucType, ucPlane, sizeof(GLineShape));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GLineShape) );

	GWInitGLineShape( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GLineShape* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GLineShapeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGLineShape( GLineShape* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGBaseWindow( (GBaseWindow*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GLINESHAPE;

#if		(_USE_OUTPUT_SELECT_ != 0)
	pSelf->usOutputSelect = 0x0000;		/* 出力先選択		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	/* 線色、線種 、線幅初期化 */
	pSelf->gcPenColor = 0;
	pSelf->usPenDash = 0;
	pSelf->usPenSize = 1;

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
 *						GLineShapeでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GLineShape )
GInheritMP( GBaseWindow )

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
 *						GLineShapeでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GLineShape )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:線色
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線色を設定する。
 *						設定後、線図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_SetPenColor( void * pSelf, GColor gcColor )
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
	if( ((GLineShape*)pSelf)->gcPenColor == gcColor ){
		return;
	}
#endif

	((GLineShape*)pSelf)->gcPenColor = gcColor;

	GWGetVmt( GLineShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	線色
 *
 *	<description>	:	線図形の線色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GLineShape_GetPenColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GLineShape*)pSelf)->gcPenColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線種設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usPenDash;	線種
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線種を設定する。
 *						usPenDashは以下の値のいずれかを設定する。
 *							0:		実線
 *							1-8:	線種
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、線図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_SetPenDash(  void * pSelf, unsigned short usPenDash )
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
	if( ((GLineShape*)pSelf)->usPenDash == usPenDash ){
		return;
	}
#endif
	((GLineShape*)pSelf)->usPenDash = usPenDash;

	GWGetVmt( GLineShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線種取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	0:		実線
 *						1-8:	線種
 *
 *	<description>	:	線図形の線種を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GLineShape_GetPenDash( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GLineShape*)pSelf)->usPenDash;
}
	
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線幅設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usPenSize;	線の太さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線幅を設定する。
 *						設定後、線図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_SetPenSize(  void * pSelf, unsigned short usPenSize )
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
	if( ((GLineShape*)pSelf)->usPenSize == usPenSize ){
		return;
	}
#endif
	((GLineShape*)pSelf)->usPenSize = usPenSize;

	GWGetVmt( GLineShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線幅取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	線幅
 *
 *	<description>	:	線図形の線幅を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GLineShape_GetPenSize( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GLineShape*)pSelf)->usPenSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GLineShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCLineShapeオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GLineShapeProperty*にキャストしている。
 *						GLineShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GLineShape_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GLineShapeProperty *pProperty;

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

	/* 親クラス(GBaseWindow)のプロパティをインポートする	*/
	if(!GWGetGBaseWindowVMT()->ImportProperty( (GBaseWindow*)pSelf, pImport )) {
		return FALSE;
	}

	pProperty = (GLineShapeProperty*)pImport;

	/* コントロール特有なプロパティをインポートする			*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	((GLineShape*)pSelf)->usOutputSelect = pProperty->usOutputSelect;
																/* 出力先選択	*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	((GLineShape*)pSelf)->gcPenColor = pProperty->gcPenColor;	/* 線色			*/
	((GLineShape*)pSelf)->usPenDash  = pProperty->usPenDash;	/* 線種			*/
	((GLineShape*)pSelf)->usPenSize  = pProperty->usPenSize;	/* 線幅			*/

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
 *											 GLineShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GLineShapeオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLineShapeProperty*にキャストしている。
 *						引数にはGLineShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GLineShapeProperty *pProperty;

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

	GWGetGBaseWindowVMT()->ExportProperty( (GBaseWindow*)pSelf, pExport );

	pProperty = (GLineShapeProperty*)pExport;

	pProperty->gcPenColor = ((GLineShape*)pSelf)->gcPenColor;
	pProperty->usPenDash = ((GLineShape*)pSelf)->usPenDash;
	pProperty->usPenSize = ((GLineShape*)pSelf)->usPenSize;
}

/*
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC;		:描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.62('05.06.06)	K. Hara
 *							- 複数出力に対応するために新規追加
 *
 */
void GLineShape_Paint( void *pSelf, GWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw;
	unsigned short	usOutput;
	GScreen *		pScreen;	/* スクリーンオブジェクト	*/
	short			nOutput;	/* ループカウンタ			*/
	unsigned short	usBit;		/* ビット操作用ワーク		*/
	short			nOutputBak;	/* */
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	/* 引数チェック			*/
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
	if(pDC == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif/*CHECK_PARAMETER*/

#if		(_USE_OUTPUT_SELECT_ == 0)
	/* 描画実行					*/
	GWGetGBaseWindowVMT()->Paint(pSelf, pDC);
#else /*(_USE_OUTPUT_SELECT_ == 0)*/
	pScreen = GWGetScreen();
	/* 現在選択されているフレームバッファの出力先ビットを取得	*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);	/* 描画ハンドル取得	*/
	usBit = 0x0001;
	for(nOutput = 0; nOutput< 16; nOutput++) {
		if(pScreen->usUniqueOutput & usBit) {
			/* 描画先フレームバッファを変更する	*/
			nOutputBak = GDGetCurrentFrameBuffer( hDraw );
			GDSelectFrameBuffer(hDraw, nOutput);

			usOutput = (0x0001 << GDGetCurrentFrameBuffer(hDraw));
			/* 出力先選択ビットがONしていれば描画実行	*/
			if(((GLineShape *)pSelf)->usOutputSelect & usOutput) {
				GWGetGBaseWindowVMT()->Paint(pSelf, pDC);
			}

			/* 描画先フレームバッファを元に戻す	*/
			GDSelectFrameBuffer(hDraw, nOutputBak);
		}
		usBit <<= 1;
	}

#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線図形の描画属性設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i/o) GWDC *pDC;	:描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の描画属性を設定する。
 *						設定する描画属性は線色、線幅、線種である。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_SetDrawAttribute( void * pSelf, GWDC *pDC )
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

	GDSetPenColor( hDraw, ((GLineShape*)pSelf)->gcPenColor );
	GDSetPenDash( hDraw, ((GLineShape*)pSelf)->usPenDash );
	GDSetPenSize( hDraw, ((GLineShape*)pSelf)->usPenSize, ((GLineShape*)pSelf)->usPenSize );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short nErase;		:背景描画有無(将来拡張用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。nEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRefreshがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLineShape_AddRefreshRect( void* pSelf, GRect *pRefresh, short fErase )
{
	GRect grRefresh;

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

	if( pRefresh == NULL ){
		GWGetVmt( GLineShape_VMT, pSelf )->GetClientRect( pSelf, &grRefresh  );
		if( ((GLineShape*)pSelf)->usPenSize > 1 ){
			GRResizeRect( &grRefresh, (short)(((GLineShape*)pSelf)->usPenSize - 1), (short)(((GLineShape*)pSelf)->usPenSize - 1) );
		}
		GWGetGBaseWindowVMT()->AddRefreshRect( pSelf, &grRefresh, fErase );
	}else{
		GWGetGBaseWindowVMT()->AddRefreshRect( pSelf, pRefresh, fErase );
	}
}

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	図形の出力先指定を変更する
 *
 *	<parameter>		:	(i)void pSelf;			:自オブジェクトへのポインタ
 *						(i)short nOutpuｔ;		:出力先指定(0～15)
 *						(i)short nEnable;		:出力選択
 *													TRUE :Enable
 *													FALSE:Disable
 *
 *	<return>		:	出力先指定に成功した場合はTRUE、失敗した場合はFALSEが返る。
 *						失敗の原因は以下の通り。
 *						1).	引数pSelfがコントロールオブジェクトでない
 *						2).	出力先指定nOutputが不正な値
 *
 *	<description>	:	pSelfで指定された図形に対して出力先指定を変更（設定）
 *						する。
 *						出力先指定nOutputは、GResource.hに定義される出力先定義
 *						を指定する。
 *						出力選択nEnableは、nOutputで指定される出力先に対して
 *						該当図形を出力するか否かを指定する。TRUEの場合は出力
 *						イネーブルで、FALSEの場合はディゼーブルとなる。
 *
 *						上記設定結果は図形オブジェクト内（GLineShape構造体）
 *						のusOutputSelectに反映される。
 *
 *	<histroy>		:	2005.12.05	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GLineShape_SetOutputSelect(void *pSelf, short nOutput, short nEnable)
{
	GLineShape *	pLineShape;
	unsigned short	usLastValue;

#ifdef	CHECK_PARAMETER
	/* 引数チェック		*/
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
	if(nOutput < 0 || nOutput >= 16) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	pLineShape = (GLineShape *)pSelf;
	usLastValue = pLineShape->usOutputSelect;

	if(nEnable) {
		/* イネーブルの場合		*/
		pLineShape->usOutputSelect |= (0x0001 << nOutput);			/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		pLineShape->usOutputSelect &= (0xFFFF^(0x0001 << nOutput));	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば再描画準備	*/
	if(usLastValue != pLineShape->usOutputSelect) {
		GWGetVmt(GLineShape_VMT, pLineShape)->AddRefreshRect(pLineShape, NULL, GW_REFRESH_BGERASE);
	}

	return TRUE;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
