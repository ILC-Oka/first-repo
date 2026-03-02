#include <stdlib.h>
#include <string.h>
#include <gspie.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GSPie用関数テーブル
 *
 *	<description>	:	GSPieおよびその親クラスで定義している関数
 *						テーブル構造体である。GSPieおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GSPie_VMT vmt=
{
	/* GShape	>> */
	/* GBaseWindow	>> */
	GSPie_MessageProcedure,
	GSPie_CallBackMessageProcedure,
	GSPie_GetType,
	GSPie_GetID,
	GSPie_GetXPosition,
	GSPie_GetYPosition,
	GSPie_GetPosition,
	GSPie_GetWidth,
	GSPie_GetHeight,
	GSPie_GetSize,
	GSPie_SetBounds,
	GSPie_GetBounds,
	GSPie_CalcClientRect,
	GSPie_GetClientRect,
	GSPie_ClientToScreen,
	GSPie_GetStyle,
	GSPie_SetVisibleStatus,
	GSPie_GetVisibleStatus,
	GSPie_SetEnableStatus,
	GSPie_GetEnableStatus,
	GSPie_SetConsumableStatus,
	GSPie_GetConsumableStatus,
	GSPie_SetCaptionStatus,
	GSPie_GetCaptionStatus,
	GSPie_SetFocusStatus,
	GSPie_GetFocusStatus,
	GSPie_SetStyleStatus,
	GSPie_GetStyleStatus,
	GSPie_SetParent,
	GSPie_GetParent,
	GSPie_SetFocusInformation,
	GSPie_GetFocusInformation,
	GSPie_Create,
	GSPie_Delete,
	GSPie_ImportProperty,
	GSPie_ExportProperty,
	GSPie_Paint,
	GSPie_OnDraw,
	GSPie_OnNcDraw,
	GSPie_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GSPie_MouseMove,
	GSPie_OnMouseMove,
	GSPie_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GSPie_LButtonPress,
	GSPie_OnLButtonPress,
	GSPie_OnNcLButtonPress,
	GSPie_LButtonRelease,
	GSPie_OnLButtonRelease,
	GSPie_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GSPie_RButtonPress,
	GSPie_OnRButtonPress,
	GSPie_OnNcRButtonPress,
	GSPie_RButtonRelease,
	GSPie_OnRButtonRelease,
	GSPie_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GSPie_KeyPress,
	GSPie_KeyRelease,
	GSPie_SetFocus,
	GSPie_KillFocus,
	GSPie_Timer,
	GSPie_User,
	GSPie_Char,
	GSPie_Close,
	GSPie_DeleteChild,
	GSPie_SetMemorySpace,
	GSPie_GetMemorySpace,
	GSPie_SetDrawForceStatus,
	GSPie_GetDrawForceStatus,
	GSPie_SetRedrawStatus,
	GSPie_GetRedrawStatus,
	GSPie_ClearDrawStatus,
	GSPie_AddDirtyRect,
	GSPie_SetPrevTimerObject,
	GSPie_GetPrevTimerObject,
	GSPie_SetNextTimerObject,
	GSPie_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GSPie_AddDirtyRectLayer,
	GSPie_SetDrawForceStatusLayer,
	GSPie_GetDrawForceStatusLayer,
	GSPie_SetRedrawStatusLayer,
	GSPie_GetRedrawStatusLayer,
	GSPie_SetLayerID,
	GSPie_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GSPie_HoldImageData,
	GSPie_GetImageData,
	GSPie_CleanImageData,
	GSPie_Active,
	GSPie_OnActive,
	GSPie_SetActiveStatus,
	GSPie_GetActiveStatus,

	GSPie_OnCreate,
	GSPie_PreDelete,
	GSPie_PreKeyPress,
	GSPie_PreKeyRelease,
	GSPie_OnUser,
	GSPie_PrePress,
	GSPie_PreRelease,
	GSPie_PrePaint,
	GSPie_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GSPie_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GSPie_OnUpdateDB,	/* GUIデータベース対応 */
	GSPie_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GSPie_SetPenColor,
	GSPie_GetPenColor,
	GSPie_SetPenDash,
	GSPie_GetPenDash,
	GSPie_SetPenSize,
	GSPie_GetPenSize,
	GSPie_SetBrush,
	GSPie_GetBrush,
	GSPie_SetDrawAttribute,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GSPie_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */
	GSPie_SetAngle,
	GSPie_GetAngle,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GSPie関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GSPieオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GSPie_VMT *GWGetGSPieVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GSPieオブジェクトのメモリを確保し、初期化を実施する。
 */
GSPie* GWNewGSPie( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GSPie *pNewObject;

/* 	pNewObject = (GSPie*)malloc(sizeof(GSPie)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GSPie*)GMMemoryAlloc( ucType, ucPlane, sizeof(GSPie));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GSPie) );

	GWInitGSPie( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GSPie* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GSPieオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGSPie( GSPie* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GSPIE;

	pSelf->nStartAngle = 0;
	pSelf->nEndAngle = 0;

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
 *						GSPieでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GSPie )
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
 *						GSPieでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GSPie )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	扇形開始角度、終了角度設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nStartAngle;	:開始角度
 *						(i)short nEndAngle;		:終了角度
 *
 *	<return>		:	なし
 *
 *	<description>	:	扇形図形の開始角度と終了角度を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						範囲外の指定角度を設定した場合:
 *						円弧／扇形角度異常(エラーコードGERROR_BAD_ARC_ANGLE)
 *						戻り値なし
 */
void GSPie_SetAngle( void * pSelf,  short nStartAngle, short nEndAngle )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_ARC_ANGLE
	if (nStartAngle < 0 || nEndAngle < 0) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_ARC_ANGLE);
		GDSetGlobalError (GERROR_BAD_ARC_ANGLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( ((GSPie*)pSelf)->nStartAngle == nStartAngle ) &&
		(((GSPie*)pSelf)->nEndAngle == nEndAngle) ){
		return;
	}
#endif

	((GSPie*)pSelf)->nStartAngle = nStartAngle;
	((GSPie*)pSelf)->nEndAngle = nEndAngle;

	GWGetVmt( GSPie_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	扇形開始角度、終了角度取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)short *nStartAngle;	:開始角度
 *						(o)short *nEndAngle;		:終了角度
 *
 *	<return>		:	なし
 *
 *	<description>	:	扇形図形の開始角度と終了角度を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						nStartAngleがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						nEndAngleがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSPie_GetAngle( void * pSelf,  short *nStartAngle, short *nEndAngle )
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
	if (nStartAngle == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nEndAngle == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*nStartAngle = ((GSPie*)pSelf)->nStartAngle;
	*nEndAngle = ((GSPie*)pSelf)->nEndAngle;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSPieProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGSPieオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSPieProperty*にキャストしている。
 *						GSPieProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GSPie_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport )
{
	GSPieProperty *pProperty;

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

	pProperty = (GSPieProperty*)pImport;

	((GSPie*)pSelf)->nStartAngle = (short)(pProperty->nStartAngle*10);
	((GSPie*)pSelf)->nEndAngle = (short)(pProperty->nEndAngle*10);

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
 *											 GSPieProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GSPieオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSPieProperty*にキャストしている。
 *						引数にはGSPieProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSPie_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GSPieProperty *pProperty;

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

	pProperty = (GSPieProperty*)pExport;

	pProperty->nStartAngle = (short)(((GSPie*)pSelf)->nStartAngle/10);
	pProperty->nEndAngle = (short)(((GSPie*)pSelf)->nEndAngle/10);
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
 *	<description>	:	GSPieオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GSPie_OnDraw( void * pSelf, GWDC *pDC )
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
	GWGetVmt( GSPie_VMT, pSelf)->GetClientRect( pSelf, &grClient);

	GWGetVmt( GSPie_VMT, pSelf)->SetDrawAttribute( pSelf, pDC );

	GDDrawPie( hDraw, &grClient, ((GSPie*)pSelf)->nStartAngle, ((GSPie*)pSelf)->nEndAngle );
}

