#include <stdlib.h>
#include <string.h>
#include <gcachetext.h>
#include <gscreen.h>

#include "genifa.h"
#include "gprivate.h"

extern unsigned long ulMaxStringResource;

/*
 *	<summary>		:	GCacheText用関数テーブル
 *
 *	<description>	:	GCacheTextおよびその親クラスで定義している関数
 *						テーブル構造体である。GCacheTextおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GCacheText_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GCacheText_MessageProcedure,
	GCacheText_CallBackMessageProcedure,
	GCacheText_GetType,
	GCacheText_GetID,
	GCacheText_GetXPosition,
	GCacheText_GetYPosition,
	GCacheText_GetPosition,
	GCacheText_GetWidth,
	GCacheText_GetHeight,
	GCacheText_GetSize,
	GCacheText_SetBounds,
	GCacheText_GetBounds,
	GCacheText_CalcClientRect,
	GCacheText_GetClientRect,
	GCacheText_ClientToScreen,
	GCacheText_GetStyle,
	GCacheText_SetVisibleStatus,
	GCacheText_GetVisibleStatus,
	GCacheText_SetEnableStatus,
	GCacheText_GetEnableStatus,
	GCacheText_SetConsumableStatus,
	GCacheText_GetConsumableStatus,
	GCacheText_SetCaptionStatus,
	GCacheText_GetCaptionStatus,
	GCacheText_SetFocusStatus,
	GCacheText_GetFocusStatus,
	GCacheText_SetStyleStatus,
	GCacheText_GetStyleStatus,
	GCacheText_SetParent,
	GCacheText_GetParent,
	GCacheText_SetFocusInformation,
	GCacheText_GetFocusInformation,
	GCacheText_Create,
	GCacheText_Delete,
	GCacheText_ImportProperty,
	GCacheText_ExportProperty,
	GCacheText_Paint,
	GCacheText_OnDraw,
	GCacheText_OnNcDraw,
	GCacheText_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GCacheText_MouseMove,
	GCacheText_OnMouseMove,
	GCacheText_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GCacheText_LButtonPress,
	GCacheText_OnLButtonPress,
	GCacheText_OnNcLButtonPress,
	GCacheText_LButtonRelease,
	GCacheText_OnLButtonRelease,
	GCacheText_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GCacheText_RButtonPress,
	GCacheText_OnRButtonPress,
	GCacheText_OnNcRButtonPress,
	GCacheText_RButtonRelease,
	GCacheText_OnRButtonRelease,
	GCacheText_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GCacheText_KeyPress,
	GCacheText_KeyRelease,
	GCacheText_SetFocus,
	GCacheText_KillFocus,
	GCacheText_Timer,
	GCacheText_User,
	GCacheText_Char,
	GCacheText_Close,
	GCacheText_DeleteChild,
	GCacheText_SetMemorySpace,
	GCacheText_GetMemorySpace,
	GBaseWindow_SetDrawForceStatus,
	GCacheText_GetDrawForceStatus,
	GCacheText_SetRedrawStatus,
	GCacheText_GetRedrawStatus,
	GCacheText_ClearDrawStatus,
	GCacheText_AddDirtyRect,
	GCacheText_SetPrevTimerObject,
	GCacheText_GetPrevTimerObject,
	GCacheText_SetNextTimerObject,
	GCacheText_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GCacheText_AddDirtyRectLayer,
	GCacheText_SetDrawForceStatusLayer,
	GCacheText_GetDrawForceStatusLayer,
	GCacheText_SetRedrawStatusLayer,
	GCacheText_GetRedrawStatusLayer,
	GCacheText_SetLayerID,
	GCacheText_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GCacheText_HoldImageData,
	GCacheText_GetImageData,
	GCacheText_CleanImageData,
	GCacheText_Active,
	GCacheText_OnActive,
	GCacheText_SetActiveStatus,
	GCacheText_GetActiveStatus,

	GCacheText_OnCreate,
	GCacheText_PreDelete,
	GCacheText_PreKeyPress,
	GCacheText_PreKeyRelease,
	GCacheText_OnUser,
	GCacheText_PrePress,
	GCacheText_PreRelease,
	GCacheText_PrePaint,
	GCacheText_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GCacheText_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GCacheText_OnUpdateDB,	/* GUIデータベース対応 */
	GCacheText_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GCacheText_CallBackMessage,
	/* スクロール関連処理 */
	GCacheText_SetPrevBlinkControl,
	GCacheText_GetPrevBlinkControl,
	GCacheText_SetNextBlinkControl,
	GCacheText_GetNextBlinkControl,
	GCacheText_SetBlinkStatus,
	GCacheText_GetBlinkStatus,
	GCacheText_SetBlinkEnableStatus,
	GCacheText_GetBlinkEnableStatus,
	GCacheText_StartCaptionBlink,
	GCacheText_StopCaptionBlink,
	GCacheText_SetBlinkType,
	GCacheText_GetBlinkType,
	GCacheText_SetPrevScrollControl,
	GCacheText_GetPrevScrollControl,
	GCacheText_SetNextScrollControl,
	GCacheText_GetNextScrollControl,
	GCacheText_StartCaptionScroll,
	GCacheText_StopCaptionScroll,
	GCacheText_PauseCaptionScroll,
	GCacheText_RestartCaptionScroll,
	GCacheText_SetCaptionScrollStatus,
	GCacheText_GetCaptionScrollStatus,
	GCacheText_IsCaptionOutOfBounds,
	GCacheText_SetCaptionScrollDelayTime,
	GCacheText_GetCaptionScrollDelayTime,
	GCacheText_SetCaptionScrollRefreshTime,
	GCacheText_GetCaptionScrollRefreshTime,
	GCacheText_SetCaptionScrollMovementValue,
	GCacheText_GetCaptionScrollMovementValue,
	GCacheText_SetCaptionScrollStartPosition,
	GCacheText_GetCaptionScrollStartPosition,
	GCacheText_SetCaptionScrollPosition,
	GCacheText_GetCaptionScrollPosition,
	GCacheText_IsCaptionScrollFinish,
	GCacheText_SetCaptionScrollEnable,
	GCacheText_GetCaptionScrollEnable,
	GCacheText_UpdateScroll,
	GCacheText_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GCacheText_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GCacheTextメソッド */
	GCacheText_SetString,
	GCacheText_GetString,
	GCacheText_SetStringID,
	GCacheText_GetStringID,
	GCacheText_SetCaptionColor,
	GCacheText_GetCaptionColor,
	GCacheText_SetCacheMode,
	GCacheText_GetCacheMode,
	GCacheText_GetCacheStatus,
	GCacheText_SetStringAndID,
	GCacheText_RefreshCache,

#if 0
	/* スクロール関連処理 */
	GCacheText_SetPrevScrollControl,
	GCacheText_GetPrevScrollControl,
	GCacheText_SetNextScrollControl,
	GCacheText_GetNextScrollControl,
	GCacheText_StartCaptionScroll,
	GCacheText_StopCaptionScroll,
	GCacheText_PauseCaptionScroll,
	GCacheText_RestartCaptionScroll,
	GCacheText_SetCaptionScrollStatus,
	GCacheText_GetCaptionScrollStatus,
	GCacheText_IsCaptionOutOfBounds,
	GCacheText_SetCaptionScrollDelayTime,
	GCacheText_GetCaptionScrollDelayTime,
	GCacheText_SetCaptionScrollRefreshTime,
	GCacheText_GetCaptionScrollRefreshTime,
	GCacheText_SetCaptionScrollMovementValue,
	GCacheText_GetCaptionScrollMovementValue,
	GCacheText_SetCaptionScrollStartPosition,
	GCacheText_GetCaptionScrollStartPosition,
	GCacheText_SetCaptionScrollPosition,
	GCacheText_GetCaptionScrollPosition,
	GCacheText_IsCaptionScrollFinish,
	GCacheText_SetCaptionScrollEnable,
	GCacheText_GetCaptionScrollEnable,
	GCacheText_UpdateScroll,
#endif
};

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	GCacheText関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GCacheTextオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GCacheText_VMT *GWGetGCacheTextVMT( void )
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GCacheTextオブジェクトのメモリを確保し、初期化を実施する。
 */
GCacheText* GWNewGCacheText( void )
{
	unsigned char ucType,ucPlane;
	GCacheText *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GCacheText*)GMMemoryAlloc( ucType, ucPlane, sizeof(GCacheText));
	if( pNewObject == NULL )
		return NULL;

	memset( pNewObject, 0, sizeof(GCacheText) );

	GWInitGCacheText( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
 *						GControlのオブジェクト生成処理では、親クラスの処理を
 *						実施後GM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCacheText_Create( void * pSelf, GBaseWindow *pParent )
{
	GPanel *pPanel;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( GWGetGBaseWindowVMT()->Create( (GBaseWindow*)pSelf, pParent ) == FALSE ){
		return FALSE;
	}

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		GWGetVmt( GCacheText_VMT,pSelf )->StartCaptionScroll( pSelf );
	}

	/* [FB-058]Blinkの登録を行うようにした */
	if( GWGetVmt( GControl_VMT,pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT,pSelf )->GetParent( pSelf );
		GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, pSelf );
	}

	return (short)GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONCREATE, 0, 0);
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GCacheText* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GCacheTextオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGCacheText( GCacheText* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	GWInitGControl( (GControl*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GCACHETEXT;

	pSelf->usCacheType		= GCACHETEXT_MODE_NONE;
	pSelf->ulLimitLength	= 0;
	pSelf->gcColor			= 0;
	pSelf->usStringID		= 0;
	pSelf->usFontID			= 0;
	pSelf->pString			= NULL;
	pSelf->usCacheStatus	= TRUE;
	memset( &(pSelf->gcCacheMng), 0, sizeof(GCacheTextManager) );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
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
 *						GCacheTextでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GCacheText )
GInheritMP( GControl )

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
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
 *						GCacheTextでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GCacheText )
GEndClassCBMP()




/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GCacheTextProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCacheTextオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCacheTextProperty*にキャストしている。
 *						引数にはGCacheTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCacheText_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GCacheTextProperty *pProperty;
	unsigned char ucType,ucPlane;
//	GSimpleFont *pgsFont;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( GWGetGControlVMT()->ImportProperty( (GControl*)pSelf, pImport ) == FALSE ) {
		return FALSE;
	}

	pProperty = (GCacheTextProperty*)pImport;

	((GCacheText*)pSelf)->usCacheType = (unsigned short)pProperty->ulCacheType;
	((GCacheText*)pSelf)->ulLimitLength = pProperty->ulLimitLength;
	((GCacheText*)pSelf)->gcColor = pProperty->gcColor;
	((GCacheText*)pSelf)->usStringID = pProperty->usStringID;
	((GCacheText*)pSelf)->usFontID = pProperty->usFontID;

	/* 最大文字数に応じた作業用領域を確保する */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	((GCacheText*)pSelf)->pString = (GTCHAR*)GMMemoryAlloc( ucType, ucPlane, sizeof(GTCHAR) * (pProperty->ulLimitLength + 1) );
	if( ((GCacheText*)pSelf)->pString == NULL){
		return FALSE;
	}

	/*表示用文字列を初期化*/
	if( ((GCacheText*)pSelf)->usStringID!=0 ){
		GCacheText_SetStringAndID( pSelf, GRCLoadString( ((GCacheText*)pSelf)->usStringID ), ((GCacheText*)pSelf)->usStringID);
	}else{
		((GCacheText*)pSelf)->pString[0] = '\0';
	}

	/* フラグ情報の初期化 */
	((GCacheText*)pSelf)->usIsScrollFinished = FALSE;
	((GCacheText*)pSelf)->usIsRefreshCache = FALSE;

	/* キャッシュモード判定 */
	if( ((GCacheText*)pSelf)->usCacheType == GCACHETEXT_MODE_NONE ) {
		/* キャッシュ無し */
		((GCacheText*)pSelf)->usCacheStatus = FALSE;
	} else {
		/* キャッシュ有り */
		((GCacheText*)pSelf)->usCacheStatus = TRUE;
	}

	/* フォントハンドラの取得 */
//	pgsFont = GRCLoadFont(((GCacheText*)pSelf)->usFontID );
	GCacheText_CreateFontCacheManager( pSelf );

//#ifndef __GDELETE_PROP_SCROLL__
	((GControl*)pSelf)->gcsScroll.gcspProperty = pProperty->gcspProperty;
//#endif//__GDELETE_PROP_SCROLL__

#ifndef __GCONTROL_OPTIMIZE__
	GCBSetCaptionBlinkProperty( &((GControl*)pSelf)->gcbBlink,  &pProperty->gcbpProperty );

	if( GWGetVmt( GControl_VMT, pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
		if( pPanel != NULL ){
			GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, pSelf );
		}
	}
#endif//__GCONTROL_OPTIMIZE__

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GCacheTextProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCacheTextオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCacheTextProperty*にキャストしている。
 *						引数にはGCacheTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCacheText_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GCacheTextProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GWGetGControlVMT()->ExportProperty( (GControl*)pSelf, pExport );

	pProperty = (GCacheTextProperty*)pExport;

	pProperty->ulCacheType = ((GCacheText*)pSelf)->usCacheType;
	pProperty->ulLimitLength = ((GCacheText*)pSelf)->ulLimitLength;
	pProperty->gcColor =  ((GCacheText*)pSelf)->gcColor;
	pProperty->usStringID = ((GCacheText*)pSelf)->usStringID;
	pProperty->usFontID = ((GCacheText*)pSelf)->usFontID;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCacheTextオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCacheText_DrawControl( void * pSelf, GWDC *pDC )
{
	GRect grClient;
	HGFONT hFont;
	HGDRAW hDraw;
	GRect grClip;			/* クリッピング領域矩形 */
	GRect grClipClient;		/*クリッピング領域とクライアント領域のAND*/
	GCaption gcCaption;
	short nControlWidth;
	short nCreateStatus = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GCacheText_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* クリッピング領域取得 */
	GDGetClipRect(hDraw, &grClip);

	/*クライアント領域とクリッピング領域のAND*/
	if(GRInceptRect(&grClient, &grClip, &grClipClient) == FALSE ){
		/*クライアント領域とクリッピング領域が重なっていない場合、無処理*/
		return;
	}

	gcCaption.gcColor = ((GCacheText*)pSelf)->gcColor;
	gcCaption.nBottomMargin = 0;
	gcCaption.nLeftMargin = 0;
	gcCaption.nRightMargin = 0;
	gcCaption.nTopMargin = 0;
	gcCaption.ucHPosition = 0;
	gcCaption.ucVPosition = 0;

	/*=== 文字列描画処理 ===*/
	/* キャプション文字列表示 */
#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	if( !( GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
		GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
		GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif//__GCACHETEXT_DELETE_PROP_BLINK__
		if( ((GCacheText*)pSelf)->pString != NULL ){
			if( (_gtslen(((GCacheText*)pSelf)->pString))>0 ){
				hFont = GDSetSimpleFontResource( hDraw, ((GCacheText*)pSelf)->usFontID );
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__

				nControlWidth = GWGetVmt( GCacheText_VMT,pSelf)->GetWidth( pSelf );

				if( (((GCacheText*)pSelf)->usCacheType != GCACHETEXT_MODE_NONE) && ((((GCacheText*)pSelf)->gcCacheMng.pCache == NULL) || (((GCacheText*)pSelf)->usIsRefreshCache == TRUE ))){
					/* 文字列のキャッシュ領域への書き込み */
					nCreateStatus = GDCreateCacheString( hDraw, ((GCacheText*)pSelf)->pString , nControlWidth, &((GCacheText*)pSelf)->gcCacheMng, TRUE );
					((GCacheText*)pSelf)->usIsRefreshCache = FALSE;
					
					if(((GCacheText*)pSelf)->usCacheStatus == TRUE) {
						if( nCreateStatus == FALSE ) {
							GWGetVmt( GCacheText_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONABORTCACHE, 0, 0 );
							((GCacheText*)pSelf)->usCacheStatus = FALSE;
						} else {
							((GCacheText*)pSelf)->usCacheStatus = TRUE;
						}
					}
				}

				if( ((GCacheText*)pSelf)->usIsScrollFinished == TRUE ) {
					GDCreateCacheString( hDraw, ((GCacheText*)pSelf)->pString, nControlWidth, &((GCacheText*)pSelf)->gcCacheMng, FALSE );
					((GCacheText*)pSelf)->usIsScrollFinished = FALSE;
				}
	
				if( GWGetVmt( GCacheText_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END)){
					if(((GCacheText*)pSelf)->usCacheStatus==TRUE ){ 
						GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ,&(((GCacheText*)pSelf)->gcCacheMng)); /* 描画 */
					}
					else{
						GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
					}
				}else{
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
//					GDDrawCaptionString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString );
					if(((GCacheText*)pSelf)->usCacheStatus==TRUE ){ 
						GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, 0, &(((GCacheText*)pSelf)->gcCacheMng)); /* 描画 */
					}
					else{
						GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, 0 ); /* 描画 */
					}
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
				}
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
				GFReleaseFont( hFont );
			}
		}
#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	}
#endif//__GCACHETEXT_DELETE_PROP_BLINK__

#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	if( GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
			if( ((GCacheText*)pSelf)->pString != NULL ){
				if( (_gtslen(((GCacheText*)pSelf)->pString))>0 ){
					hFont = GDSetSimpleFontResource( hDraw, ((GCacheText*)pSelf)->usFontID ); /* 登録 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
//					gcCaption = ((GCacheText*)pSelf)->gcCaption;
					gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
					GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
					if( GWGetVmt( GCacheText_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
						if(((GCacheText*)pSelf)->usCacheStatus==TRUE ){ 
							GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ,&(((GCacheText*)pSelf)->gcCacheMng)); /* 描画 */
						}
						else{
							GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
						}
					}else{
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
//						GDDrawCaptionStringResource( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->usStringID ); /* 描画 */
						if(((GCacheText*)pSelf)->usCacheStatus==TRUE ){ 
							GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, 0, &(((GCacheText*)pSelf)->gcCacheMng)); /* 描画 */
						}
						else{
							GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, 0 ); /* 描画 */
						}
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
					}
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
					GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
					GFReleaseFont( hFont );								  /* 開放 */
				}
			}
		}else if( GWGetVmt( GCacheText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, -1 );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, -1, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grClient );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GCACHETEXT_DELETE_PROP_BLINK__
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示文字列設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const char *pString;	:表示文字列
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	表示文字列を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCacheText_SetString( void * pSelf, GTCHAR *pString )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( pString == NULL ) return FALSE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( _gtscmp( pString, ((GCacheText*)pSelf)->pString ) == 0 ){
		return TRUE;
	}
#endif

	GCacheText_SetStringAndID( pSelf, pString, 0 );

	/* キャッシュ再構築処理 */
	GWGetVmt( GCacheText_VMT, pSelf)->RefreshCache( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCacheText_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)char *pString;	:表示文字列格納バッファ
 *						(i)long lMaxCount;	:バッファサイズ
 *
 *	<return>		:	FALSE:	取得失敗
 *						TRUE:	取得成功
 *
 *	<description>	:	表示文字列をpStringに格納する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCacheText_GetString( void * pSelf, GTCHAR *pString, long lMaxCount )
{
	long lCount;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( pString == NULL ) return FALSE;
	if( lMaxCount<=0 ) return FALSE;
	if( ((GCacheText*)pSelf)->pString == NULL ) return FALSE;

	lCount = _gtslen( ((GCacheText*)pSelf)->pString );
	if( lCount + 1 > lMaxCount )
		memcpy( pString, ((GCacheText*)pSelf)->pString, lMaxCount*sizeof(GTCHAR) );
	else
		memcpy( pString, ((GCacheText*)pSelf)->pString, (lCount + 1)*sizeof(GTCHAR) );

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:キャプション文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション文字列のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GCacheText_SetStringID( void * pSelf, unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GCacheText*)pSelf)->usStringID == usID ){
		return FALSE;
	}
#endif

	if( usID<1 || usID>ulMaxStringResource )return FALSE;

	GCacheText_SetStringAndID( pSelf, GRCLoadString( usID ), usID);

	/* キャッシュ再構築処理 */
	GWGetVmt( GCacheText_VMT, pSelf)->RefreshCache( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCacheText_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャプション文字列リソースID
 *
 *	<description>	:	キャプション文字列のリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCacheText_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif

	return ((GCacheText*)pSelf)->usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GCacheText_SetCaptionColor( void * pSelf, GColor gcColor )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 文字色の設定 */
	((GCacheText*)pSelf)->gcColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCacheText_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	文字色
 *	
 *	<description>	:	文字色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NO_DRAW
 */
GColor GCacheText_GetCaptionColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NO_DRAW;
	}
#endif

	return ((GCacheText*)pSelf)->gcColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ方式設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usMode;	:キャッシュ方式
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャッシュ方式を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GCacheText_SetCacheMode( void * pSelf, unsigned short usMode )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GCacheText*)pSelf)->usCacheType == usMode ){
		return TRUE;
	}
#endif

	if( usMode<GCACHETEXT_MODE_NONE || GCACHETEXT_MODE_ALL<usMode ){
		return FALSE;
	}

	/* キャッシュ方式設定 */
	((GCacheText*)pSelf)->usCacheType = usMode;
	((GCacheText*)pSelf)->gcCacheMng.usCacheType = ((GCacheText*)pSelf)->usCacheType;

	/* キャッシュモード判定 */
	if( usMode == GCACHETEXT_MODE_NONE ) {
		/* キャッシュ無し */
		((GCacheText*)pSelf)->usCacheStatus = FALSE;
	} else {
		/* キャッシュ再構築処理 */
		GWGetVmt( GCacheText_VMT, pSelf)->RefreshCache( pSelf );
	}

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GCacheText_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ方式取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャッシュ方式
 *
 *	<description>	:	キャッシュ方式を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCacheText_GetCacheMode( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif

	return ((GCacheText*)pSelf)->usCacheType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ確保状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャッシュ確保状態
 *
 *	<description>	:	キャッシュ確保状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GCacheText_GetCacheStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif

	return ((GCacheText*)pSelf)->usCacheStatus;
}

/*
 *	<histroy>		:  1.00          関数GCacheText_RefreshCache作成		
 *
 *	<summary>		:	キャッシュ再構築
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャッシュ方式
 *
 *	<description>	:	キャッシュ方式を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GCacheText_RefreshCache( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif
	/* キャッシュありの場合は、再構築を行う */
	if( ((GCacheText*)pSelf)->usCacheType != GCACHETEXT_MODE_NONE ) {
		((GCacheText*)pSelf)->usIsRefreshCache = TRUE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ領域生成
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)HGFONT hFont;	:フォントハンドラ
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GBasicControlのユーザ処理では、親クラスの
 *						処理としてGM_CB_ONUSERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCacheText_CreateFontCacheManager( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	/* 初期化 */
	((GCacheText*)pSelf)->gcCacheMng.pCache = NULL;
	((GCacheText*)pSelf)->gcCacheMng.pFontCacheList = NULL;
	((GCacheText*)pSelf)->gcCacheMng.nHeight = GWGetVmt( GCacheText_VMT,pSelf)->GetHeight( pSelf );
	((GCacheText*)pSelf)->gcCacheMng.usCacheType = ((GCacheText*)pSelf)->usCacheType;

	((GCacheText*)pSelf)->gcCacheMng.nCacheCharNum = 0;
	((GCacheText*)pSelf)->gcCacheMng.nOffsetWidth = 0;
	((GCacheText*)pSelf)->gcCacheMng.nStartList = 0;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ領域生成
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GBasicControlのユーザ処理では、親クラスの
 *						処理としてGM_CB_ONUSERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCacheText_CreateFontCache( void *pSelf, GSimpleFont *pgsFont, char** pCache , short nWidth)
{
	unsigned short usCacheWidth;
	unsigned short usCacheSize;
	short nBpp = 2;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	usCacheWidth = (unsigned short )( nWidth + 2*( pgsFont->gptXScale) );
	usCacheSize = (unsigned short)( (( (usCacheWidth * nBpp) + 7 )/8) * pgsFont->gptYScale);
	*pCache = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, usCacheSize * sizeof(char) );
	memset( *pCache ,0 , usCacheSize * sizeof(char));
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列のはみ出し確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	はみ出し状態
 *							FALSE:はみ出してない
 *							TRUE:はみ出している
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						コントロールのキャプション表示領域からはみ出して
 *						いるかどうかの確認関数
 */
short GCacheText_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GCacheText*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GCacheText_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	gptSize = GDGetStringSize( hDraw, ((GCacheText*)pSelf)->pString  );
	if( grClient.nXmax - grClient.nXmin + 1 < gptSize.nX ){
		nRet = TRUE;
	}
	if( grClient.nYmax - grClient.nYmin + 1 < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールの終了状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクロール終了状態
 *							FALSE:スクロール中
 *							TRUE:スクロール終了
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						スクロール途中かの確認関数。
 */
short GCacheText_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GCacheText*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GCacheText_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	nStringWidth = GDGetStringWidth( hDraw, ((GCacheText*)pSelf)->pString  );
	nAreaWidth = (short)(grClient.nXmax - grClient.nXmin + 1);

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
			((GCacheText*)pSelf)->usIsScrollFinished = TRUE;
			((GControl*)pSelf)->gcsScroll.lScrollPosition = 0;
		}
	} else {
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nStringWidth ){
			nRet = TRUE;
			((GCacheText*)pSelf)->usIsScrollFinished = TRUE;
			((GControl*)pSelf)->gcsScroll.lScrollPosition = 0;
		}
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)unsigned short usMessage;	:コールバックイベント種類
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトを管理する親クラスに対し、オブジェクトID
 *						に対して準備してあるコールバック処理を実施する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
long GCacheText_CallBackMessage( void * pSelf, unsigned short usMessage, long lLParam, long lUParam )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif

	return GWGetGControlVMT()->CallBackMessage( pSelf, usMessage, lLParam, lUParam );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCacheText_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* キャッシュ管理情報のメモリ解放 */
	GDReleaseCacheString( &((GCacheText*)pSelf)->gcCacheMng );

	/* 文字列バッファのメモリ解放 */
	if( ((GCacheText*)pSelf)->pString != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GCacheText*)pSelf)->pString );
		((GCacheText*)pSelf)->pString = NULL;
	}

	/* 標準の解放処理実行 */
	GWGetGControlVMT()->Delete( pSelf );
}

/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/08/09)
 *
 *	<summary>		:	文字列・文字列リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GTCHAR *pString;	:設定文字列
 *						(i)unsigned short usID;	:設定文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	文字列と文字列リソースIDを設定する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned short GCacheText_SetStringAndID( void *pSelf, GTCHAR *pString, unsigned short usID )
{
	unsigned short usCount;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	usCount = (unsigned short)min( _gtslen( pString ), ((GCacheText*)pSelf)->ulLimitLength );
	memset( ((GCacheText*)pSelf)->pString, 0, (usCount + 1)*sizeof(GTCHAR) );
	memcpy( ((GCacheText*)pSelf)->pString, pString, usCount*sizeof(GTCHAR) );
	
	((GCacheText*)pSelf)->usStringID=usID;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GCacheText_SetPrevScrollControl( void *pSelf, GControl *pvPrev )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.pvPrev = (void*)pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GControl* GCacheText_GetPrevScrollControl( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pvNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GCacheText_SetNextScrollControl( void *pSelf, GControl *pvNext )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.pvNext = (void*)pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直後のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GControl* GCacheText_GetNextScrollControl( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を開始する。
 *						なお、あらかじめスクロール動作を
 *						GCSCROLL_SCROLL_ENABLEかGCSCROLL_SCROLL_OUTOFBOUNDS
 *						に設定しておく必要がある。
 */
void GCacheText_StartCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollStatus( pSelf, GCSCROLL_STATUS_PLAY );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->AddScrollControl( pPanel, pSelf );
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollPosition( pSelf, 0 );
	GEGetSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev );
	GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を停止する。
 */
void GCacheText_StopCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollStatus( pSelf, GCSCROLL_STATUS_STOP );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_STOP;
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollPosition( pSelf, 0 );
	GWGetVmt( GPanel_VMT, pPanel )->RemoveScrollControl( pPanel, pSelf );
	GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE );
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止する。
 */
void GCacheText_PauseCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollStatus( pSelf,GCSCROLL_STATUS_PAUSE );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->RemoveScrollControl( pPanel, pSelf );
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止の解除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止を解除する。
 */
void GCacheText_RestartCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GCacheText_VMT, pSelf )->SetCaptionScrollStatus( pSelf,GCSCROLL_STATUS_PLAY );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->AddScrollControl( pPanel, pSelf );
	GEGetSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:スクロール動作状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作状態を設定する。
 */
void GCacheText_SetCaptionScrollStatus( void *pSelf, unsigned char ucStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.ucStatus = ucStatus;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作状態
 *
 *	<description>	:	オブジェクトのスクロール動作状態を取得する。
 */
unsigned char GCacheText_GetCaptionScrollStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:遅延時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を設定する。
 */
void GCacheText_SetCaptionScrollDelayTime( void *pSelf, unsigned long ulTime )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.gcspProperty.ulDelayTime = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	遅延時間
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を取得する。
 */
unsigned long GCacheText_GetCaptionScrollDelayTime( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.gcspProperty.ulDelayTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:間隔時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を設定する。
 */
void GCacheText_SetCaptionScrollRefreshTime( void *pSelf, unsigned long ulTime )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	間隔時間
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を取得する。
 */
unsigned long GCacheText_GetCaptionScrollRefreshTime( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の設定
 *
 *	<parameter>		:	unsigned short usMovementValue;	:移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール移動量を設定する。
 */
void GCacheText_SetCaptionScrollMovementValue( void *pSelf, unsigned short usMovementValue )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.gcspProperty.usMovementValue = usMovementValue;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	移動量
 *
 *	<description>	:	オブジェクトのスクロール移動量を取得する。
 */
unsigned short  GCacheText_GetCaptionScrollMovementValue( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.gcspProperty.usMovementValue;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の設定
 *
 *	<parameter>		:	(i)unsigned char ucStartPosition;	:開始位置の設定
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始位置を設定する。
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 */
void GCacheText_SetCaptionScrollStartPosition( void *pSelf, unsigned char ucStartPosition )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition = ucStartPosition;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	開始位置
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<description>	:	オブジェクトのスクロール開始位置を取得する。
 */
unsigned char GCacheText_GetCaptionScrollStartPosition( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の設定
 *
 *	<parameter>		:	(i)unsigned short usMovementValue;	:全体移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を設定する。
 */
void GCacheText_SetCaptionScrollPosition( void *pSelf, long lPosition )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.lScrollPosition = lPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	全体移動量
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を取得する。
 */
long GCacheText_GetCaptionScrollPosition( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return ((GControl*)pSelf)->gcsScroll.lScrollPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール更新処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール更新処理を行う。
 */
void GCacheText_UpdateScroll( void *pSelf )
{
	GSystemTime stNow;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	
	GEGetSystemTime( &stNow );

	if( GCSCROLL_STATUS_PLAY != GWGetVmt( GCacheText_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) ){
		return;
	}

	switch( ((GControl*)pSelf)->gcsScroll.ucAction ){
		case GCSCROLL_ACTION_STOP:
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ulDelayTime != 0 )
			{
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_WAIT;
			}
			else
			{
				if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
						if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							GWGetVmt( GCacheText_VMT, pSelf)->StopCaptionScroll( pSelf );
						}else{
							((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			break;
		case GCSCROLL_ACTION_WAIT:
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ulDelayTime <= (unsigned)GECompareSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev, &stNow ) )
			{
				if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
						if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							GWGetVmt( GCacheText_VMT, pSelf)->StopCaptionScroll( pSelf );
						}else{
							((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				((GControl*)pSelf)->gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_BEFORE:
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
					GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
					if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
						GWGetVmt( GCacheText_VMT, pSelf)->StopCaptionScroll( pSelf );
					}
					break;
				}
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				((GControl*)pSelf)->gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_SCROLL:
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
					((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_END;
					break;
				}
			}
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval != 0 && ((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval <= (unsigned)GECompareSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev, &stNow ) )
			{
				((GControl*)pSelf)->gcsScroll.lScrollPosition += ((GControl*)pSelf)->gcsScroll.gcspProperty.usMovementValue;
				((GControl*)pSelf)->gcsScroll.stPrev = stNow;
				GWGetVmt( GControl_VMT, pSelf)->AddRefreshRect(  pSelf, NULL, TRUE );
				if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionScrollFinish( pSelf) ==TRUE ){
					((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_END;
				}
			}
			break;
		case GCSCROLL_ACTION_END:
			GWGetVmt( GControl_VMT, pSelf)->CallBackMessage(  pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
				GWGetVmt( GCacheText_VMT, pSelf)->StopCaptionScroll( pSelf );
			}else{
				if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( GWGetVmt( GCacheText_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						break;
					}
				}
				GWGetVmt( GCacheText_VMT, pSelf)->SetCaptionScrollPosition(  pSelf, 0 );
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			((GControl*)pSelf)->gcsScroll.stPrev = stNow;
			GWGetVmt( GControl_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
			break;
	}	
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	(i)unsigned char ucEnable;	:スクロール動作の設定
 *										GCSCROLL_SCROLL_DISABLE:動作しない
 *										GCSCROLL_SCROLL_ENABLE:動作する
 *										GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を設定する。
 */
void GCacheText_SetCaptionScrollEnable( void *pSelf, unsigned char ucEnable )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return ;
	}
#endif
	((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll = ucEnable;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作
 *						GCSCROLL_SCROLL_DISABLE:動作しない
 *						GCSCROLL_SCROLL_ENABLE:動作する
 *						GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<description>	:	オブジェクトのスクロール動作を取得する。
 */
unsigned char GCacheText_GetCaptionScrollEnable( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	return  ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll;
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
 *						GControlのタイマ処理では、親クラスの
 *						処理を実施後GM_CB_ONTIMERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCacheText_Timer(  void * pSelf, unsigned short usTimerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			GWGetVmt( GCacheText_VMT,pSelf )->UpdateScroll( pSelf );
			break;
	}

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONTIMER, usTimerID, 0);
}
