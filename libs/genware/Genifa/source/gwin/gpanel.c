#include <stdlib.h>
#include <string.h>
#include <gpanel.h>
#include <gscreen.h>
#include <gprivate.h>
#include <gshape.h>/*  2006.05.16 図形の再描画不具合対応 */

/* #define __EVENT_DEBUG__ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#define _MULTI_DIRTY_RECT_
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

/*
 *	<summary>		:	GPanel用関数テーブル
 *
 *	<description>	:	GPanelおよびその親クラスで定義している関数
 *						テーブル構造体である。GPanelおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GPanel_VMT vmt=
{
	/* GBaseWindow	>> */
	GPanel_MessageProcedure,
	GPanel_CallBackMessageProcedure,
	GPanel_GetType,
	GPanel_GetID,
	GPanel_GetXPosition,
	GPanel_GetYPosition,
	GPanel_GetPosition,
	GPanel_GetWidth,
	GPanel_GetHeight,
	GPanel_GetSize,
	GPanel_SetBounds,
	GPanel_GetBounds,
	GPanel_CalcClientRect,
	GPanel_GetClientRect,
	GPanel_ClientToScreen,
	GPanel_GetStyle,
	GPanel_SetVisibleStatus,
	GPanel_GetVisibleStatus,
	GPanel_SetEnableStatus,
	GPanel_GetEnableStatus,
	GPanel_SetConsumableStatus,
	GPanel_GetConsumableStatus,
	GPanel_SetCaptionStatus,
	GPanel_GetCaptionStatus,
	GPanel_SetFocusStatus,
	GPanel_GetFocusStatus,
	GPanel_SetStyleStatus,
	GPanel_GetStyleStatus,
	GPanel_SetParent,
	GPanel_GetParent,
	GPanel_SetFocusInformation,
	GPanel_GetFocusInformation,
	GPanel_Create,
	GPanel_Delete,
	GPanel_ImportProperty,
	GPanel_ExportProperty,
	GPanel_Paint,
	GPanel_OnDraw,
	GPanel_OnNcDraw,
	GPanel_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel_MouseMove,
	GPanel_OnMouseMove,
	GPanel_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel_LButtonPress,
	GPanel_OnLButtonPress,
	GPanel_OnNcLButtonPress,
	GPanel_LButtonRelease,
	GPanel_OnLButtonRelease,
	GPanel_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel_RButtonPress,
	GPanel_OnRButtonPress,
	GPanel_OnNcRButtonPress,
	GPanel_RButtonRelease,
	GPanel_OnRButtonRelease,
	GPanel_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel_KeyPress,
	GPanel_KeyRelease,
	GPanel_SetFocus,
	GPanel_KillFocus,
	GPanel_Timer,
	GPanel_User,
	GPanel_Char,
	GPanel_Close,
	GPanel_DeleteChild,
	GPanel_SetMemorySpace,
	GPanel_GetMemorySpace,
	GPanel_SetDrawForceStatus,
	GPanel_GetDrawForceStatus,
	GPanel_SetRedrawStatus,
	GPanel_GetRedrawStatus,
	GPanel_ClearDrawStatus,
	GPanel_AddDirtyRect,
	GPanel_SetPrevTimerObject,
	GPanel_GetPrevTimerObject,
	GPanel_SetNextTimerObject,
	GPanel_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel_AddDirtyRectLayer,
	GPanel_SetDrawForceStatusLayer,
	GPanel_GetDrawForceStatusLayer,
	GPanel_SetRedrawStatusLayer,
	GPanel_GetRedrawStatusLayer,
	GPanel_SetLayerID,
	GPanel_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GPanel_HoldImageData,
	GPanel_GetImageData,
	GPanel_CleanImageData,
	GPanel_Active,
	GPanel_OnActive,
	GPanel_SetActiveStatus,
	GPanel_GetActiveStatus,

	GPanel_OnCreate,
	GPanel_PreDelete,
	GPanel_PreKeyPress,
	GPanel_PreKeyRelease,
	GPanel_OnUser,
	GPanel_PrePress,
	GPanel_PreRelease,
	GPanel_PrePaint,
	GPanel_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel_OnUpdateDB,	/* GUIデータベース対応 */
	GPanel_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GPanel_SetBackGroundDesign,
	GPanel_GetBackGroundDesign,
	GPanel_CreateChildren,
	GPanel_AddChild,
	GPanel_DeleteAllChildren,
	GPanel_GetChild,
	GPanel_GetChildList,
	GPanel_DrawChildren,
	GPanel_DrawBackGround,
	GPanel_SetActiveChild,
	GPanel_GetActiveChild,

	GPanel_EndModal,
	GPanel_AddBlinkControl,
	GPanel_RemoveBlinkControl,
	GPanel_AddScrollControl,
	GPanel_RemoveScrollControl,
	GPanel_SetPictureData,
	GPanel_GetPictureData,
	GPanel_GetPositionChild,
	GPanel_SetNoResponseBaseArea,
	GPanel_GetNoResponseBaseArea,
	GPanel_SetReleaseType,
	GPanel_GetReleaseType,
	GPanel_GetChildAt,
};

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	GPanel関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GPanelオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GPanel_VMT *GWGetGPanelVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}
/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GPanelオブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel* GWNewGPanel( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GPanel *pNewObject;

/* 	pNewObject = (GPanel*)malloc(sizeof(GPanel)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GPanel) );
	GWInitGPanel( pNewObject );

	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GPanel* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GPanelオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGPanel( GPanel* pSelf )
{
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	int i;
#endif /* _DISABLE_GLAYER_ */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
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

	((GBaseWindow*)pSelf)->usType = GPANEL;
#ifndef _DISABLE_POINTING_DEVICE_
	pSelf->pOnLBPChild = NULL;
#ifdef _ENABLE_RBUTTON_
	pSelf->pOnRBPChild = NULL;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	pSelf->pActiveChild = NULL;
	pSelf->pBlinkControl = NULL;
	pSelf->pScrollControl = NULL;
	pSelf->ucBlinkStatus = 0;
	GDMZeroClear( &pSelf->gdBackGroundDesign, sizeof(GDesign) );

	InitGBaseWindowList( &pSelf->pChildList );

#ifdef _MULTI_DIRTY_RECT_
	GDRClearDirtyRect( &pSelf->gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for( i = 0;i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &pSelf->gdrRefreshLayer[i] );
	}
#endif /* _DISABLE_GLAYER_ */
#endif

	/* 背景用ピクチャデータ初期化 */
	pSelf->pPictureData = NULL;

	pSelf->fChangeLocale = FALSE;


	/* 不感領域ベース値初期化 */
	pSelf->usNoResponseBaseUp = 0;
	pSelf->usNoResponseBaseDown = 0;
	pSelf->usNoResponseBaseLeft = 0;
	pSelf->usNoResponseBaseRight = 0;

	pSelf->ucReleaseType = GSCREEN_RELEASE_TYPE_NORMAL;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)GPanel* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						パネルでは無処理である。
 *
 */
GClassMP( GPanel )
GInheritMP( GBaseWindow )

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)GPanel* pSelf;	オブジェクト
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
 *						パネルでは無処理である。
 */
GClassCBMP( GPanel )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GDesign* pDesign;	:背景デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景デザインを設定する。
 *						設定後、パネルの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_SetBackGroundDesign(  void *pSelf, GDesign* pDesign )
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
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GPanel*)pSelf)->gdBackGroundDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GPanel*)pSelf)->gdBackGroundDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GPanel*)pSelf)->gdBackGroundDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GPanel_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	背景デザインへのポインタ
 *
 *	<description>	:	背景デザインへのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GPanel_GetBackGroundDesign(  void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GPanel*)pSelf)->gdBackGroundDesign;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GPanelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGPanelオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPanelProperty*にキャストしている。
 *						引数にはGPanelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPanel_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport )
{
	GPanelProperty *pProperty;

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

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GWGetGBaseWindowVMT()->ImportProperty( (GBaseWindow*)pSelf, pImport ) == FALSE )
		return FALSE;

	/* GPanelPropertyにキャスト */
	pProperty = (GPanelProperty*)pImport;

	memcpy( &((GPanel*)pSelf)->gdBackGroundDesign,
			&pProperty->gdBackGroundDesign,
									sizeof(GDesign));
									/* 背景デザイン */
	((GPanel*)pSelf)->lBlinkOffInterval = pProperty->lBlinkOffInterval;
	((GPanel*)pSelf)->lBlinkOnInterval = pProperty->lBlinkOnInterval;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GPanelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GPanelオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPanelProperty*にキャストしている。
 *						引数にはGPanelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_ExportProperty( void *pSelf, GBaseWindowProperty *pExport )
{
	GPanelProperty *pProperty;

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

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GWGetGBaseWindowVMT()->ExportProperty( (GBaseWindow*)pSelf, pExport );

	/* GPanelPropertyにキャスト */
	pProperty = (GPanelProperty*)pExport;

	memcpy( &pProperty->gdBackGroundDesign,
			&((GPanel*)pSelf)->gdBackGroundDesign,
									sizeof(GDesign));
									/* 背景デザイン */

	pProperty->lBlinkOffInterval = ((GPanel*)pSelf)->lBlinkOffInterval;
	pProperty->lBlinkOnInterval = ((GPanel*)pSelf)->lBlinkOnInterval;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPanel_Create( void *pSelf, GBaseWindow *pParent )
{
	unsigned char ucReleaseType = GSCREEN_RELEASE_TYPE_NORMAL;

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

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GWGetGBaseWindowVMT()->Create((GBaseWindow*)pSelf, pParent ) == FALSE ){
		return FALSE;
	}

	GWGetVmt(GScreen_VMT,GWGetScreen())->GetReleaseType( GWGetScreen(), &ucReleaseType );
	GWGetVmt(GPanel_VMT,pSelf)->SetReleaseType( pSelf,ucReleaseType );
 
	/* 子オブジェクトの生成登録処理 */
	if( GWGetVmt(GPanel_VMT,pSelf)->CreateChildren( pSelf ) == FALSE ){
		return FALSE;
	}

	/* アクティブオブジェクトの確認 */
	if( ((GPanel*)pSelf)->pActiveChild == NULL ){
		/* 子オブジェクトの先頭オブジェクトをアクティブオブジェクトとする */
		GWGetVmt(GPanel_VMT,pSelf)->SetActiveChild( pSelf, GWINDOW_SEARCH_FROM_FIRST, NULL );
	}

	GWGetVmt( GScreen_VMT,GWGetScreen() )->AddTimerObject( GWGetScreen(), (GBaseWindow*)pSelf );
	GEGetSystemTime( &((GPanel*)pSelf)->stPrevBlinkTime );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef _DISABLE_POINTING_DEVICE_
	((GPanel*)pSelf)->pOnLBPChild = NULL;
#ifdef _ENABLE_RBUTTON_
	((GPanel*)pSelf)->pOnRBPChild = NULL;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* 管理する子オブジェクトを全削除 */
	GWGetVmt(GPanel_VMT,pSelf)->DeleteAllChildren( pSelf );

	GWGetVmt( GScreen_VMT,GWGetScreen() )->RemoveTimerObject( GWGetScreen(), (GBaseWindow*)pSelf );
	GWGetGBaseWindowVMT()->Delete( (GBaseWindow*)pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの追加
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pChild;	:追加する子オブジェクト
 *
 *	<return>		:	FALSE:	追加失敗
 *						TRUE:	追加成功
 *
 *	<description>	:	pChildで指定する子オブジェクトをパネルが管理する
 *						子オブジェクトリストへ追加する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPanel_AddChild( void *pSelf, GBaseWindow *pChild )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return AddGBaseWindowList( &((GPanel*)pSelf)->pChildList, pChild );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの全削除
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの全削除を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_DeleteAllChildren( void *pSelf )
{
	void *pvItem;
	GBaseWindow* pChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GPanel*)pSelf)->pActiveChild && GWGetVmt( GScreen_VMT, GWGetScreen())->GetFocus( GWGetScreen() ) == ((GPanel*)pSelf)->pActiveChild ){
		GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), NULL );
	}

	/* リストの検索位置を初期化 */
	if( (pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL ){
		return;
	}

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		/* 子オブジェクトの削除 */
		GWGetVmt( GBaseWindow_VMT, pChild)->PreDelete( pChild );
		GWGetVmt( GBaseWindow_VMT, pChild)->Delete( pChild );
/* 		free( pChild ); */
		GMMemoryFree( ((GBaseWindow*)pChild)->ucMemorySpaceType, ((GBaseWindow*)pChild)->ucMemorySpacePlane, pChild );
	}

	/* リストの全削除 */
	ClearGBaseWindowList( &((GPanel*)pSelf)->pChildList );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの検索
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID;	:検索する子オブジェクトのID
 *
 *	<return>		:	NULL:指定のIDを持つ子オブジェクトが見つからなかった。
 *						NULL以外:指定のIDをもつ子オブジェクトへのポインタ
 *
 *	<description>	:	指定のIDを持つGPanelの子オブジェクトを検索する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow *GPanel_GetChild( void *pSelf, unsigned short usID )
{
	void *pvItem;
	GBaseWindow *pChild = NULL;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リストの検索位置を初期化 */
	pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList );

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild)) != NULL ){
		/* 指定の子オブジェクトか確認 */
		if( usID == GWGetVmt( GBaseWindow_VMT, pChild)->GetID( pChild ) ){
			return pChild;
		}
	}
	return NULL;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトの生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	GCPanelオブジェクトで管理する子オブジェクトを生成する。
 *						GPanelでは無処理。
 * 						実際の処理は、GPanelを派生したクラスに作成する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPanel_CreateChildren( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:		;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。
 *						GPanelでは、
 *						クリッピングの実施
 *						クライアント領域の描画呼び出し
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_Paint(	void *pSelf, GWDC *pDC )
{
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	int i;
	GRect grDummyClip;
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	GRect grClient,grOldClip;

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

/*
 *	GWGetVmt( GPanel_VMT, pSelf)->OnNcDraw( pSelf, hDraw );
 */

	/* クライアント領域に対しクリッピングを実施 */
	GWGetVmt( GPanel_VMT, pSelf )->GetClientRect( pSelf, &grClient );

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
		if(	GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == TRUE ){
	/*
	 * 現在のクリッピング領域に対し、クライアント領域で
	 * 交わる矩形領域でクリッピングを実施する。
	 */
			if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grClient,&grOldClip ) == TRUE ){
				/* クリッピング領域あり */
				/* クライアント領域描画処理 */
				GWGetVmt( GPanel_VMT, pSelf)->OnDraw( pSelf, pDC );
				/* クリッピングを元に戻す */
				GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
			}
		}else{
			GDRRefreshDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC )-1] );
			for( i = 0; i < GDRGetDirtyRectNum( &((GPanel*)pSelf)->gdrRefreshLayer[GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC )-1] ); i++ ){
				if( GDRGetDrawForce( &((GPanel*)pSelf)->gdrRefreshLayer[GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC )-1] )[i] == TRUE ){
					GWGetVmt( GPanel_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
				}else{
					GWGetVmt( GPanel_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), FALSE );
				}
				if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grClient,&grOldClip ) == TRUE ){
					if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &GDRGetDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC )-1] )[i] ,&grDummyClip ) == TRUE ){
						/* クリッピング領域あり */
						/* クライアント領域描画処理 */
						GWGetVmt( GPanel_VMT, pSelf)->OnDraw( pSelf, pDC );
						/* クリッピングを元に戻す */
					}
					GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
				}
			}
			GWGetVmt( GPanel_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), FALSE );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if(	GWGetVmt( GBaseWindow_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE ) == TRUE ){
			/*
			 * 現在のクリッピング領域に対し、クライアント領域で
			 * 交わる矩形領域でクリッピングを実施する。
			 */
			if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grClient,&grOldClip ) == TRUE ){
				/* クリッピング領域あり */
				/* クライアント領域描画処理 */
				GWGetVmt( GPanel_VMT, pSelf)->OnDraw( pSelf, pDC );
				/* クリッピングを元に戻す */
				GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
			}
		}else{
			GDRRefreshDirtyRect( &((GPanel*)pSelf)->gdrRefresh );
			for( i = 0; i < GDRGetDirtyRectNum( &((GPanel*)pSelf)->gdrRefresh ); i++ ){
				if( GDRGetDrawForce( &((GPanel*)pSelf)->gdrRefresh )[i] == TRUE ){
					GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
				}else{
					GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, FALSE );
				}
				if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grClient,&grOldClip ) == TRUE ){
					if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &GDRGetDirtyRect( &((GPanel*)pSelf)->gdrRefresh )[i] ,&grDummyClip ) == TRUE ){
						/* クリッピング領域あり */
						/* クライアント領域描画処理 */
						GWGetVmt( GPanel_VMT, pSelf)->OnDraw( pSelf, pDC );
						/* クリッピングを元に戻す */
					}
					GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
				}
			}
			GWGetVmt( GPanel_VMT, pSelf )->SetDrawForceStatus( pSelf, FALSE );
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	/*
	 * 現在のクリッピング領域に対し、クライアント領域で
	 * 交わる矩形領域でクリッピングを実施する。
	 */
	if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grClient,&grOldClip ) == TRUE ){
		/* クリッピング領域あり */
		/* クライアント領域描画処理 */
		GWGetVmt( GPanel_VMT, pSelf)->OnDraw( pSelf, pDC );
		/* クリッピングを元に戻す */
		GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
	}
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	if( ((GBaseWindow*)pSelf)->nActive == 0 ){
		((GBaseWindow*)pSelf)->nActive = 1;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:		;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GPanelでは、
 *						背景の描画
 *						管理する子オブジェクトの描画の呼び出し
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_OnDraw(  void *pSelf, GWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw;		/* 描画ハンドル				*/
	GScreen *		pScreen;	/* スクリーンオブジェクト	*/
	short			nOutput;	/* ループカウンタ			*/
	unsigned short	usBit;		/* ビット操作用ワーク		*/
	short			nOutputBak;	/* */
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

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

#if		(_USE_OUTPUT_SELECT_ == 0)
	GWGetVmt(GPanel_VMT, pSelf)->DrawBackGround(pSelf, pDC);
	GWGetVmt(GPanel_VMT, pSelf)->DrawChildren(pSelf, pDC);
#else /*(_USE_OUTPUT_SELECT_ == 0)*/
	/* スクリーンオブジェクトを取得	*/
	pScreen = GWGetScreen();

	/* 描画ハンドルを取得			*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

	usBit = 0x0001;
	for(nOutput = 0; nOutput< 16; nOutput++) {
		if(pScreen->usUniqueOutput & usBit) {
			/* 描画先フレームバッファを変更する	*/
			nOutputBak = GDGetCurrentFrameBuffer( hDraw );
			GDSelectFrameBuffer(hDraw, nOutput);
			/* 描画実行							*/
			GWGetVmt(GPanel_VMT, pSelf)->DrawBackGround(pSelf, pDC);

			/* 描画先フレームバッファを元に戻す	*/
			GDSelectFrameBuffer(hDraw, nOutputBak);
		}
		/*									*/
		usBit <<= 1;
	}
	GWGetVmt(GPanel_VMT, pSelf)->DrawChildren(pSelf, pDC);
#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	非クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_OnNcDraw(  void *pSelf, GWDC *pDC )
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
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GPanelの背景の描画を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_DrawBackGround( void *pSelf, GWDC *pDC )
{
	GRect grClient;
	HGDRAW hDraw;
/* イメージのサイズがコントロール以上の場合は描画しない 2004/9/4 >> */
	short fDrawBG;
	GImage *pResImage;
/* イメージのサイズがコントロール以上の場合は描画しない 2004/9/4 << */
#ifdef __EVENT_DEBUG__
	GSystemTime stS,stE;
#endif /* __EVENT_DEBUG__ */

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

	/* レイヤが異なる場合の処理 */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE && GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) != ((GBaseWindow*)pSelf)->usLayerID ){
		GLayer glParam;

		/* if( GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatus( pSelf ) == FALSE ){ */
		/* 	return; */
		/* } */
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			if( GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
				return;
			}
		}else{
			if( GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatus( pSelf ) == FALSE ){
				return;
			}
		}


		hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

		GDGetLayerParam( hDraw, &glParam );

		/* クライアント領域取得 */
		GWGetVmt( GPanel_VMT, pSelf)->GetClientRect( pSelf, &grClient );

		/* 背景描画	*/
		/* 背景が透過かどうかを確認する */
		if( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern != NO_DRAW ){
			GDSetPenColor( hDraw, NO_DRAW_COLOR );
			GDSetFillAttribute( hDraw,FILL_BACK_COLOR, glParam.gcTransparentColor, glParam.gcTransparentColor );
			GDDrawRect( hDraw, &grClient );
		}

		(void)GTTaskPreempt();

		return;
	}
#endif /* _DISABLE_GLAYER_ */

	/* if( GWGetVmt( GPanel_VMT, pSelf)->GetDrawForceStatus( pSelf ) == FALSE ){ */
	/* 	return; */
	/* } */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
		if( GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
			return;
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GWGetVmt( GPanel_VMT, pSelf )->GetDrawForceStatus( pSelf ) == FALSE ){
			return;
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GPanel_VMT, pSelf)->GetClientRect( pSelf, &grClient );

/* イメージのサイズがコントロール以上の場合は描画しない 2004/9/4 >> */

	/* 背景デザインがNO_DRAWならば背景描画しない	*/
	if(((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern != NO_DRAW) {

		fDrawBG = 1;

		/* 背景イメージの確認(0の場合は設定無し) */
		if( ((GPanel*)pSelf)->gdBackGroundDesign.usImageID > 0 ){

			/* 背景イメージ実体を取得 */
			pResImage = ((GPanel*)pSelf)->pPictureData;
			if( pResImage == NULL ){
				pResImage = GRCLoadImage(((GPanel*)pSelf)->gdBackGroundDesign.usImageID);
			}
			if( pResImage ){

#if		(GD_USE_IMAGE_TRANS == 0)
				/* ピクチャデータのイメージサイズとコントロールサイズを	*/
				/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
				/* でコントロール背景が隠れてしまうので、背景色での描画	*/
				/* は必要なしと判断する									*/
				int nWidth;
				int nHeight;
				nWidth = grClient.nXmax - grClient.nXmin + 1;
				nHeight = grClient.nYmax - grClient.nYmin + 1;

				if( (pResImage->pImage->nWidth >= nWidth) &&
					(pResImage->pImage->nHeight >= nHeight) ){
					/* イメージサイズが大きいため背景描画なし */
					fDrawBG = 0;
				}
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
			}
		}
		if( fDrawBG ){

			/* 背景描画	*/
#ifdef __EVENT_DEBUG__
			GEGetSystemTime( &stS );
#endif /* __EVENT_DEBUG__ */
			GDSetPenColor( hDraw, NO_DRAW_COLOR );
			GDSetBrush( hDraw, &((GPanel*)pSelf)->gdBackGroundDesign.gbBrush );
			GDDrawRect( hDraw, &grClient );
#ifdef __EVENT_DEBUG__
			GEGetSystemTime( &stE );
#endif /* __EVENT_DEBUG__ */
		}
	}

	/* 背景イメージ表示 */
	if( ((GPanel*)pSelf)->pPictureData != NULL ){
		GDDrawImage( hDraw, ((GPanel*)pSelf)->pPictureData, 0, 0, GWGetVmt( GPanel_VMT, pSelf)->GetWidth( pSelf ), GWGetVmt( GPanel_VMT, pSelf)->GetHeight( pSelf ), 0);
	}else{
		if( ((GPanel*)pSelf)->gdBackGroundDesign.usImageID > 0 )
			GDDrawImageResource( hDraw, ((GPanel*)pSelf)->gdBackGroundDesign.usImageID, 0, 0, GWGetVmt( GPanel_VMT, pSelf)->GetWidth( pSelf ), GWGetVmt( GPanel_VMT, pSelf)->GetHeight( pSelf ));
	}

	(void)GTTaskPreempt();

	return;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 * 					   1.60    Y.Nakano	   不具合対応	 (2006/05/16)
 *					   - 図形の再描画範囲の不具合対応
 *
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_DrawChildren( void *pSelf, GWDC *pDC )
{
	HGDRAW hDraw;
	void *pvItem,*pvBackup;
	GBaseWindow* pChild;
	GBaseWindow* pOverlapChild;
	GRect grBounds;
	GRect grOverlapBounds;
	GRect grClip;
	GRect grInceptRect;
	unsigned short usPenSize;/*  2006.05.16 図形の再描画不具合対応 */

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

	/* リストの検索位置を初期化 */
	if( (pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return;

	/* クリッピング領域を取得 */
	GDGetClipRect( hDraw, &grClip );

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetVisibleStatus( pChild ) == FALSE ) continue;

#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE  &&
														GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) < GWGetVmt( GBaseWindow_VMT, pChild)->GetLayerID( pChild ) ){
			continue;
		}
#endif /* _DISABLE_GLAYER_ */

		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grBounds );

		/*  2006.05.16 枠線付き図形と直線描画で再描画されない不具合対応>> */
		switch(GWGetVmt( GBaseWindow_VMT, pChild)->GetType( pChild ) & 0xF000)
		{
			case GSHAPE_BASE:
			case GLINESHAPE_BASE:
				usPenSize = GWGetVmt( GShape_VMT, pChild)->GetPenSize( pChild );
				grBounds.nXmin -= usPenSize / 2;
				grBounds.nXmax += usPenSize / 2;
				grBounds.nYmin -= usPenSize / 2;
				grBounds.nYmax += usPenSize / 2;
				/*  角丸矩形の場合 */
				if(GWGetVmt( GBaseWindow_VMT, pChild)->GetType( pChild ) == GSRRECT)
				{
					/*  奇数幅の線の場合、下に1pix分サイズ補正 */
					grBounds.nYmax += usPenSize % 2;
				}

				break;
		}		
		/*  2006.05.16 枠線付き図形と直線描画で再描画されない不具合対応<< */

		/* 描画領域範囲内か確認 */
		if( GRInceptRect( &grBounds, &grClip, &grInceptRect ) == FALSE ){
			continue;
		}

#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
			if( GWGetVmt( GPanel_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetDrawForceStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE &&
						GWGetVmt( GBaseWindow_VMT, pChild)->GetRedrawStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
					continue;
				}
			}else{
				GWGetVmt( GBaseWindow_VMT, pChild)->SetDrawForceStatusLayer( pChild, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
			}
		}else{
#endif /* _DISABLE_GLAYER_ */
			if( GWGetVmt( GPanel_VMT, pSelf)->GetStyleStatus( pSelf, GW_STYLE_DRAWFORCE ) == FALSE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_DRAWFORCE ) == FALSE &&
						GWGetVmt( GBaseWindow_VMT, pChild)->GetStyleStatus( pChild, GW_STYLE_REDRAW ) == FALSE ){
					continue;
				}
			}else{
				GWGetVmt( GBaseWindow_VMT, pChild)->SetStyleStatus( pChild, GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif /* _DISABLE_GLAYER_ */

		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) );
		/* 子オブジェクト描画 */
		GWGetVmt( GBaseWindow_VMT, pChild)->Paint( pChild, pDC );
		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) );

		(void)GTTaskPreempt();

		pvBackup = pvItem;
		while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pOverlapChild )) != NULL ){
			GWGetVmt( GBaseWindow_VMT, pOverlapChild)->GetBounds( pOverlapChild, &grOverlapBounds );
			if( GRInceptRect( &grBounds, &grOverlapBounds, &grInceptRect ) ){
#ifndef	_DISABLE_GLAYER_
				if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
					GWGetVmt( GBaseWindow_VMT, pOverlapChild)->SetDrawForceStatusLayer( pOverlapChild,	GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
				}else{
#endif /* _DISABLE_GLAYER_ */
					GWGetVmt( GBaseWindow_VMT, pOverlapChild)->SetStyleStatus( pOverlapChild, GW_STYLE_DRAWFORCE, TRUE );
#ifndef	_DISABLE_GLAYER_
				}
#endif /* _DISABLE_GLAYER_ */
			}
		}
		pvItem = pvBackup;
	}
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
long GPanel_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;
	unsigned char ucType = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	if(GWGetVmt( GPanel_VMT, pSelf )->OnMouseMove( pSelf, ulStatus, gptPoint ) == FALSE){
		return FALSE;
	}

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		/* オブジェクトが表示中か確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetVisibleStatus( pChild ) == FALSE ){
			continue;
		}
		/* ビューフレームの座標位置を取得 */
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) ); 
		/* 子オブジェクトの左マウスボタンプレス処理実施 */
		GWGetVmt( GBaseWindow_VMT, pChild)->MouseMove( pChild, ulStatus, gptChild);
		break;
	}
	return FALSE;

}
#endif /* _ENABLE_MOUSEMOVE_ */


/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GPanelでは、座標位置に
 * 						ある子オブジェクトに対し、LButtonPress処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GPanel_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetPrevLButtonPressObject(GWGetScreen())  
			&& GWGetVmt( GScreen_VMT, GWGetScreen() )->GetPrevLButtonPressObject(GWGetScreen()) != pChild ){
			continue;
		}
		/* オブジェクトが有効化確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) );

			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( GWGetVmt( GBaseWindow_VMT, pChild)->PrePress( pChild, ulStatus, gptChild, &lReturnValue ) == TRUE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->LButtonPress( pChild, ulStatus, gptChild ) == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnLBPChild = pChild;
					((GPanel*)pSelf)->pActiveChild = pChild;
					GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
					return TRUE;
				}
			}else{
				if( lReturnValue == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnLBPChild = pChild;
					((GPanel*)pSelf)->pActiveChild = pChild;
					GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
					return TRUE;
				}else if( lReturnValue == PREPRESS_NORESPONSE ){
					/* 不感領域 */
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetConsumableStatus( pChild ) == TRUE ){
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
 *						ボタンリリース処理を行う。GPanelオブジェクトで
 *						は、LButtonPressを行った子オブジェクトに対し、
 *						LButtonReleaseの処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GPanel*)pSelf)->pOnLBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	/* 子オブジェクトの左上を原点として変換 */
	GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild )->GetXPosition(((GPanel*)pSelf)->pOnLBPChild), (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild )->GetYPosition( ((GPanel*)pSelf)->pOnLBPChild ) );
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	if( GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild)->PreRelease( ((GPanel*)pSelf)->pOnLBPChild,ulStatus, gptPoint ) == TRUE ){
		GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnLBPChild)->LButtonRelease( ((GPanel*)pSelf)->pOnLBPChild,ulStatus, gptPoint );
	}

	((GPanel*)pSelf)->pOnLBPChild = NULL;
}
#ifdef _ENABLE_RBUTTON_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GPanelでは、座標位置に
 * 						ある子オブジェクトに対し、LButtonPress処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GPanel_OnRButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	void *pvItem;
	GBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return FALSE;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		/* オブジェクトが有効化確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetXPosition( pChild ), (short)-GWGetVmt( GBaseWindow_VMT, pChild)->GetYPosition( pChild ) ); 

			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( GWGetVmt( GBaseWindow_VMT, pChild)->PrePress( pChild, ulStatus, gptChild, &lReturnValue ) == TRUE ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->RButtonPress( pChild, ulStatus, gptChild ) == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnRBPChild = pChild;
					return TRUE;
				}
			}else{
				if( lReturnValue == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					((GPanel*)pSelf)->pOnRBPChild = pChild;
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( GWGetVmt( GBaseWindow_VMT, pChild)->GetConsumableStatus( pChild ) == TRUE ){
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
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
 *						ボタンリリース処理を行う。GPanelオブジェクトで
 *						は、LButtonPressを行った子オブジェクトに対し、
 *						LButtonReleaseの処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_OnRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GPanel*)pSelf)->pOnRBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	/* 子オブジェクトの左上を原点として変換 */
	GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnRBPChild )->GetXPosition(((GPanel*)pSelf)->pOnRBPChild), (short)-GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnRBPChild )->GetYPosition( ((GPanel*)pSelf)->pOnRBPChild ) ); 
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	if( GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnRBPChild)->PreRelease( ((GPanel*)pSelf)->pOnRBPChild,ulStatus, gptPoint ) == TRUE ){
		GWGetVmt( GBaseWindow_VMT, ((GPanel*)pSelf)->pOnRBPChild)->RButtonRelease( ((GPanel*)pSelf)->pOnRBPChild,ulStatus, gptPoint );
	}

	((GPanel*)pSelf)->pOnRBPChild = NULL;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	子オブジェクトのリスト取得
 *
 *	<parameter>		:	(i)GPanel *pSelf;		:オブジェクト
 *
 *	<return>		:	子オブジェクトのリストへのポインタ
 *
 *	<description>	:	子オブジェクトのリストへのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindowList* GPanel_GetChildList( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GPanel*)pSelf)->pChildList;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
 *						管理する子オブジェクトがキーイベントを消費
 *						しない場合にはFALSEを、消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GPanel_KeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	unsigned short n;
	GBaseWindow *pFocus;
	GFocusInformation *pFocusInfo;
	GBaseWindow *pChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GPanel*)pSelf)->pActiveChild == NULL ){
		return FALSE;
	}

	/* 子オブジェクトの中でフォーカスがあたっているオブジェクトを取得 */
	pFocus = ((GPanel*)pSelf)->pActiveChild;

	/* フォーカス処理に対応しているか確認 */
	pFocusInfo = GWGetVmt( GBaseWindow_VMT, pFocus )->GetFocusInformation( pFocus );
	if( pFocusInfo == NULL ){
		return FALSE;
	}

	/* フォーカスの設定を確認する */
	for( n = 0; n < pFocusInfo->usCount; n++ ){
		/* 該当の仮想キーコードを検索 */
		if( pFocusInfo->pFocusArray[n].usKeyCode == usKeyCode ){
			/* フォーカスの移動方法が親オブジェクトに依存する場合 */
			if( pFocusInfo->pFocusArray[n].usType == GFOCUS_TYPE_PARENT ){
				return FALSE;
			}

			/* フォーカスの移動方法がIDによる移動の場合 */
			pChild = GWGetVmt( GPanel_VMT, pSelf)->GetChild( pSelf, pFocusInfo->pFocusArray[n].usID );
			if( pChild != NULL ){
				/* フォーカス移動処理実施 */
				((GPanel*)pSelf)->pActiveChild = pChild;
				GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), pChild );
				return TRUE;
			}
		}
	}

	/* キーイベントを受け付けない */
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						管理する子オブジェクトの中でアクティブになっている
 *						コントロールに対しフォーカスを当てる処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_SetFocus( void *pSelf )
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

	GWGetVmt( GPanel_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, TRUE );

	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GWGetVmt( GPanel_VMT, pSelf )->GetParent( pSelf );
	while( pParent != NULL ){
		/*  2004.08.05 mod by ILC GEN2ALL-40 >> */
		/* GWGetVmt( GBaseWindow_VMT, pParent )->SetStyleStatus( pParent, GW_STYLE_FOCUS, TRUE ); */
		GWGetVmt( GBaseWindow_VMT, pParent )->SetFocusStatus( pParent, TRUE );
		/*  2004.08.05 mod by ILC GEN2ALL-40 << */
		pParent = GWGetVmt( GBaseWindow_VMT, pParent )->GetParent( pParent );
	}

	if( ((GPanel*)pSelf)->pActiveChild != NULL )
		GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), ((GPanel*)pSelf)->pActiveChild );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
void GPanel_KillFocus( void *pSelf )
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

	GWGetVmt( GPanel_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, FALSE );

	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GWGetVmt( GPanel_VMT, pSelf )->GetParent( pSelf );
	while( pParent != NULL ){
		/*  2004.08.05 mod by ILC GEN2ALL-40 >> */
		/* GWGetVmt( GBaseWindow_VMT, pParent )->SetStyleStatus( pParent, GW_STYLE_FOCUS, FALSE ); */
		GWGetVmt( GBaseWindow_VMT, pParent )->SetFocusStatus( pParent, FALSE );
		/*  2004.08.05 mod by ILC GEN2ALL-40 << */
		pParent = GWGetVmt( GBaseWindow_VMT, pParent )->GetParent( pParent );
	}
}


/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	子オブジェクト削除処理。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCBaseWindow *pDeleteChild: ;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_DeleteChild( void * pSelf, GBaseWindow *pDeleteChild )
{
	void *pvItem;
	GBaseWindow* pChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リストからの削除処理 */

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL ){
		return;
	}

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
		if( pChild == pDeleteChild ){
#ifndef _DISABLE_POINTING_DEVICE_
			if( ((GPanel*)pSelf)->pOnLBPChild == pDeleteChild ){
				((GPanel*)pSelf)->pOnLBPChild = NULL;
			}
#ifdef _ENABLE_RBUTTON_
			if( ((GPanel*)pSelf)->pOnRBPChild == pDeleteChild ){
				((GPanel*)pSelf)->pOnRBPChild = NULL;
			}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
			if( ((GPanel*)pSelf)->pActiveChild && GWGetVmt( GScreen_VMT, GWGetScreen())->GetFocus( GWGetScreen() ) == ((GPanel*)pSelf)->pActiveChild ){
				GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), NULL );
			}
			GWGetVmt( GBaseWindow_VMT, pChild)->AddRefreshRect( pChild, NULL, GW_REFRESH_BGERASE );
			GWGetVmt( GBaseWindow_VMT, pChild)->PreDelete( pChild );
			GWGetVmt( GBaseWindow_VMT, pChild)->Delete( pChild );
			RemoveGBaseWindowList( &((GPanel*)pSelf)->pChildList, pChild );
			/* free( pChild ); */
			GMMemoryFree( ((GBaseWindow*)pChild)->ucMemorySpaceType, ((GBaseWindow*)pChild)->ucMemorySpacePlane, pChild );
			return;
		}
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	アクティブオブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nSearch;			:オブジェクト指定方法
 *						(i)GCBaseWindow *pActiveChild: ;アクティブ子オブジェクト
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	パネルがアクティブ状態になった場合にフォーカスを受け取る
 *						子オブジェクトを設定する。
 *						設定方法はオブジェクトを直接指定する方法と子オブジェクト
 *						リストの先頭および最後から検索する方法がある。
 *						nSearchには以下の値を指定する。
 *							GWINDOW_SEARCH_NON:
 *							GWINDOW_SEARCH_FROM_FIRST:
 *							GWINDOW_SEARCH_FROM_LAST:
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pActiveChildがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GPanel_SetActiveChild( void *pSelf, short nSearch, GBaseWindow *pActiveChild )
{
	void *pvItem;
	GBaseWindow* pChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pActiveChild == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return FALSE; */
/* 	} */
/* #endif */

	switch( nSearch ){
		case GWINDOW_SEARCH_NON:
			if( FindListItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pActiveChild ) == FALSE ){
				return FALSE;
			}
			((GPanel*)pSelf)->pActiveChild = pActiveChild;
			break;
		case GWINDOW_SEARCH_FROM_FIRST:	/* 先頭から検索 */
			/* リストの検索位置を初期化 */
			if( (pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
				return FALSE;

			/* リストの検索処理 */
			while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
					((GPanel*)pSelf)->pActiveChild = pChild;
					return TRUE;
				}
			}
			break;
		case GWINDOW_SEARCH_FROM_LAST:	/* 最後から検索 */
			/* リストの検索位置を初期化 */
			if( (pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
				return FALSE;

			/* リストの検索処理 */
			while( (pvItem = FindPrevItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild )) != NULL ){
				if( GWGetVmt( GBaseWindow_VMT, pChild)->GetEnableStatus( pChild ) == TRUE ){
					((GPanel*)pSelf)->pActiveChild = pChild;
					return TRUE;
				}
			}
			break;
		default:
			return FALSE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	アクティブオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	NULL:設定無し
 *						NULL以外:アクティブオブジェクトの取得
 *
 *	<description>	:	パネルがアクティブ状態になった場合にフォーカスを受け取る
 *						子オブジェクトを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow* GPanel_GetActiveChild( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GPanel*)pSelf)->pActiveChild;
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	モーダルウィンドウ終了処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nRetValue;	:モーダルウィンドウの戻り値
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルがモーダルウィンドウとして表示されている場合、
 *						そのモーダルウィンドウの終了処理を実施する。
 *						モーダルウィンドウとして表示されていない場合は、
 *						無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GPanel_EndModal(  void *pSelf, short nRetValue )
{
	GWindow *pWindow;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pWindow = (GWindow*)GWGetVmt( GPanel_VMT, pSelf)->GetParent( pSelf );

	if( GWGetVmt( GBaseWindow_VMT, pWindow )->GetType( pWindow ) == GWINDOW ){
		GWGetVmt( GWindow_VMT, pWindow )->EndModal( pWindow, nRetValue );
	}
}
/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	描画状態クリア
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの描画状態をクリアする。
 */
void GPanel_ClearDrawStatus( void *pSelf )
{
	void *pvItem;
	GBaseWindowList *pChildList;	/* リストへのポインタ 	*/
	GBaseWindow* pChild;			/* 子オブジェクト		*/
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	int i;
#endif /* _DISABLE_GLAYER_ */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	GWGetGBaseWindowVMT()->ClearDrawStatus( pSelf );

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	GDRClearDirtyRect( &((GPanel*)pSelf)->gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for( i = 0; i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[i] );
	}
#endif /* _DISABLE_GLAYER_ */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	/* リストからの削除処理 */
	/* 子オブジェクトのリスト取得 */
	pChildList = GWGetVmt( GPanel_VMT, pSelf)->GetChildList( pSelf );

	/* リストの検索位置を初期化 */
	if( (pvItem = FindFirstItemGBaseWindowList(pChildList)) == NULL ){
		return;
	}

	/* リストの検索処理 */
	while( ( pvItem = FindNextItemGBaseWindowList( pChildList, pvItem, &pChild )) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild )->ClearDrawStatus( pChild );
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	キャプションブリンクコントロールの追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GControl *pControl;	:追加するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						ブリンクを行うコントロールをリストに追加する。
 */
void GPanel_AddBlinkControl( void *pSelf, GControl *pControl )
{
	GControl *pBlink;
	GControl *pNext;

#ifdef CHECK_PARAMETER
	if (pControl == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pBlink = ((GPanel*)pSelf)->pBlinkControl;
	if( pBlink == NULL ){
		((GPanel*)pSelf)->pBlinkControl = pControl;
		GWGetVmt( GControl_VMT, pControl )->SetPrevBlinkControl( pControl, NULL );
		GWGetVmt( GControl_VMT, pControl )->SetNextBlinkControl( pControl, NULL );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->AddBaseTimerControl( GWGetScreen() );
		return;
	}

	while( pBlink != NULL ){
		if( pBlink == pControl ){
			return;
		}
		pNext = GWGetVmt( GControl_VMT, pBlink )->GetNextBlinkControl(pBlink);
		if( pNext == NULL ){
			GWGetVmt( GControl_VMT, pBlink )->SetNextBlinkControl( pBlink, pControl );
			GWGetVmt( GControl_VMT, pControl )->SetPrevBlinkControl( pControl, pBlink );
			GWGetVmt( GControl_VMT, pControl )->SetNextBlinkControl( pControl, NULL );
			GWGetVmt( GScreen_VMT, GWGetScreen() )->AddBaseTimerControl( GWGetScreen() );
			return;
		}
		pBlink = pNext;
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	キャプションブリンクコントロールの削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GControl *pControl;	:削除するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						ブリンクを停止するコントロールをリストから
 *						削除する。
 */
void GPanel_RemoveBlinkControl( void *pSelf, GControl *pControl )
{
	GControl *pBlink;
	GControl *pPrev,*pNext;

	pBlink = ((GPanel*)pSelf)->pBlinkControl;
	if( pBlink == NULL ){
		return;
	}

	if( pBlink == pControl ){
		pNext = GWGetVmt( GControl_VMT, pBlink )->GetNextBlinkControl(pBlink);
		if( pNext ){
			GWGetVmt( GControl_VMT, pNext )->SetPrevBlinkControl( pNext, NULL);
		}
		((GPanel*)pSelf)->pBlinkControl = pNext;
		GWGetVmt( GScreen_VMT, GWGetScreen() )->RemoveBaseTimerControl( GWGetScreen() );
		return;
	}

	while( pBlink != NULL ){
		pNext = GWGetVmt( GControl_VMT, pBlink )->GetNextBlinkControl(pBlink);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pControl ){
			pPrev = GWGetVmt( GControl_VMT, pControl )->GetPrevBlinkControl(pControl);
			pNext = GWGetVmt( GControl_VMT, pControl )->GetNextBlinkControl(pControl);
			if( pNext )
			{
				GWGetVmt( GControl_VMT, pNext )->SetPrevBlinkControl(pNext, pPrev);
			}
			if( pPrev ){
				GWGetVmt( GControl_VMT, pPrev )->SetNextBlinkControl(pPrev, pNext);
			}
			GWGetVmt( GScreen_VMT, GWGetScreen() )->RemoveBaseTimerControl( GWGetScreen() );
			return;
		}
		pBlink = pNext;
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	キャプションスクロールコントロールの追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GControl *pControl;	:追加するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						スクロールを行うコントロールをリストに追加する。
 */
void GPanel_AddScrollControl( void *pSelf, GControl *pControl )
{
	GControl *pScroll;
	GControl *pNext;

#ifdef CHECK_PARAMETER
	if (pControl == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pScroll = ((GPanel*)pSelf)->pScrollControl;
	if( pScroll == NULL ){
		((GPanel*)pSelf)->pScrollControl = pControl;
		GWGetVmt( GControl_VMT, pControl)->SetPrevScrollControl( pControl, NULL );
		GWGetVmt( GControl_VMT, pControl)->SetNextScrollControl( pControl, NULL );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->AddBaseTimerControl( GWGetScreen() );
		return;
	}

	while( pScroll != NULL ){
		if( pScroll == pControl ){
			return;
		}
		pNext = GWGetVmt( GControl_VMT, pScroll)->GetNextScrollControl( pScroll );
		if( pNext == NULL ){
			GWGetVmt( GControl_VMT, pScroll)->SetNextScrollControl( pScroll, pControl );
			GWGetVmt( GControl_VMT, pControl)->SetPrevScrollControl( pControl, pScroll );
			GWGetVmt( GControl_VMT, pControl)->SetNextScrollControl( pControl, NULL );
			GWGetVmt( GScreen_VMT, GWGetScreen() )->AddBaseTimerControl( GWGetScreen() );
			return;
		}
		pScroll = pNext;
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	キャプションスクロールコントロールの削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCControl *pControl;	:削除するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						スクロールを停止するコントロールをリストから
 *						削除する。
 */
void GPanel_RemoveScrollControl( void *pSelf, GControl *pControl )
{
	GControl *pScroll;
	GControl *pPrev,*pNext;

	pScroll = ((GPanel*)pSelf)->pScrollControl;
	if( pScroll == NULL ){
		return;
	}

	if( pScroll == pControl ){
		pNext = GWGetVmt( GControl_VMT, pScroll)->GetNextScrollControl(pScroll);
		if( pNext ){
			GWGetVmt( GControl_VMT, pNext)->SetPrevScrollControl( pNext, NULL );
		}
		((GPanel*)pSelf)->pScrollControl = pNext;
		GWGetVmt( GScreen_VMT, GWGetScreen() )->RemoveBaseTimerControl( GWGetScreen() );
		return;
	}

	while( pScroll != NULL ){
		pNext = GWGetVmt( GControl_VMT, pScroll)->GetNextScrollControl(pScroll);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pControl ){
			pPrev = GWGetVmt( GControl_VMT, pControl)->GetPrevScrollControl(pControl);
			pNext = GWGetVmt( GControl_VMT, pControl)->GetNextScrollControl(pControl);
			if( pNext )
			{
				GWGetVmt( GControl_VMT, pNext)->SetPrevScrollControl( pNext, pPrev );
			}
			if( pPrev ){
				GWGetVmt( GControl_VMT, pPrev)->SetNextScrollControl( pPrev, pNext );
			}
			GWGetVmt( GScreen_VMT, GWGetScreen() )->RemoveBaseTimerControl( GWGetScreen() );
			return;
		}
		pScroll = pNext;
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usTimerID;	:タイマイベントID
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルオブジェクトのタイマ処理
 *						usTimerIDがGSCREEN_BASE_TIMER_IDの場合、キャプション
 *						ブリンクとキャプションスクロールを行う。本関数を
 *						派生パネルクラスでオーバーライドした場合は親クラスの
 *						Timer関数をコールする必要がある。
 */
void GPanel_Timer( void *pSelf, unsigned short usTimerID )
{
	short nTurn = FALSE;
	GControl *pControl;
	GSystemTime pNowTime;

	/* 非表示のパネル（ビューフレーム）は何もしない 2005.01.24 >> */
	if(!(((GBaseWindow*)pSelf)->ulStyle & GW_STYLE_VISIBLE))
	{
		return;
	}
	/* 非表示のパネル（ビューフレーム）は何もしない 2005.01.24 << */

	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			/*  現在時刻取得 */
			GEGetSystemTime( &pNowTime );

			if( ((GPanel*)pSelf)->ucBlinkStatus == GCBLINK_BLINK_OFF ){
				/*  ブリンクOFF状態 */
				if( ((GPanel*)pSelf)->lBlinkOffInterval <= ( unsigned )( GECompareSystemTime( &((GPanel*)pSelf)->stPrevBlinkTime, &pNowTime ) ) )
				{
					((GPanel*)pSelf)->ucBlinkStatus = GCBLINK_BLINK_ON;
					nTurn = TRUE;
				}
			}else if( ((GPanel*)pSelf)->ucBlinkStatus == GCBLINK_BLINK_ON ){
				/*  ブリンクON状態 */
				if( ((GPanel*)pSelf)->lBlinkOnInterval <= ( unsigned )( GECompareSystemTime( &((GPanel*)pSelf)->stPrevBlinkTime, &pNowTime ) ) )
				{
					((GPanel*)pSelf)->ucBlinkStatus = GCBLINK_BLINK_OFF;
					nTurn = TRUE;
				}
			}
			if( nTurn == TRUE ){
				/*  ブリンク処理 */
				((GPanel*)pSelf)->stPrevBlinkTime = pNowTime;
				pControl = ((GPanel*)pSelf)->pBlinkControl;
				while( pControl != NULL ){
					/* 表示中のコントロールのみ 2005.01.24 >> */
					if(GWGetVmt( GControl_VMT, pControl)->GetVisibleStatus(pControl))
					{
						/* 表示中のコントロールのみ 2005.01.24 << */
					GWGetVmt( GControl_VMT, pControl)->SetBlinkStatus( pControl, ((GPanel*)pSelf)->ucBlinkStatus );
					/* 表示中のコントロールのみ 2005.01.24 >> */
					}
					/* 表示中のコントロールのみ 2005.01.24 << */
					pControl = GWGetVmt( GControl_VMT, pControl)->GetNextBlinkControl( pControl );
				}
			}
			pControl = ((GPanel*)pSelf)->pScrollControl;
			while( pControl != NULL ){
				/* 表示中のコントロールのみ 2005.01.24 >> */
				if(GWGetVmt( GControl_VMT, pControl)->GetVisibleStatus(pControl))
				{
					/* 表示中のコントロールのみ 2005.01.24 << */
				GWGetVmt( GControl_VMT, pControl)->Timer( pControl, usTimerID );
				/* 表示中のコントロールのみ 2005.01.24 >> */
				}
				/* 表示中のコントロールのみ 2005.01.24 << */
				pControl = GWGetVmt( GControl_VMT, pControl)->GetNextScrollControl(pControl);
			}
			break;
	}
}


/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
void GPanel_SetFocusStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GPanel_VMT, pSelf )->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GPanel_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );
}

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
/*
 *	<histroy>		:  1.00 		 関数作成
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
void GPanel_AddDirtyRect(	 void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );

#ifdef _MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GWGetVmt( GPanel_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefresh, &grRefresh, fErase );
	}else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefresh, pRefreshRect, fErase );
	}
#else
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}
#endif

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		if( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
			GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, fErase );
		}else{
			GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRect( pParent, &grRefresh, GW_REFRESH_BGNOERASE );
		}
	}
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00 		 関数作成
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
void GPanel_AddDirtyRectLayer(	void *pSelf, unsigned short usLayerID,
										GRect *pRefreshRect,
										short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GBaseWindow *pParent;

	GWGetVmt( GBaseWindow_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );

#ifdef _MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GWGetVmt( GPanel_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
	}else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &((GPanel*)pSelf)->gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
	}
#else
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
	}

	if( pRefreshRect == NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetClientRect( pSelf, &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}
#endif

	pParent = GWGetVmt( GBaseWindow_VMT, pSelf )->GetParent( pSelf );
	if( pParent != NULL ){
		GWGetVmt( GBaseWindow_VMT, pSelf )->GetPosition( pSelf, &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		if( ((GPanel*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
			GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRectLayer( pParent, usLayerID, &grRefresh, fErase );
		}else{
			GWGetVmt( GBaseWindow_VMT, pParent )->AddDirtyRectLayer( pParent, usLayerID, &grRefresh, GW_REFRESH_BGNOERASE );
		}
	}
}
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	ピクチャデータの設定
 *
 *	<parameter>		:	(i)void *pSelf;
 *									:オブジェクト
 *						(i)unsigned char ucType;
 *									:ピクチャデータを設定する状態
 *						(i)GImage *pPicutreData;
 *									:ピクチャデータへのポインタ
 *
 *	<return>		:	前回使用していたピクチャデータへのポインタ
 *
 *	<description>	:	動的にピクチャデータを設定する。
 */
GImage *GPanel_SetPictureData(
							void *pSelf,
							GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
	int fRefresh = 1;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 直前のピクチャデータを保持 */
	pPrevPictureData = ((GPanel*)pSelf)->pPictureData;

	/* ピクチャデータを設定 */
	((GPanel*)pSelf)->pPictureData = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( fRefresh ){
		if( GWGetVmt( GPanel_VMT, pSelf )->GetVisibleStatus( pSelf ) == FALSE ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && pPictureData == NULL ){
			fRefresh = 0;
		}
	}

	/* 再描画要求を発行しない場合直前のピクチャデータを返し終了 */
	if( fRefresh ){
		/* 再描画要求の発行 */
		GWGetVmt( GPanel_VMT, pSelf)->AddRefreshRect(
			pSelf,
			NULL,
			GW_REFRESH_BGERASE );
	}


	/* 直前のピクチャデータを返す */
	return pPrevPictureData;
}

/*
 *	<histroy>		:  1.00 		 関数作成
 *
 *	<summary>		:	ピクチャデータの取得
 *
 *	<parameter>		:	(i)void *pSelf;
 *									:オブジェクト
 *
 *	<return>		:	現在のピクチャデータへのポインタ
 *
 *	<description>	:	現在設定されているピクチャデータを返す。
 */
GImage *GPanel_GetPictureData(
							void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* ピクチャデータを返す */
	return ((GPanel*)pSelf)->pPictureData;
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
void GPanel_Active( void* pSelf )
{
	void *pvItem;
	GBaseWindow *pChild = NULL;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGBaseWindowVMT()->Active( pSelf );

	/* リストの検索位置を初期化 */
	pvItem = FindFirstItemGBaseWindowList( &((GPanel*)pSelf)->pChildList );

	/* リストの検索処理 */
	while( (pvItem = FindNextItemGBaseWindowList( &((GPanel*)pSelf)->pChildList, pvItem, &pChild)) != NULL ){
		/* 指定の子オブジェクトか確認 */
		GWGetVmt( GBaseWindow_VMT, pChild)->Active( pChild );
	}
}

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)void *pSelf;			:パネルオブジェクトへのポインタ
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
short GPanel_SetActiveCoordinate(void *pSelf, short nActive)
{
	GPanel *		pPanel = (GPanel *)pSelf;
	GBaseWindow *	pChild;
	void *			pvItem;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
	if(nActive < 0 || nActive > MAX_NUM_COORDINATE) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* パネルの座標値を変更する		*/
	GWGetGBaseWindowVMT()->SetActiveCoordinate((GBaseWindow *)pPanel, nActive);

	/* 子オブジェクトを検索			*/
	pvItem = FindFirstItemGBaseWindowList(&pPanel->pChildList);
	if(pvItem != NULL) {
		while((pvItem = FindNextItemGBaseWindowList(&pPanel->pChildList, pvItem, &pChild)) != NULL) {
			/* 子オブジェクト(コントロール・図形)の座標値を変更する	*/
			GWGetVmt( GBaseWindow_VMT, pChild )->SetActiveCoordinate((GBaseWindow *)pChild, nActive);
		}
	}

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	座標位置のオブジェクト取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	座標位置のオブジェクト
 *
 *	<description>	:	指定された座標位置の子オブジェクトを取得する。
 */
GBaseWindow* GPanel_GetPositionChild( void *pSelf, GPoint gptPoint)
{
	void		*pvItem;
	GBaseWindow *pChild = NULL;
	GRect		grChild;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( &((GPanel*)pSelf)->pChildList )) == NULL )
		return NULL;

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList(&((GPanel*)pSelf)->pChildList, pvItem, &pChild)) != NULL ){
		GWGetVmt( GBaseWindow_VMT, pChild)->GetBounds( pChild, &grChild );
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == TRUE ){
			return pChild;
		}
	}
	return NULL;
}

/*
 *
 *	<summary>		:	不感領域を設定
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(i)unsigned long ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を設定する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GPanel_SetNoResponseBaseArea( void *pSelf, unsigned short usArea, long lLength )
{
	lLength = max( 0, lLength );
	lLength = min( 65535, lLength );

	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			((GPanel*)pSelf)->usNoResponseBaseUp = (unsigned short)lLength;
			((GPanel*)pSelf)->usNoResponseBaseDown = (unsigned short)lLength;
			((GPanel*)pSelf)->usNoResponseBaseLeft = (unsigned short)lLength;
			((GPanel*)pSelf)->usNoResponseBaseRight = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_UP:
			((GPanel*)pSelf)->usNoResponseBaseUp = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_DOWN:
			((GPanel*)pSelf)->usNoResponseBaseDown = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_LEFT:
			((GPanel*)pSelf)->usNoResponseBaseLeft = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_RIGHT:
			((GPanel*)pSelf)->usNoResponseBaseRight = (unsigned short)lLength;
			break;
		default:
			break;
	}
}

/*
 *
 *	<summary>		:	不感領域を取得
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(o)unsigned long *ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を取得する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GPanel_GetNoResponseBaseArea(void *pSelf, unsigned short usArea, long *lLength )
{
	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			if( ((GPanel*)pSelf)->usNoResponseBaseUp == ((GPanel*)pSelf)->usNoResponseBaseDown 
				&& ((GPanel*)pSelf)->usNoResponseBaseUp == ((GPanel*)pSelf)->usNoResponseBaseLeft
				&& ((GPanel*)pSelf)->usNoResponseBaseUp == ((GPanel*)pSelf)->usNoResponseBaseRight ){
				/* すべて同じ */
				*lLength = ((GPanel*)pSelf)->usNoResponseBaseUp;
			}else{
				/* どこか違う */
				*lLength = -1;
			}
			break;
		case GBTN_NORESAREA_UP:
			*lLength = ((GPanel*)pSelf)->usNoResponseBaseUp;
			break;
		case GBTN_NORESAREA_DOWN:
			*lLength = ((GPanel*)pSelf)->usNoResponseBaseDown;
			break;
		case GBTN_NORESAREA_LEFT:
			*lLength = ((GPanel*)pSelf)->usNoResponseBaseLeft;
			break;
		case GBTN_NORESAREA_RIGHT:
			*lLength = ((GPanel*)pSelf)->usNoResponseBaseRight;
			break;
		default:
			break;
	}
}

void GPanel_SetReleaseType (void *pSelf, unsigned char ucType)
{
	((GPanel*)pSelf)->ucReleaseType = ucType;
}

void GPanel_GetReleaseType (void *pSelf, unsigned char *ucType )
{
	*ucType = ((GPanel*)pSelf)->ucReleaseType;
}

/*
 *	<summary>		:	子オブジェクトの検索
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usIdx;	:検索する子オブジェクトのインデックス
 *
 *	<return>		:	NULL固定
 *
 *	<description>	:	指定のIDを持つGPanelの子オブジェクトを検索する。
 *
 *	<exception>		:	指定のインデックス値を持つGCPanelの子オブジェクトを返す。
 *						Panelクラスの継承クラス(GPanel00000など)でオーバライドして使用する。
 */
GBaseWindow *GPanel_GetChildAt( void *pSelf, unsigned short usID )
{
	return (GBaseWindow*)NULL;
}
