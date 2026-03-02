#include <stdlib.h>
#include <string.h>
#include "gtchar.h"
#include "glist.h"
#include <gscreen.h>
#include <gprivate.h>

#define NS_ORIGINAL				1

#ifdef NS_ORIGINAL
	#define LIST_HEIGHT_OFFSET			4
#endif

static long OnScroll( void * pSelf, unsigned short usMessage, long lLParam , long lUParam );

/*
 *	<summary>		:	GList用関数テーブル
 *
 *	<description>	:	GListおよびその親クラスで定義している関数
 *						テーブル構造体である。GListおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GList_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GList_MessageProcedure,
	GList_CallBackMessageProcedure,
	GList_GetType,
	GList_GetID,
	GList_GetXPosition,
	GList_GetYPosition,
	GList_GetPosition,
	GList_GetWidth,
	GList_GetHeight,
	GList_GetSize,
	GList_SetBounds,
	GList_GetBounds,
	GList_CalcClientRect,
	GList_GetClientRect,
	GList_ClientToScreen,
	GList_GetStyle,
	GList_SetVisibleStatus,
	GList_GetVisibleStatus,
	GList_SetEnableStatus,
	GList_GetEnableStatus,
	GList_SetConsumableStatus,
	GList_GetConsumableStatus,
	GList_SetCaptionStatus,
	GList_GetCaptionStatus,
	GList_SetFocusStatus,
	GList_GetFocusStatus,
	GList_SetStyleStatus,
	GList_GetStyleStatus,
	GList_SetParent,
	GList_GetParent,
	GList_SetFocusInformation,
	GList_GetFocusInformation,
	GList_Create,
	GList_Delete,
	GList_ImportProperty,
	GList_ExportProperty,
	GList_Paint,
	GList_OnDraw,
	GList_OnNcDraw,
	GList_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GList_MouseMove,
	GList_OnMouseMove,
	GList_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GList_LButtonPress,
	GList_OnLButtonPress,
	GList_OnNcLButtonPress,
	GList_LButtonRelease,
	GList_OnLButtonRelease,
	GList_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GList_RButtonPress,
	GList_OnRButtonPress,
	GList_OnNcRButtonPress,
	GList_RButtonRelease,
	GList_OnRButtonRelease,
	GList_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GList_KeyPress,
	GList_KeyRelease,
	GList_SetFocus,
	GList_KillFocus,
	GList_Timer,
	GList_User,
	GList_Char,
	GList_Close,
	GList_DeleteChild,
	GList_SetMemorySpace,
	GList_GetMemorySpace,
	GList_SetDrawForceStatus,
	GList_GetDrawForceStatus,
	GList_SetRedrawStatus,
	GList_GetRedrawStatus,
	GList_ClearDrawStatus,
	GList_AddDirtyRect,
	GList_SetPrevTimerObject,
	GList_GetPrevTimerObject,
	GList_SetNextTimerObject,
	GList_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GList_AddDirtyRectLayer,
	GList_SetDrawForceStatusLayer,
	GList_GetDrawForceStatusLayer,
	GList_SetRedrawStatusLayer,
	GList_GetRedrawStatusLayer,
	GList_SetLayerID,
	GList_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GList_HoldImageData,
	GList_GetImageData,
	GList_CleanImageData,
	GList_Active,
	GList_OnActive,
	GList_SetActiveStatus,
	GList_GetActiveStatus,

	GList_OnCreate,
	GList_PreDelete,
	GList_PreKeyPress,
	GList_PreKeyRelease,
	GList_OnUser,
	GList_PrePress,
	GList_PreRelease,
	GList_PrePaint,
	GList_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GList_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GList_OnUpdateDB,	/* GUIデータベース対応 */
	GList_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GList_CallBackMessage,
	GList_SetPrevBlinkControl,
	GList_GetPrevBlinkControl,
	GList_SetNextBlinkControl,
	GList_GetNextBlinkControl,
	GList_SetBlinkStatus,
	GList_GetBlinkStatus,
	GList_SetBlinkEnableStatus,
	GList_GetBlinkEnableStatus,
	GList_StartCaptionBlink,
	GList_StopCaptionBlink,
	GList_SetBlinkType,
	GList_GetBlinkType,
	GList_SetPrevScrollControl,
	GList_GetPrevScrollControl,
	GList_SetNextScrollControl,
	GList_GetNextScrollControl,
	GList_StartCaptionScroll,
	GList_StopCaptionScroll,
	GList_PauseCaptionScroll,
	GList_RestartCaptionScroll,
	GList_SetCaptionScrollStatus,
	GList_GetCaptionScrollStatus,
	GList_IsCaptionOutOfBounds,
	GList_SetCaptionScrollDelayTime,
	GList_GetCaptionScrollDelayTime,
	GList_SetCaptionScrollRefreshTime,
	GList_GetCaptionScrollRefreshTime,
	GList_SetCaptionScrollMovementValue,
	GList_GetCaptionScrollMovementValue,
	GList_SetCaptionScrollStartPosition,
	GList_GetCaptionScrollStartPosition,
	GList_SetCaptionScrollPosition,
	GList_GetCaptionScrollPosition,
	GList_IsCaptionScrollFinish,
	GList_SetCaptionScrollEnable,
	GList_GetCaptionScrollEnable,
	GList_UpdateScroll,
	GList_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GList_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GListメソッド */
#ifndef __GDELETE_PROP_BORDER__
	GList_SetBorderID,
	GList_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GList_SetNormalColor,
	GList_GetNormalColor,
#ifndef __GDELETE_PROP_FOCUS__
	GList_SetFocusColor,
	GList_GetFocusColor,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GList_SetDisableColor,
	GList_GetDisableColor,
#endif/* __GDELETE_PROP_ENABLE__ */
	GList_SetScrollBarColor,
	GList_GetScrollBarColor,
	GList_SetScrollButtonColor,
	GList_GetScrollButtonColor,
	GList_SetScrollBarWidth,
	GList_GetScrollBarWidth,
	GList_SetSelectBarColor,
	GList_GetSelectBarColor,
	GList_SetFontID,
	GList_GetFontID,
	GList_SetCaption,
	GList_GetCaption,
	GList_CheckBorder,
	GList_CheckStyle,
	GList_AddString,
	GList_InsertString,
	GList_RemoveString,
	GList_GetString,
	GList_RemoveAllStrings,
	GList_SetCurrentSelect,
	GList_GetCurrentSelect,
	GList_GetScrollBarRect,
	GList_GetListStringRect,
	GList_DrawScrollBar,
	GList_DrawSelectBar,
	GList_DrawListString,
	GList_GetListStringLine,
	GList_GetDispLines,
	GList_SetMaxListLines,
	GList_GetMaxListLines,
	GList_SetVisibleScrollBarStatus,
	GList_GetVisibleScrollBarStatus,
	GList_SetEnableScrollBarStatus,
	GList_GetEnableScrollBarStatus,
	GList_GetScrollBar,
	GList_SetTopLine,
	GList_GetTopLine,
	GList_GetLineCount,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GList関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GListオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GList_VMT *GWGetGListVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GListオブジェクトのメモリを確保し、初期化を実施する。
 */
GList* GWNewGList( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GList *pNewObject;

/* 	pNewObject = (GList*)malloc(sizeof(GList)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GList*)GMMemoryAlloc( ucType, ucPlane, sizeof(GList));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GList) );

	GWInitGList( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GList* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GListオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGList( GList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGControl( (GControl*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GLIST;

#ifndef __GDELETE_PROP_BORDER__
	pSelf->usBorderID	= 0;
#endif/* __GDELETE_PROP_BORDER__ */
	pSelf->usFontID		= 0;
	pSelf->gcNormalColor = 0;
#ifndef __GDELETE_PROP_FOCUS__
	pSelf->gcFocusColor = 0;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pSelf->gcDisableColor = 0;
#endif/* __GDELETE_PROP_ENABLE__ */
	pSelf->ucScrollBarWidth = 0;
	pSelf->gcSelectBarColor = 0;
	pSelf->usMaxListLines = 0;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	pSelf->gcSelectStringColor = 0;			/* 選択行文字色		*/
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	
	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));

	pSelf->lSelect = -1;
	pSelf->ucSelectPart = GLIST_PART_NOTHING;
	InitGStringList( &pSelf->lstString );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWInitGScrollBarEx( &pSelf->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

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
 *						GListでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GList )
GInheritMP( GControl )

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
 *						GListではスクロールバーからのGM_CB_ONSCROLLに
 *						対応している。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GList )
	GDefCBMsg( GList, GM_CB_ONSCROLL, 1, OnScroll )
GEndClassCBMP()

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetBorderID( void * pSelf, unsigned short usID )
{
	GRect grClient;
	GRect grScroll;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GList*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GList*)pSelf)->usBorderID = usID;

	/* スクロールバーの領域算出	*/
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );	
	GWGetVmt( GList_VMT, pSelf)->GetScrollBarRect( pSelf, &grClient, &grScroll );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetBounds( &((GList*)pSelf)->sbScrollEx, &grScroll );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GList_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GList*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GList*)pSelf)->usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GList_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCaption *pCaption;	
 *										:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GList*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GList*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GList*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GList*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GList*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GList*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GList*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GList*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GList*)pSelf)->gcCaption = *pCaption;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCaption *GList_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GList*)pSelf)->gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	通常時背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:通常時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	通常時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetNormalColor( void * pSelf, GColor gcColor )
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
	if( ((GList*)pSelf)->gcNormalColor == gcColor ){
		return;
	}
#endif

	((GList*)pSelf)->gcNormalColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	通常時背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	通常時背景色の色コード
 *
 *	<description>	:	通常時背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetNormalColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->gcNormalColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:フォーカス時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetFocusColor( void * pSelf, GColor gcColor )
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
	if( ((GList*)pSelf)->gcFocusColor == gcColor ){
		return;
	}
#endif

	((GList*)pSelf)->gcFocusColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	フォーカス時背景色の色コード
 *
 *	<description>	:	フォーカス時の背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetFocusColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->gcFocusColor;
}
#endif/* __GDELETE_PROP_FOCUS__ */

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:無効時背景色設定の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	無効時背景色設定を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetDisableColor( void * pSelf, GColor gcColor )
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
	if( ((GList*)pSelf)->gcDisableColor == gcColor ){
		return;
	}
#endif

	((GList*)pSelf)->gcDisableColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	無効時背景色の色コード
 *
 *	<description>	:	無効時背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetDisableColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->gcDisableColor;
}
#endif/* __GDELETE_PROP_ENABLE__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:スクロールバー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetScrollBarColor( void * pSelf, GColor gcColor )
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
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollBarColor( &((GList*)pSelf)->sbScrollEx ) == gcColor ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		return;
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollBarColor( &((GList*)pSelf)->sbScrollEx, gcColor );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールバー色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetScrollBarColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return 	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollBarColor( &((GList*)pSelf)->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:スクロールボタン色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールボタン色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetScrollButtonColor( void * pSelf, GColor gcColor )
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
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollButtonColor( &((GList*)pSelf)->sbScrollEx ) == gcColor ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		return;
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollButtonColor( &((GList*)pSelf)->sbScrollEx, gcColor );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールボタン色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetScrollButtonColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return  	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollButtonColor( &((GList*)pSelf)->sbScrollEx );;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの幅設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucScrollBarWidth;	:スクロールバーの幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの幅を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetScrollBarWidth( void * pSelf, unsigned char ucScrollBarWidth )
{
	GRect grClient;
	GRect grScroll;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GList*)pSelf)->ucScrollBarWidth == ucScrollBarWidth ){
		return;
	}
#endif

	((GList*)pSelf)->ucScrollBarWidth = ucScrollBarWidth;

	/* スクロールバーの領域算出	*/
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );	
	GWGetVmt( GList_VMT, pSelf)->GetScrollBarRect( pSelf, &grClient, &grScroll );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetBounds( &((GList*)pSelf)->sbScrollEx, &grScroll );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの幅取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクロールバーの幅
 *
 *	<description>	:	スクロールバーの幅を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GList_GetScrollBarWidth( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->ucScrollBarWidth;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択バー色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:選択バー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択バー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetSelectBarColor( void * pSelf, GColor gcColor )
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
	if( ((GList*)pSelf)->gcSelectBarColor == gcColor ){
		return;
	}
#endif

	((GList*)pSelf)->gcSelectBarColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択バー色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	選択バーの色コード
 *
 *	<description>	:	選択バー色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_GetSelectBarColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->gcSelectBarColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト最大行数設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						unsigned short usMaxListLines;	:最大行数　0～32767
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストコントロールの最大行数を設定する。
 *						設定可能範囲は0～32767である。
 *						設定した最大表示行数が現在登録してあるリスト
 *						行数以下の場合は、オーバーするリスト文字列を削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetMaxListLines( void *pSelf, unsigned short usMaxListLines )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 32767以下になるよう設定 */
	usMaxListLines = (short)min( usMaxListLines, 32767 );

	/* 最大表示行数が現在のリスト行数以下か */
	if( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) > usMaxListLines ){
		/* オーバーするリストは削除する */
		
	}

	((GList*)pSelf)->usMaxListLines = usMaxListLines;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト最大行数取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	リスト最大行数
 *
 *	<description>	:	リストコントロールの最大行数を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GList_GetMaxListLines( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->usMaxListLines;
}

/*
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GListProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGListオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGListProperty*にキャストしている。
 *						引数にはGListProperty*をGBaseWindowProperty*に変更して
 *						渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'06.10.04	原		複数座標の際にスクロールバーの座標
 *										の算出が行われていなかった不具合を
 *										対策
 */
short GList_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GRect grClient;
	GRect grScroll;

#if		(_USE_MULTI_COORDINATE_ != 0)
	int		i;
	short	nActive;
	static GBound	sbBound[MAX_NUM_COORDINATE];
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/

	GListProperty *pProperty;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GScrollBarExProperty sbpProperty=
	{/* GScrollBarExProperty */
		{/* GScrollBarProperty */
			{/* GControlProperty */
				{/* GBaseWindowProperty */
					GSCROLLBAREX,						/* オブジェクトの種類 		*/
					1,									/* オブジェクトのID			*/
#if		(_USE_MULTI_COORDINATE_ == 0)
					0,									/* X座標 					*/
					0,									/* Y座標 					*/
					0,									/* 幅 						*/
					0,									/* 高さ 					*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
					sbBound,							/* 表示位置・サイズ(複数座標)*/
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
					GW_STYLE_VISIBLE|GW_STYLE_ENABLE,	/* オブジェクトの形状		*/
					NULL								/* フォーカスオブジェクト	*/
				},
	}, 
#ifndef __GDELETE_PROP_BORDER__
			0,											/* 立体枠リソースID			*/
#endif/* __GDELETE_PROP_BORDER__ */
			0,											/* スクロールボタン色		*/
			0,											/* スクロールバー色			*/
			0,											/* 最小値					*/
			0,											/* 最大値					*/
		},
		GSBAR_VERTICAL,									/* スクロールバーの方向		*/
#ifndef __GDELETE_PROP_DESIGN__
		GSBAR_DISP_NORMAL,								/* 表示タイプ				*/
#endif/*  __GDELETE_PROP_DESIGN__ */
		0,												/* ボタン矢印色				*/
#ifndef __GDELETE_PROP_DESIGN__
		0,												/* ボタン１ON時意匠ID		*/
		0,												/* ボタン１OFF時意匠ID		*/
		0,												/* ボタン２ON時意匠ID		*/
		0,												/* ボタン２OFF時意匠ID		*/
#endif/*  __GDELETE_PROP_DESIGN__ */
		0,												/* 背景色					*/
		0,												/* 1ページサイズ			*/
		NO_DRAW_COLOR,										/* 外周線の色				*/
};
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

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

	if( GWGetGControlVMT()->ImportProperty( (GControl*)pSelf, pImport ) == FALSE )
		return FALSE;

	pProperty = (GListProperty*)pImport;

	((GList*)pSelf)->gcCaption = pProperty->gcCaption;

	((GList*)pSelf)->usFontID = pProperty->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	((GList*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	((GList*)pSelf)->gcNormalColor = pProperty->gcNormalColor;			/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	((GList*)pSelf)->gcFocusColor = pProperty->gcFocusColor;				/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	((GList*)pSelf)->gcDisableColor = pProperty->gcDisableColor;			/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	((GList*)pSelf)->ucScrollBarWidth = pProperty->ucScrollBarWidth;			/* スクロールバーの幅		*/

	((GList*)pSelf)->gcScrollBarColor = pProperty->gcScrollBarColor;				/* スクロールバーの色		*/
	((GList*)pSelf)->gcScrollButtonColor = pProperty->gcScrollButtonColor;				/* スクロールボタンの色		*/
	
	((GList*)pSelf)->gcSelectBarColor = pProperty->gcSelectBarColor;				/* 選択バーの色				*/
	((GList*)pSelf)->usMaxListLines = pProperty->usMaxListLines;			/* 最大行数					*/

	memcpy( &((GList*)pSelf)->gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	((GList*)pSelf)->gcSelectStringColor = pProperty->gcCaption.gcColor;		/* 選択行文字色					*/
																				/*	(初期値は未選択行と一緒)	*/
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* スクロールバーの生成 */
#if		(_USE_MULTI_COORDINATE_ == 0)
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf)->GetScrollBarRect( pSelf, &grClient, &grScroll );

	((GBaseWindowProperty*)&sbpProperty)->nX = grScroll.nXmin;
	((GBaseWindowProperty*)&sbpProperty)->nY = grScroll.nYmin;
	((GBaseWindowProperty*)&sbpProperty)->nWidth = (short)(grScroll.nXmax - grScroll.nXmin + 1);
	((GBaseWindowProperty*)&sbpProperty)->nHeight = (short)(grScroll.nYmax - grScroll.nYmin + 1);
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	/* 現在選択されている座標系をスクリーンから取得	*/
	nActive = GWGetVmt(GScreen_VMT, GWGetScreen())->GetActiveCoordinate(GWGetScreen());

	for(i = (GWGetVmt(GScreen_VMT, GWGetScreen())->GetNumCoordinate(GWGetScreen()) - 1); i >= 0; i--) {
		/* スクロールバーの表示位置算出のために一旦座標系を変更	*/
		GWGetVmt(GList_VMT, pSelf)->SetActiveCoordinate(pSelf, (short)i);

		/*				*/
		GWGetVmt(GList_VMT, pSelf)->GetClientRect(pSelf, &grClient);
		GWGetVmt(GList_VMT, pSelf)->GetScrollBarRect(pSelf, &grClient, &grScroll);

		/*				*/
		sbBound[i].nX      = grScroll.nXmin;
		sbBound[i].nY      = grScroll.nYmin;
		sbBound[i].nWidth  = (short)(grScroll.nXmax - grScroll.nXmin + 1);
		sbBound[i].nHeight = (short)(grScroll.nYmax - grScroll.nYmin + 1);
	}
	/* 座標系を元に戻す					*/
	GWGetVmt(GList_VMT, pSelf)->SetActiveCoordinate(pSelf, nActive);
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/

#ifndef	_DISABLE_GLAYER_
	((GBaseWindowProperty*)&sbpProperty)->usLayerID = pImport->usLayerID;
#endif /* _DISABLE_GLAYER_ */

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
#ifndef __GDELETE_PROP_BORDER__
	((GScrollBarProperty*)&sbpProperty)->usBorderID = ((GList*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	
	((GScrollBarProperty*)&sbpProperty)->gcScrollButtonColor = ((GList*)pSelf)->gcScrollButtonColor;
	((GScrollBarProperty*)&sbpProperty)->gcScrollBarColor = ((GList*)pSelf)->gcScrollBarColor;
	
	((GScrollBarProperty*)&sbpProperty)->lMin = 0;
	((GScrollBarProperty*)&sbpProperty)->lMax = 0;
	
	sbpProperty.gcBackColor = ((GList*)pSelf)->gcScrollBarColor;
	sbpProperty.gcScrollArrowColor = pProperty->gcScrollArrowColor;
	
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->ImportProperty( &((GList*)pSelf)->sbScrollEx, (const GBaseWindowProperty*)&sbpProperty ) == FALSE ){
		return FALSE;
	}
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->Create( &((GList*)pSelf)->sbScrollEx, (GBaseWindow*)pSelf ) == FALSE ){
		return FALSE;
	}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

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
 *											 GListProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCListオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGListProperty*にキャストしている。
 *						引数にはGListProperty*をGBaseWindowProperty*に変更して
 *						渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GListProperty *pProperty;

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
	GWGetGControlVMT()->ExportProperty( (GControl*)pSelf, pExport );

	/* GListPropertyにキャスト */
	pProperty = (GListProperty*)pExport;

	pProperty->usFontID = ((GList*)pSelf)->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GList*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	pProperty->gcNormalColor = ((GList*)pSelf)->gcNormalColor;			/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->gcFocusColor = ((GList*)pSelf)->gcFocusColor;				/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableColor = ((GList*)pSelf)->gcDisableColor;			/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	pProperty->gcScrollBarColor = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollBarColor( &((GList*)pSelf)->sbScrollEx);				/* スクロールバーの色		*/
	pProperty->gcScrollButtonColor = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollButtonColor( &((GList*)pSelf)->sbScrollEx);				/* スクロールボタンの色		*/
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	pProperty->ucScrollBarWidth = ((GList*)pSelf)->ucScrollBarWidth;			/* スクロールバーの幅		*/
	pProperty->gcSelectBarColor = ((GList*)pSelf)->gcSelectBarColor;				/* 選択バーの色				*/
	pProperty->usMaxListLines = ((GList*)pSelf)->usMaxListLines;			/* 最大行数					*/
	memcpy( &pProperty->gcCaption, &((GList*)pSelf)->gcCaption, sizeof(GCaption) );
												/* キャプション情報 	*/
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
 *						リストに登録している文字列を削除する。
 *						スクロールバーの削除処理を呼び出す。
 */
void GList_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* スクロールバーの削除処理を呼び出す */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->Delete( &((GList*)pSelf)->sbScrollEx );

	GWGetVmt( GList_VMT, pSelf)->RemoveAllStrings( pSelf );
	GWGetGControlVMT()->Delete( pSelf );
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
 *	<description>	:	GListオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_DrawControl(  void * pSelf, GWDC *pDC )
{
	GRect grClient;
	GRect grInside;
	short fBorder;
	GColor gcStyle;
	HGFONT hFont;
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
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 状態確認 */
	fBorder = GWGetVmt( GList_VMT, pSelf)->CheckBorder( pSelf );
	gcStyle = GWGetVmt( GList_VMT, pSelf)->CheckStyle(  pSelf );

#ifndef __GDELETE_PROP_BORDER__
	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
							GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
							((GBaseWindow*)pSelf)->usLayerID,
							((GList*)pSelf)->usBorderID, fBorder );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
										1, 1, ((GList*)pSelf)->usBorderID, fBorder );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, gcStyle );
	GDDrawRect( hDraw, &grInside );

	/* スクロールバー表示 */
	GWGetVmt( GList_VMT, pSelf)->DrawScrollBar( pSelf, pDC );

	/* 選択行表示 */
	hFont = GDSetSimpleFontResource( hDraw, ((GList*)pSelf)->usFontID );
	GWGetVmt( GList_VMT, pSelf)->DrawSelectBar( pSelf, pDC, &grClient );

	/* リスト文字列表示	*/
	if( GWGetVmt( GList_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE ){
		GWGetVmt( GList_VMT, pSelf)->DrawListString( pSelf, pDC, &grClient );
	}

	/* フォント解放 */
	GFReleaseFont( hFont );

}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GListオブジェクトの枠状態を確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GList_CheckBorder( void * pSelf )
{
	short fBorder = FALSE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return fBorder;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態色確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの状態色
 *
 *	<description>	:	GListオブジェクトの状態色を確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GList_CheckStyle( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_ENABLE__
	if( GWGetVmt( GList_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE ) return ((GList*)pSelf)->gcDisableColor;
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_FOCUS__
	if( GWGetVmt( GList_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE ) return ((GList*)pSelf)->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
	return ((GList*)pSelf)->gcNormalColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)char *pszString;	:追加する文字列
 *
 *	<return>		:	-1:	追加失敗
 *						>=0: 追加行
 *
 *	<description>	:	リストの最後に文字列を追加する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 *						pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
/* short GList_AddString( void * pSelf, char *pszString ) */
short GList_AddString( void * pSelf, GTCHAR *pszString )
{
	long lLen;
	/* char *pszCopyString; */
	GTCHAR *pszCopyString;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pszString == NULL ) return -1;
	if( CountGStringList( &((GList*)pSelf)->lstString ) >= ((GList*)pSelf)->usMaxListLines ) return -1;

	lLen = _gtslen( pszString );
	pszCopyString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, (lLen+1) * sizeof(GTCHAR) );
	if( pszCopyString == NULL ) return -1;
	_gtscpy( pszCopyString, pszString );

	if( AddGStringList( &((GList*)pSelf)->lstString,pszCopyString  ) != TRUE )
	{
		/* 追加に失敗した場合は、追加用文字列を開放して処理を終わる */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, pszCopyString );
		return -1;
	}

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetRange( &((GList*)pSelf)->sbScrollEx, 0, max( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1, 0)  );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );

	return (short)(CountGStringList( &((GList*)pSelf)->lstString ) - 1);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の挿入
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nIndex;	:挿入する行番号(-1:最後に追加)
 *						(i)char *pszString;	:追加する文字列
 *
 *	<return>		:	-1:	追加失敗
 *						>=0: 追加行
 *
 *	<description>	:	リストの指定行に文字列を追加する。
 *						nIndexに追加する行番号を指定する。
 *						nIndexに-1を指定した場合はリストの最後に追加する。
 *						nIndexで指定した行が存在しない場合は追加失敗となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 *						pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
/* short GList_InsertString( void * pSelf, short nIndex, char *pszString ) */
short GList_InsertString( void * pSelf, short nIndex, GTCHAR *pszString )
{
	long lLen;
	/* char *pszCopyString; */
	GTCHAR *pszCopyString;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 文字列確認 */
	if( pszString == NULL ) return -1;
	/* リスト行数が最大行数以上か確認 */
	if( CountGStringList( &((GList*)pSelf)->lstString ) >= ((GList*)pSelf)->usMaxListLines ) return -1;

	/* -1の場合は一番最後に追加 */
	if( nIndex == -1 ){
		return GWGetVmt( GList_VMT, pSelf)->AddString( pSelf, pszString );
	}

	/* 文字列をコピー */
	/* lLen = strlen( pszString ); */
	lLen = _gtslen( pszString );
	/* pszCopyString = (char*)malloc( (lLen+1) * sizeof(char) ); */
	/* pszCopyString = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, (lLen+1) * sizeof(char) ); */
	pszCopyString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, (lLen+1) * sizeof(GTCHAR) );
	if( pszCopyString == NULL ) return -1;
	/* strcpy( pszCopyString, pszString ); */
	_gtscpy( pszCopyString, pszString );

	/* リストの指定位置に追加 */
/*  2005.02.03 挿入位置が異常だった場合のメモリーリーク不具合対応 >> */
	if( InsertGStringList( &((GList*)pSelf)->lstString, nIndex, pszCopyString ) != TRUE )
	{
		/* 挿入に失敗した場合は、追加用文字列を開放して処理を終わる */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, pszCopyString );
		return -1;
	}
/*  2005.02.03 挿入位置が異常だった場合のメモリーリーク不具合対応 << */

	/* スクロールバーのMAX更新 */
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetRange( &((GList*)pSelf)->sbScrollEx, 0, max( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1, 0)  );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );

	/* 挿入行を戻り値とする */
	return nIndex;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nIndex;	:削除する行番号
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<description>	:	リストの指定行の文字列を削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GList_RemoveString( void * pSelf, short nIndex )
{
	/* char *pszCopyString; */
	GTCHAR *pszCopyString;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GetAtGStringList( &((GList*)pSelf)->lstString, nIndex, &pszCopyString ) == FALSE ){
		return FALSE;
	}
/* 	free( pszCopyString ); */
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, pszCopyString );

	RemoveAtGStringList( &((GList*)pSelf)->lstString, nIndex );

	/* スクロールバーのMAX更新 */
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetRange( &((GList*)pSelf)->sbScrollEx, 0, max( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1, 0)  );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 選択行の更新 */
	if( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1 < GWGetVmt( GList_VMT, pSelf)->GetCurrentSelect( pSelf ) ){
		GWGetVmt( GList_VMT, pSelf)->SetCurrentSelect( pSelf, GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1 );
	}

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nIndex;	:取得する行番号
 *						(o)char* pszString;	:取得文字列を格納するバッファ
 *						(i)short nLength;	:バッファのサイズ　
 *
 *	<return>		:	FALSE:	取得失敗
 *						TRUE:	取得成功
 *
 *	<description>	:	リストの指定行の文字列を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
/* short GList_GetString( void * pSelf, short nIndex, char *pszString, short nLength ) */
short GList_GetString( void * pSelf, short nIndex, GTCHAR *pszString, short nLength )
{
	/* char *pszCopyString; */
	GTCHAR *pszCopyString;
	long lLen;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GetAtGStringList( &((GList*)pSelf)->lstString, nIndex, &pszCopyString ) == FALSE ){
		return FALSE;
	}

	/* lLen = strlen( pszCopyString ); */
	lLen = _gtslen( pszCopyString );
	if( lLen > nLength )
		/* memcpy( pszString, pszCopyString, nLength ); */
		memcpy( pszString, pszCopyString, nLength*sizeof(GTCHAR) );
	else
		/* strcpy( pszString, pszCopyString ); */
		_gtscpy( pszString, pszCopyString );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の全削除
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストの文字列をすべて削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_RemoveAllStrings( void * pSelf)
{
	long n = 0;
	long lCount;
	/* char *pszCopyString; */
	GTCHAR *pszCopyString;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	lCount = CountGStringList( &((GList*)pSelf)->lstString );
	for( n = 0; n < lCount; n++ ){
		if( GetAtGStringList( &((GList*)pSelf)->lstString, n, &pszCopyString ) == FALSE ) continue;
		if( pszCopyString != NULL ){
/* 			free( pszCopyString ); */
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, pszCopyString );
		}
	}
	ClearGStringList( &((GList*)pSelf)->lstString );

	/* スクロールバーのMAX更新 */
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetRange( &((GList*)pSelf)->sbScrollEx, 0, max( GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) - 1, 0)  );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 選択行なし */
	GWGetVmt( GList_VMT, pSelf)->SetCurrentSelect( pSelf, -1 );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択行設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lSelect;	:選択行設定
 *												-1:選択行無し
 *												>=0:選択行指定
 *
 *	<return>		:	FALSE:設定失敗(不正な設定)
 *						TRUE:設定成功
 *
 *	<description>	:	リストの選択行を設定する。
 *						-1を指定した場合は、選択行がないことになる。
 *						最大行数を設定した場合はFALSEを戻り値として返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GList_SetCurrentSelect(  void * pSelf, long lSelect )
{
	long lBeforeSelect;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 2005.02.04 GScrollBar→GScrollBarExに変更 */
/* 	if( lSelect > ((GList*)pSelf)->usMaxListLines ){ */
	if( lSelect >= GWGetVmt( GList_VMT, pSelf)->GetLineCount( pSelf ) ){
/* 2005.02.04 GScrollBar→GScrollBarExに変更 */
		return FALSE;
	}
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GList*)pSelf)->lSelect == lSelect ){
		return TRUE;
	}
#endif

	lBeforeSelect = ((GList*)pSelf)->lSelect;
	((GList*)pSelf)->lSelect = max( lSelect, -1 );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );

	if( lBeforeSelect != ((GList*)pSelf)->lSelect )
	{
		GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONSELECTCHANGE, ((GList*)pSelf)->lSelect, 0);
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択行取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	>=0:現在の選択行
 *						-1:選択行なし
 *
 *	<description>	:	リストの選択行を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
long GList_GetCurrentSelect(  void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GList*)pSelf)->lSelect;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト行数取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在のリスト行数
 *
 *	<description>	:	現在のリストの行数を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
short GList_GetLineCount( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (short)CountGStringList( &((GList*)pSelf)->lstString );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの矩形領域取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pBounds;	:オブジェクトの外周矩形
 *						(o)GRect *pBar;		:スクロールバーの矩形エリア
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストスクロールバーの矩形領域を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_GetScrollBarRect(  void * pSelf, GRect *pBounds, GRect *pBar )
{
	GRect grInside;
	short nLeft,nRight;
	/* 文字の読み3方向 */
	unsigned char ucDirection = 0;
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
#ifdef CHECK_PARAMETER
	if (pBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠を除いた矩形領域を取得 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorder( NULL, pBounds, &grInside, 
							GRCLoadBorder( 	GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
											((GBaseWindow*)pSelf)->usLayerID,
											((GList*)pSelf)->usBorderID), FALSE );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorder( NULL, pBounds, &grInside, GRCLoadBorder( 1, 1, ((GList*)pSelf)->usBorderID), FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = *pBounds;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 右端と左端を算出 */
	ucDirection = (unsigned char)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucDirection;
	if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
		nLeft = (short)(grInside.nXmax - ((GList*)pSelf)->ucScrollBarWidth+1);
		nRight = grInside.nXmax;
	}else{
		/*スクロールバーの位置 左寄せ */	
		nLeft = grInside.nXmin;
		nRight = (short)(grInside.nXmin + ((GList*)pSelf)->ucScrollBarWidth - 1);
	}

	/* 矩形設定 */
	GRSetRect(pBar, nLeft, grInside.nYmin, nRight, grInside.nYmax );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	リスト文字列の矩形領域取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pBounds;	:オブジェクトの外周矩形
 *						(o)GRect *pBar;		:リスト文字列の矩形エリア
 *
 *	<return>		:	なし
 *
 *	<description>	:	リスト文字列の矩形領域を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pListStringRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_GetListStringRect(  void * pSelf, GRect *pBounds, GRect *pListStringRect )
{
	GRect grInside;
	unsigned char ucDirection = 0;	/* 文字の読み3方向 */
	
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
#ifdef CHECK_PARAMETER
	if (pListStringRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorder( NULL, pBounds, &grInside, 
							GRCLoadBorder( 	GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
											((GBaseWindow*)pSelf)->usLayerID,
											((GList*)pSelf)->usBorderID), FALSE );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorder( NULL, pBounds, &grInside, GRCLoadBorder( 1, 1, ((GList*)pSelf)->usBorderID), FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = *pBounds;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 右端と左端を算出 */
	/* 文字の読み3方向 */
	/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetVisibleStatus( &((GList*)pSelf)->sbScrollEx ) == TRUE ){
		/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		ucDirection = (unsigned char)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucDirection;
		if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
			GRSetRect( pListStringRect, grInside.nXmin, grInside.nYmin, (short)(grInside.nXmax - ((GList*)pSelf)->ucScrollBarWidth), grInside.nYmax );
		}else{
			GRSetRect( pListStringRect, (short)(grInside.nXmin + ((GList*)pSelf)->ucScrollBarWidth), grInside.nYmin, grInside.nXmax, grInside.nYmax );
		}
	}else{
		GRSetRect( pListStringRect, grInside.nXmin, grInside.nYmin, grInside.nXmax, grInside.nYmax );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	スクロールバー描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;	:描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーを表示する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_DrawScrollBar(  void * pSelf, GWDC *pDC )
{
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	unsigned long ulScrMax,ulScrMin;/* スクロールバーの先頭、最後尾	*/
	unsigned long ulPage;			/* ページサイズ					*/
	unsigned long ulDispLines;		/* 表示行数						*/
	unsigned long ulLineHeight;		/* 1行の文字の高さ				*/
	GRect grListString,grClient;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GScrollBarEx	*pScrollEx;
	long			lPosition;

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

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	/* リスト文字列表示領域取得 */
	GWGetVmt( GPanel_VMT, pSelf )->GetClientRect( pSelf, &grClient );

	/* 1行の文字の高さを取得 */
	ulLineHeight = (long)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucSize;
	if( ulLineHeight == 0 ) return ;

#ifdef NS_ORIGINAL
	ulLineHeight += LIST_HEIGHT_OFFSET;
#endif
	/* 文字列表示領域取得 */
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, &grClient, &grListString );

	/* 表示行数を算出 */
	ulDispLines = (grListString.nYmax -  grListString.nYmin + 1)/ulLineHeight;

	/* スクロールバーの最大値、最小値、ページサイズ設定 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetRange( &((GList*)pSelf)->sbScrollEx, (long*)&ulScrMin, (long*)&ulScrMax );
	ulPage = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetPageSize( &((GList*)pSelf)->sbScrollEx );

	/* 表示行数に変化あり */
	if( ulPage != ulDispLines ){
		/* スクロールバーページサイズ更新 */
		pScrollEx = (GScrollBarEx*)(&((GList*)pSelf)->sbScrollEx);
		pScrollEx->ulPageSize = ulDispLines;

		/* スクロールバー位置を算出 */

		lPosition = GWGetVmt(GScrollBarEx_VMT,&((GList*)pSelf)->sbScrollEx)->GetScrollPosition( &((GList*)pSelf)->sbScrollEx );
		lPosition = min( lPosition, (long)(pScrollEx->gscBase.lMax - pScrollEx->ulPageSize + 1) );
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
		/* 表示行数変化によりスクロールバー位置に変化あり */
		if( GWGetVmt( GScrollBarEx_VMT, pScrollEx)->GetScrollPosition( pScrollEx ) != lPosition ){
			/* スクロールバー位置設定 */
			GWGetGScrollBarVMT()->SetScrollPosition( pScrollEx, lPosition );
		}
#endif

	}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetVisibleStatus( &((GList*)pSelf)->sbScrollEx ) == TRUE ){
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)(-GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetXPosition(&((GList*)pSelf)->sbScrollEx)), (short)(-GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetYPosition(&((GList*)pSelf)->sbScrollEx)) );
		GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->Paint( &((GList*)pSelf)->sbScrollEx, pDC );
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetXPosition(&((GList*)pSelf)->sbScrollEx), GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetYPosition(&((GList*)pSelf)->sbScrollEx) );
	}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	選択バー描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;		:描画コンテキスト
 *						(i)GRect *pInside;	:オブジェクトの外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択バーを表示する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pInsideがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_DrawSelectBar(  void * pSelf, GWDC *pDC, GRect *pInside )
{
	long lLineHeight;
	long lDispLines;
	long lSelect;
	GRect grLine;
	GRect grListString;
	long lTopIndex;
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
#ifdef CHECK_PARAMETER
	if (pInside == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	lTopIndex = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetScrollPosition( &((GList*)pSelf)->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* リスト文字列表示領域取得 */
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, pInside, &grListString );

	/* 1行の文字の高さを取得 */
	lLineHeight = (long)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucSize;
	if( lLineHeight == 0 ) return ;

#ifdef NS_ORIGINAL
	lLineHeight += LIST_HEIGHT_OFFSET;
#endif
	/* 表示行数を算出 */
	lDispLines = (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;

	/* リスト文字列表示矩形設定 */
	GRSetRect( &grLine, grListString.nXmin, grListString.nYmin, grListString.nXmax, (short)(min( grListString.nYmin + lLineHeight, grListString.nYmax )));

	/* 表示上の先頭行から表示上の最終行までに選択行がある場合は描画 */
	if( lTopIndex <= ((GList*)pSelf)->lSelect && ((GList*)pSelf)->lSelect <= lTopIndex + lDispLines ){
		lSelect = ((GList*)pSelf)->lSelect - lTopIndex;
		grLine.nYmin = (short)(grLine.nYmin + (short)(lSelect * lLineHeight));
		grLine.nYmax =  (short)min( (short)(grLine.nYmin + lLineHeight), grListString.nYmax );

		/* 描画 */
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GList*)pSelf)->gcSelectBarColor );
		GDDrawRect( hDraw, &grLine );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	リスト文字列描画
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWDC *pDC;		:描画コンテキスト
 *						(i)GRect *pInside;	:オブジェクトの外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	リスト文字列を描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pInsideがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_DrawListString(  void * pSelf,GWDC *pDC, GRect *pInside )
{
	GRect grListString;
	GRect grLine;
	long lListCount;
	long lDispLines;
	long lLineHeight;
	long lIndex;
	long lTopIndex;
	/* char *pszString; */
	GTCHAR *pszString;
	HGDRAW hDraw;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GCaption gcCaption;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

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
#ifdef CHECK_PARAMETER
	if (pInside == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	lTopIndex = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetScrollPosition( &((GList*)pSelf)->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* リスト文字列表示領域取得 */
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, pInside, &grListString );

	/* 1行の高さ取得 */
	lLineHeight = (long)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucSize;
	if( lLineHeight == 0 ) return ;

#ifdef NS_ORIGINAL
	lLineHeight += LIST_HEIGHT_OFFSET;
#endif
	lListCount = CountGStringList( &((GList*)pSelf)->lstString );

	lDispLines = (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;

	GRSetRect( &grLine, grListString.nXmin, grListString.nYmin, grListString.nXmax, (short)(min( grListString.nYmin + lLineHeight, grListString.nYmax )));
	for( lIndex = 0; lIndex < lDispLines 
					&& lTopIndex + lIndex< lListCount ; lIndex++ ){
		grLine.nYmin = (short)(grListString.nYmin+ lIndex * lLineHeight);
		grLine.nYmax = (short)min( (short)(grLine.nYmin + lLineHeight), grListString.nYmax );

		pszString = NULL;
		GetAtGStringList( &((GList*)pSelf)->lstString, lTopIndex + lIndex, &pszString );

		if( pszString != NULL ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
			gcCaption = ((GList*)pSelf)->gcCaption;
			/* 縦位置中央固定		*/
			gcCaption.ucVPosition = GCAPTION_POS_CENTER;
			/* 縦報告マージン0固定	*/
			gcCaption.nTopMargin    = 0;
			gcCaption.nBottomMargin = 0;

			/* 選択行ならば文字色を変更		*/
			if( (lTopIndex + lIndex) == ((GList*)pSelf)->lSelect ) {
				gcCaption.gcColor = ((GList*)pSelf)->gcSelectStringColor;
			}

			/* 文字列描画			*/
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			GDDrawCaptionString( hDraw, &grLine, &gcCaption, pszString );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		}
	}
}
#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	CListオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						コントロールの領域をリスト文字列領域とスクロールバーの
 *						領域に分ける。
 *						リスト文字列領域では選択処理を実施する。
 *						スクロールバー領域では、スクロールバーに対し左マウス
 *						ボタン、押下処理を呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GList_OnLButtonPress(	 void * pSelf, unsigned long ulStatus, 
								GPoint gptPoint )
{
	GRect grClient;
	GRect grListString;
	GRect grScroll;
	long lLine;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GList_VMT, pSelf )->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf )->GetScrollBarRect( pSelf, &grClient, &grScroll );
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, &grClient, &grListString );

	if( GRPointInRect( &gptPoint, &grScroll ) == TRUE 
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		&& GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetEnableStatus( &((GList*)pSelf)->sbScrollEx ) == TRUE ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		GPTOffsetPoint( &gptPoint, (short)(-grScroll.nXmin), (short)(-grScroll.nYmin) );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->LButtonPress( &((GList*)pSelf)->sbScrollEx, ulStatus, gptPoint );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		GPTOffsetPoint( &gptPoint, grScroll.nXmin, grScroll.nYmin );
		((GList*)pSelf)->ucSelectPart = GLIST_PART_SCROLL;
	}else if( GRPointInRect( &gptPoint, &grListString ) == TRUE ){
		lLine = GWGetVmt( GList_VMT, pSelf )->GetListStringLine( pSelf, &gptPoint );
		GWGetVmt( GList_VMT, pSelf )->SetCurrentSelect( pSelf, lLine );
		((GList*)pSelf)->ucSelectPart = GLIST_PART_LISTSTRING;
	}

	if( ((GList*)pSelf)->ucSelectPart != GLIST_PART_NOTHING ){
		/* 再描画領域登録(背景再描画あり) */
		GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
	}

	/* 標準の処理呼出 */
	GWGetGControlVMT()->OnLButtonPress( (GControl*)pSelf, ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	CListオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_OnLButtonRelease(	 void * pSelf, unsigned long ulStatus, 
									GPoint gptPoint )
{
	GRect grClient;
	GRect grScroll;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GList_VMT, pSelf )->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf )->GetScrollBarRect( pSelf, &grClient, &grScroll );

	switch( ((GList*)pSelf)->ucSelectPart ){
		case GLIST_PART_SCROLL:
			GPTOffsetPoint( &gptPoint, (short)(-grScroll.nXmin), (short)(-grScroll.nYmin) );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
			GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->LButtonRelease( &((GList*)pSelf)->sbScrollEx, ulStatus, gptPoint );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
			GPTOffsetPoint( &gptPoint, grScroll.nXmin, grScroll.nYmin );
			break;
		case GLIST_PART_LISTSTRING:
			break;
	}
	
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	/*スクロールバーを移動させても中身がスクロールしない不具合改修*/
	if( ((GList*)pSelf)->ucSelectPart != GLIST_PART_NOTHING ){
		/* 再描画領域登録(背景再描画あり) */
		GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
	}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 標準の処理呼出 */
	GWGetGControlVMT()->OnLButtonRelease( (GControl*)pSelf, ulStatus, gptPoint );
}
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	指定座標位置のリスト文字列の行を取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint *pPoint;	:指定座標
 *
 *	<return>		:	-1:リスト文字列領域外
 * 						>=0:指定座標位置のリスト行数
 *
 *	<description>	:	指定座標位置に表示されているリスト文字列の
 *						行を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
long GList_GetListStringLine(  void * pSelf, GPoint *pPoint )
{
	GRect grClient;
	GRect grListString;
	long lHeight;
	long lLineHeight;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GList_VMT, pSelf )->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, &grClient, &grListString );

	if( GRPointInRect( pPoint, &grListString ) == FALSE ) return -1;
	lHeight = pPoint->nY - grListString.nXmin;
	lLineHeight = (long)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucSize;
	if( lLineHeight == 0 ) return -1;

#ifdef NS_ORIGINAL
	lLineHeight += LIST_HEIGHT_OFFSET;
#endif
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return ( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx )->GetScrollPosition( &((GList*)pSelf)->sbScrollEx ) + lHeight/lLineHeight);
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーコールバック処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usMessage;	:メッセージ
 *						(i)long lLParam;				:付加情報下位
 *						(i)long lUParam;				:付加情報上位
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	スクロールバーの押下時のコールバックに対応する
 *						処理を実施。
 *						1行スクロールの処理に対応している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
static long OnScroll( void * pSelf, unsigned short usMessage, long lLParam , long lUParam )
{
	long lPos;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	lPos = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollPosition(&((GList*)pSelf)->sbScrollEx);
	switch( lLParam ){
		case GSBAR_PART_PREV:
			/*スクロールバーの上下ボタンを押下すると、２項目移動する件の不具合改修*/
			/*GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, lPos - 1 );*/
			GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, lPos );
			break;
		case GSBAR_PART_NEXT:
			/*スクロールバーの上下ボタンを押下すると、２項目移動する件の不具合改修*/
			/*GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, lPos + 1 );*/
			GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, lPos );
			break;
	}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GK_UPおよびGK_DOWNのキーコードに対応して、
 *						選択行の上下を行う。
 *						選択行が表示範囲外に出た場合は、1行スクロールを行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GList_KeyPress( void * pSelf,	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
	long lPos,lMin,lMax,lDispLines;
	long lRet = FALSE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GList*)pSelf)->lSelect == -1 ) return FALSE; 

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	lPos = GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollPosition( &((GList*)pSelf)->sbScrollEx );

	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetRange( &((GList*)pSelf)->sbScrollEx, &lMin, &lMax );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	
	switch( usKeyCode ){
		case GK_UP:
			((GList*)pSelf)->lSelect = max( lMin, ((GList*)pSelf)->lSelect - 1 );
			if( ((GList*)pSelf)->lSelect < lPos )
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
				GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, ((GList*)pSelf)->lSelect );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
			lRet = TRUE;
			break;
		case GK_DOWN:
			((GList*)pSelf)->lSelect = min( lMax, ((GList*)pSelf)->lSelect + 1 );
			lDispLines = GWGetVmt( GList_VMT, pSelf )->GetDispLines( pSelf );
			if( ((GList*)pSelf)->lSelect > lPos + ( lDispLines - 1) )
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
				GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, ((GList*)pSelf)->lSelect - lDispLines + 1);
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
			lRet = TRUE;
			break;
	}
	if( lRet == TRUE )
		/* 再描画領域登録(背景再描画あり) */
		GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );

	/* 標準の処理呼出 */
	GWGetGControlVMT()->KeyPress( (GControl*)pSelf, usKeyCode, ulStatus );

	return lRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト表示可能行数取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	表示可能行数
 *
 *	<description>	:	リストの表示可能行数を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
long GList_GetDispLines( void * pSelf )
{
	long lLineHeight;
	GRect grListString,grClient;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* リスト文字列表示領域取得 */
	GWGetVmt( GList_VMT, pSelf )->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf )->GetListStringRect( pSelf, &grClient, &grListString );

	lLineHeight = (long)GRCLoadFont( ((GList*)pSelf)->usFontID )->ucSize;
	if( lLineHeight == 0 ) return 0;
#ifdef NS_ORIGINAL
	lLineHeight += LIST_HEIGHT_OFFSET;
#endif
	return (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;
}

/*
 *	<histroy>		:  1.00          関数作成		（2002/10/26)
 *
 *	<summary>		:	スクロールバー表示/非表示の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	非表示
 *												TRUE:	表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの表示/非表示状態を設定する。
 *						表示/非表示を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetVisibleScrollBarStatus( void * pSelf, short fStatus )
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
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetVisibleStatus( &((GList*)pSelf)->sbScrollEx ) == fStatus ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		return;
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetVisibleStatus( &((GList*)pSelf)->sbScrollEx,fStatus );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		（2002/10/26)
 *
 *	<summary>		:	スクロールバー表示/非表示の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	非表示
 *						TRUE:	表示 
 *
 *	<description>	:	スクロールバーの表示/非表示状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GList_GetVisibleScrollBarStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetVisibleStatus(&((GList*)pSelf)->sbScrollEx);
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー制御可/制御不可の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:制御可/制御不可の状態
 *												FALSE:	制御不可
 *												TRUE:	制御可
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの制御可/制御不可状態を設定する。
 *						このフラグでマウス入力及びキー入力による制御の
 *						可/不可を決定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetEnableScrollBarStatus( void * pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetEnableStatus( &((GList*)pSelf)->sbScrollEx,fStatus );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー制御可/制御不可の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	制御不可
 *						TRUE:	制御可
 *
 *	<description>	:	スクロールバーの制御可/制御不可状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GList_GetEnableScrollBarStatus( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetEnableStatus( &((GList*)pSelf)->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクロールバーコントロールへのポインタ
 *
 *	<description>	:	リストコントロールに関連付けされている
 *						スクロールバーコントロールを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GScrollBar* GList_GetScrollBar( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return (GScrollBar *)&((GList*)pSelf)->sbScrollEx;
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト先頭行設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lPosition;	:先頭行番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストの先頭行をlPositionに変更する。
 *						範囲外の値を指定した場合には、最小行または最大行
 *						に変更される。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GList_SetTopLine( void * pSelf, long lPosition )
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
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	if( GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollPosition( &((GList*)pSelf)->sbScrollEx ) == lPosition ){
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
		return;
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetScrollPosition( &((GList*)pSelf)->sbScrollEx, lPosition );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト先頭行取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	先頭行番号
 *
 *	<description>	:	リストの現在の先頭行を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
long GList_GetTopLine( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	return GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->GetScrollPosition( &((GList*)pSelf)->sbScrollEx );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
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
void GList_SetBounds( void* pSelf, GRect *pBounds )
{
	GRect grClient;
	GRect grScroll;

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

	/* 標準の処理呼出 */
	GWGetGControlVMT()->SetBounds( (GControl*)pSelf, pBounds );

	/* スクロールバーの位置・サイズ */
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf)->GetScrollBarRect( pSelf, &grClient, &grScroll );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetBounds( &((GList*)pSelf)->sbScrollEx, &grScroll );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

}


/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択文字色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:選択文字色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GList_SetSelectStringColor( void *pSelf, GColor gcColor )
{
	((GList*)pSelf)->gcSelectStringColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GList_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択文字色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	選択文字色の色コード
 *
 *	<description>	:	選択文字色を取得する。
 */
GColor GList_GetSelectStringColor(void *pSelf)
{
	return ((GList*)pSelf)->gcSelectStringColor;
}
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */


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
 *	<histroy>		:	2006.11.07	Ver.1.64.003	恵美
 *						  - 新規作成
 *
 */
short GList_SetActiveCoordinate(void *pSelf, short nActive)
{
	GRect grClient;
	GRect grScroll;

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

	/* 標準の処理呼出 */
	GWGetGControlVMT()->SetActiveCoordinate( (GBaseWindow*)pSelf, nActive );

	/* スクロールバーの位置・サイズ */
	GWGetVmt( GList_VMT, pSelf)->GetClientRect( pSelf, &grClient );
	GWGetVmt( GList_VMT, pSelf)->GetScrollBarRect( pSelf, &grClient, &grScroll );

/*  2005.02.04 GScrollBar→GScrollBarExに変更 */
	GWGetVmt( GScrollBarEx_VMT, &((GList*)pSelf)->sbScrollEx)->SetBounds( &((GList*)pSelf)->sbScrollEx, &grScroll );
/*  2005.02.04 GScrollBar→GScrollBarExに変更 */

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/



