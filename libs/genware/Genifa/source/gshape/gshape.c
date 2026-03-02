#include <stdlib.h>
#include <string.h>
#include <gshape.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GShape用関数テーブル
 *
 *	<description>	:	GShapeおよびその親クラスで定義している関数
 *						テーブル構造体である。GShapeおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GShape_VMT vmt=
{
	/* GBaseWindow	>> */
	GShape_MessageProcedure,
	GShape_CallBackMessageProcedure,
	GShape_GetType,
	GShape_GetID,
	GShape_GetXPosition,
	GShape_GetYPosition,
	GShape_GetPosition,
	GShape_GetWidth,
	GShape_GetHeight,
	GShape_GetSize,
	GShape_SetBounds,
	GShape_GetBounds,
	GShape_CalcClientRect,
	GShape_GetClientRect,
	GShape_ClientToScreen,
	GShape_GetStyle,
	GShape_SetVisibleStatus,
	GShape_GetVisibleStatus,
	GShape_SetEnableStatus,
	GShape_GetEnableStatus,
	GShape_SetConsumableStatus,
	GShape_GetConsumableStatus,
	GShape_SetCaptionStatus,
	GShape_GetCaptionStatus,
	GShape_SetFocusStatus,
	GShape_GetFocusStatus,
	GShape_SetStyleStatus,
	GShape_GetStyleStatus,
	GShape_SetParent,
	GShape_GetParent,
	GShape_SetFocusInformation,
	GShape_GetFocusInformation,
	GShape_Create,
	GShape_Delete,
	GShape_ImportProperty,
	GShape_ExportProperty,
	GShape_Paint,
	GShape_OnDraw,
	GShape_OnNcDraw,
	GShape_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GShape_MouseMove,
	GShape_OnMouseMove,
	GShape_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GShape_LButtonPress,
	GShape_OnLButtonPress,
	GShape_OnNcLButtonPress,
	GShape_LButtonRelease,
	GShape_OnLButtonRelease,
	GShape_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GShape_RButtonPress,
	GShape_OnRButtonPress,
	GShape_OnNcRButtonPress,
	GShape_RButtonRelease,
	GShape_OnRButtonRelease,
	GShape_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GShape_KeyPress,
	GShape_KeyRelease,
	GShape_SetFocus,
	GShape_KillFocus,
	GShape_Timer,
	GShape_User,
	GShape_Char,
	GShape_Close,
	GShape_DeleteChild,
	GShape_SetMemorySpace,
	GShape_GetMemorySpace,
	GShape_SetDrawForceStatus,
	GShape_GetDrawForceStatus,
	GShape_SetRedrawStatus,
	GShape_GetRedrawStatus,
	GShape_ClearDrawStatus,
	GShape_AddDirtyRect,
	GShape_SetPrevTimerObject,
	GShape_GetPrevTimerObject,
	GShape_SetNextTimerObject,
	GShape_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GShape_AddDirtyRectLayer,
	GShape_SetDrawForceStatusLayer,
	GShape_GetDrawForceStatusLayer,
	GShape_SetRedrawStatusLayer,
	GShape_GetRedrawStatusLayer,
	GShape_SetLayerID,
	GShape_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GShape_HoldImageData,
	GShape_GetImageData,
	GShape_CleanImageData,
	GShape_Active,
	GShape_OnActive,
	GShape_SetActiveStatus,
	GShape_GetActiveStatus,

	GShape_OnCreate,
	GShape_PreDelete,
	GShape_PreKeyPress,
	GShape_PreKeyRelease,
	GShape_OnUser,
	GShape_PrePress,
	GShape_PreRelease,
	GShape_PrePaint,
	GShape_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GShape_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GShape_OnUpdateDB,	/* GUIデータベース対応 */
	GShape_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GShape_SetPenColor,
	GShape_GetPenColor,
	GShape_SetPenDash,
	GShape_GetPenDash,
	GShape_SetPenSize,
	GShape_GetPenSize,
	GShape_SetBrush,
	GShape_GetBrush,
	GShape_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GShape_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GShape関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GShapeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GShape_VMT *GWGetGShapeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GShapeオブジェクトのメモリを確保し、初期化を実施する。
 */
GShape* GWNewGShape( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GShape *pNewObject;

/* 	pNewObject = (GShape*)malloc(sizeof(GShape)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GShape*)GMMemoryAlloc( ucType, ucPlane, sizeof(GShape));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GShape) );

	GWInitGShape( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GShape* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GShapeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGShape( GShape* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSHAPE;

#if		(_USE_OUTPUT_SELECT_ != 0)
	pSelf->usOutputSelect = 0x0000;		/* 出力先選択		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	/* 線色、線種 、線幅初期化 */
	pSelf->gcPenColor = 0;
	pSelf->usPenDash = 0;
	pSelf->usPenSize = 1;

	/* 塗潰しブラシ初期化 */
	GDMZeroClear( &pSelf->gbFillBrush, sizeof(GBrush) );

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
 *						GShapeでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GShape )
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
 *						GShapeでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GShape )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	外周線色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:線色
 *
 *	<return>		:	なし
 *
 *	<description>	:	図形の外周線色を設定する。
 *						設定後、図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_SetPenColor( void * pSelf, GColor gcColor )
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
	if( ((GShape*)pSelf)->gcPenColor == gcColor ){
		return;
	}
#endif

	((GShape*)pSelf)->gcPenColor = gcColor;

	GWGetVmt( GShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	外周線色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	外周線色
 *
 *	<description>	:	図形の外周線色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GShape_GetPenColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GShape*)pSelf)->gcPenColor;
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
 *	<description>	:	図形の線種を設定する。
 *						usPenDashは以下の値のいずれかを設定する。
 *							0:		実線
 *							1-8:	線種
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_SetPenDash(  void * pSelf, unsigned short usPenDash )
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
	if( ((GShape*)pSelf)->usPenDash == usPenDash ){
		return;
	}
#endif

	((GShape*)pSelf)->usPenDash = usPenDash;

	GWGetVmt( GShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	図形の線種を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GShape_GetPenDash( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GShape*)pSelf)->usPenDash;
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
 *	<description>	:	図形の線幅を設定する。
 *						設定後、図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_SetPenSize(  void * pSelf, unsigned short usPenSize )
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
	if( ((GShape*)pSelf)->usPenSize == usPenSize ){
		return;
	}
#endif

	((GShape*)pSelf)->usPenSize = usPenSize;

	GWGetVmt( GShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	図形の線幅を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GShape_GetPenSize( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GShape*)pSelf)->usPenSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰しブラシ設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						GBrush *pBrush;	:設定するブラシへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	図形の塗潰しに使用するブラシを設定する。
 *						設定後、図形の領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBrushがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_SetBrush(  void * pSelf, GBrush *pBrush )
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
	if (pBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GShape*)pSelf)->gbFillBrush != pBrush ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GShape*)pSelf)->gbFillBrush.nFillPattern == pBrush->nFillPattern ) &&
			( ((GShape*)pSelf)->gbFillBrush.gcForeColor == pBrush->gcForeColor ) &&
			( ((GShape*)pSelf)->gbFillBrush.gcBackColor == pBrush->gcBackColor ) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GShape*)pSelf)->gbFillBrush = *pBrush;

	GWGetVmt( GShape_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰しブラシ取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	塗潰しブラシへのポインタ
 *
 *	<description>	:	図形の塗潰しに使用するブラシの取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBrush* GShape_GetBrush( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GShape*)pSelf)->gbFillBrush;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGShapeオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GShapeProperty*にキャストしている。
 *						GShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GShape_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GShapeProperty *pProperty;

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

	pProperty = (GShapeProperty *)pImport;

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* コントロール特有なプロパティをインポートする			*/
	((GShape*)pSelf)->usOutputSelect = pProperty->usOutputSelect;
															/* 出力先選択	*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	((GShape*)pSelf)->gcPenColor  = pProperty->gcPenColor;	/* 外周線色		*/
	((GShape*)pSelf)->usPenDash   = pProperty->usPenDash;	/* 外周線種		*/
	((GShape*)pSelf)->usPenSize   = pProperty->usPenSize;	/* 外周線幅		*/
	((GShape*)pSelf)->gbFillBrush = pProperty->gbFillBrush;	/* 塗潰しブラシ	*/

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
 *											 GShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCShapeオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGShapeProperty*にキャストしている。
 *						引数にはGShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GShapeProperty *pProperty;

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

	pProperty = (GShapeProperty*)pExport;

	pProperty->gcPenColor = ((GShape*)pSelf)->gcPenColor;
	pProperty->usPenDash = ((GShape*)pSelf)->usPenDash;
	pProperty->usPenSize = ((GShape*)pSelf)->usPenSize;
	pProperty->gbFillBrush = ((GShape*)pSelf)->gbFillBrush;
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
void GShape_Paint( void *pSelf, GWDC *pDC )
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
			if(((GShape *)pSelf)->usOutputSelect & usOutput) {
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
 *	<summary>		:	図形の描画属性設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o) GWDC *pDC;	:描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	図形の描画属性を設定する。
 *						設定する描画属性は外周線色、外周線種、外周線幅、
 *						塗潰しブラシである。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GShape_SetDrawAttribute( void * pSelf, GWDC *pDC )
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
	GDSetPenColor( hDraw, ((GShape*)pSelf)->gcPenColor );
	GDSetPenDash( hDraw, ((GShape*)pSelf)->usPenDash );
	GDSetPenSize( hDraw, ((GShape*)pSelf)->usPenSize, ((GShape*)pSelf)->usPenSize );
	GDSetBrush( hDraw, &((GShape*)pSelf)->gbFillBrush );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short nErase;		:背景描画有無((将来拡張用)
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
void GShape_AddRefreshRect( void* pSelf, GRect *pRefresh, short fErase )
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
		GWGetVmt( GShape_VMT, pSelf )->GetClientRect( pSelf, &grRefresh  );
		if( ((GShape*)pSelf)->usPenSize > 1 ){
			GRResizeRect( &grRefresh, (short)(((GShape*)pSelf)->usPenSize - 1), (short)(((GShape*)pSelf)->usPenSize - 1) );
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
 *						上記設定結果は図形オブジェクト内（GShape構造体/
 *						GLineShape構造体）のusOutputSelectに反映される。
 *
 *	<histroy>		:	2005.12.05	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GShape_SetOutputSelect(void *pSelf, short nOutput, short nEnable)
{
	GShape *	pShape;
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
	pShape = (GShape *)pSelf;
	usLastValue = pShape->usOutputSelect;

	if(nEnable) {
		/* イネーブルの場合		*/
		pShape->usOutputSelect |= (0x0001 << nOutput);			/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		pShape->usOutputSelect &= (0xFFFF^(0x0001 << nOutput));	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば再描画準備	*/
	if(usLastValue != pShape->usOutputSelect) {
		GWGetVmt(GShape_VMT, pShape)->AddRefreshRect(pShape, NULL, GW_REFRESH_BGERASE);
	}

	return TRUE;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
