#include "stdlib.h"
#include "stdio.h"
#include <gtextbox.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GTextBox用関数テーブル
 *
 *	<description>	:	GTextBoxおよびその親クラスで定義している関数
 *						テーブル構造体である。GTextBoxおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GTextBox_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GTextBox_MessageProcedure,
	GTextBox_CallBackMessageProcedure,
	GTextBox_GetType,
	GTextBox_GetID,
	GTextBox_GetXPosition,
	GTextBox_GetYPosition,
	GTextBox_GetPosition,
	GTextBox_GetWidth,
	GTextBox_GetHeight,
	GTextBox_GetSize,
	GTextBox_SetBounds,
	GTextBox_GetBounds,
	GTextBox_CalcClientRect,
	GTextBox_GetClientRect,
	GTextBox_ClientToScreen,
	GTextBox_GetStyle,
	GTextBox_SetVisibleStatus,
	GTextBox_GetVisibleStatus,
	GTextBox_SetEnableStatus,
	GTextBox_GetEnableStatus,
	GTextBox_SetConsumableStatus,
	GTextBox_GetConsumableStatus,
	GTextBox_SetCaptionStatus,
	GTextBox_GetCaptionStatus,
	GTextBox_SetFocusStatus,
	GTextBox_GetFocusStatus,
	GTextBox_SetStyleStatus,
	GTextBox_GetStyleStatus,
	GTextBox_SetParent,
	GTextBox_GetParent,
	GTextBox_SetFocusInformation,
	GTextBox_GetFocusInformation,
	GTextBox_Create,
	GTextBox_Delete,
	GTextBox_ImportProperty,
	GTextBox_ExportProperty,
	GTextBox_Paint,
	GTextBox_OnDraw,
	GTextBox_OnNcDraw,
	GTextBox_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GTextBox_MouseMove,
	GTextBox_OnMouseMove,
	GTextBox_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GTextBox_LButtonPress,
	GTextBox_OnLButtonPress,
	GTextBox_OnNcLButtonPress,
	GTextBox_LButtonRelease,
	GTextBox_OnLButtonRelease,
	GTextBox_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GTextBox_RButtonPress,
	GTextBox_OnRButtonPress,
	GTextBox_OnNcRButtonPress,
	GTextBox_RButtonRelease,
	GTextBox_OnRButtonRelease,
	GTextBox_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GTextBox_KeyPress,
	GTextBox_KeyRelease,
	GTextBox_SetFocus,
	GTextBox_KillFocus,
	GTextBox_Timer,
	GTextBox_User,
	GTextBox_Char,
	GTextBox_Close,
	GTextBox_DeleteChild,
	GTextBox_SetMemorySpace,
	GTextBox_GetMemorySpace,
	GTextBox_SetDrawForceStatus,
	GTextBox_GetDrawForceStatus,
	GTextBox_SetRedrawStatus,
	GTextBox_GetRedrawStatus,
	GTextBox_ClearDrawStatus,
	GTextBox_AddDirtyRect,
	GTextBox_SetPrevTimerObject,
	GTextBox_GetPrevTimerObject,
	GTextBox_SetNextTimerObject,
	GTextBox_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GTextBox_AddDirtyRectLayer,
	GTextBox_SetDrawForceStatusLayer,
	GTextBox_GetDrawForceStatusLayer,
	GTextBox_SetRedrawStatusLayer,
	GTextBox_GetRedrawStatusLayer,
	GTextBox_SetLayerID,
	GTextBox_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GTextBox_HoldImageData,
	GTextBox_GetImageData,
	GTextBox_CleanImageData,
	GTextBox_Active,
	GTextBox_OnActive,
	GTextBox_SetActiveStatus,
	GTextBox_GetActiveStatus,

	GTextBox_OnCreate,
	GTextBox_PreDelete,
	GTextBox_PreKeyPress,
	GTextBox_PreKeyRelease,
	GTextBox_OnUser,
	GTextBox_PrePress,
	GTextBox_PreRelease,
	GTextBox_PrePaint,
	GTextBox_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GTextBox_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GTextBox_OnUpdateDB,	/* GUIデータベース対応 */
	GTextBox_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GTextBox_CallBackMessage,
	GTextBox_SetPrevBlinkControl,
	GTextBox_GetPrevBlinkControl,
	GTextBox_SetNextBlinkControl,
	GTextBox_GetNextBlinkControl,
	GTextBox_SetBlinkStatus,
	GTextBox_GetBlinkStatus,
	GTextBox_SetBlinkEnableStatus,
	GTextBox_GetBlinkEnableStatus,
	GTextBox_StartCaptionBlink,
	GTextBox_StopCaptionBlink,
	GTextBox_SetBlinkType,
	GTextBox_GetBlinkType,
	GTextBox_SetPrevScrollControl,
	GTextBox_GetPrevScrollControl,
	GTextBox_SetNextScrollControl,
	GTextBox_GetNextScrollControl,
	GTextBox_StartCaptionScroll,
	GTextBox_StopCaptionScroll,
	GTextBox_PauseCaptionScroll,
	GTextBox_RestartCaptionScroll,
	GTextBox_SetCaptionScrollStatus,
	GTextBox_GetCaptionScrollStatus,
	GTextBox_IsCaptionOutOfBounds,
	GTextBox_SetCaptionScrollDelayTime,
	GTextBox_GetCaptionScrollDelayTime,
	GTextBox_SetCaptionScrollRefreshTime,
	GTextBox_GetCaptionScrollRefreshTime,
	GTextBox_SetCaptionScrollMovementValue,
	GTextBox_GetCaptionScrollMovementValue,
	GTextBox_SetCaptionScrollStartPosition,
	GTextBox_GetCaptionScrollStartPosition,
	GTextBox_SetCaptionScrollPosition,
	GTextBox_GetCaptionScrollPosition,
	GTextBox_IsCaptionScrollFinish,
	GTextBox_SetCaptionScrollEnable,
	GTextBox_GetCaptionScrollEnable,
	GTextBox_UpdateScroll,
	GTextBox_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GTextBox_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GTextBoxメソッド */
	GTextBox_SetTextType,
	GTextBox_GetTextType,
#ifndef __GDELETE_PROP_BORDER__
	GTextBox_SetBorderID,
	GTextBox_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GTextBox_SetNormalColor,
	GTextBox_GetNormalColor,
#ifndef __GDELETE_PROP_FOCUS__
	GTextBox_SetFocusColor,
	GTextBox_GetFocusColor,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GTextBox_SetDisableColor,
	GTextBox_GetDisableColor,
#endif/* __GDELETE_PROP_ENABLE__ */
	GTextBox_SetFontID,
	GTextBox_GetFontID,
	GTextBox_SetCaption,
	GTextBox_GetCaption,
	GTextBox_SetRefuseInputNumberStatus,
	GTextBox_GetRefuseInputNumberStatus,
	GTextBox_SetRefuseInputSmallLetterStatus,
	GTextBox_GetRefuseInputSmallLetterStatus,
	GTextBox_SetRefuseInputCapitalLetterStatus,
	GTextBox_GetRefuseInputCapitalLetterStatus,
	GTextBox_SetRefuseInputSymbolLetterStatus,
	GTextBox_GetRefuseInputSymbolLetterStatus,
	GTextBox_SetRefuseInputFullLetterStatus,
	GTextBox_GetRefuseInputFullLetterStatus,
	GTextBox_SetCheckMaxStatus,
	GTextBox_GetCheckMaxStatus,
	GTextBox_SetCheckMinStatus,
	GTextBox_GetCheckMinStatus,
	GTextBox_SetPasswordStatus,
	GTextBox_GetPasswordStatus,
	GTextBox_SetCommaStatus,
	GTextBox_GetCommaStatus,
#ifndef __GDELETE_PROP_RANGE__
	GTextBox_SetMaxValue,
	GTextBox_GetMaxValue,
	GTextBox_SetMinValue,
	GTextBox_GetMinValue,
#endif/* __GDELETE_PROP_RANGE__ */
	GTextBox_SetStringBuffer,
	GTextBox_GetStringBuffer,
	GTextBox_SetString,
	GTextBox_GetString,
	GTextBox_SetValue,
	GTextBox_GetValue,
	GTextBox_CheckBorder,
	GTextBox_CheckStyle,
	GTextBox_ConfirmCharacter,
	GTextBox_FindCharacter,
	GTextBox_SetFormatID,
	GTextBox_GetFormatID,
	GTextBox_CreateCommaString,
	GTextBox_CheckBGEraseStatus,
	GTextBox_SetBackGroundPattern,
	GTextBox_GetBackGroundPattern,
#ifndef __GDELETE_PROP_FOCUS__
	GTextBox_SetFocusEffect,
	GTextBox_GetFocusEffect,
#endif/* __GDELETE_PROP_FOCUS__ */
	GTextBox_GetCheckLetter,
	GTextBox_IsSameness,
	GTextBox_SetCursorPosition,
	GTextBox_GetCursorPosition,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GTextBox関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GTextBoxオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GTextBox_VMT *GWGetGTextBoxVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GTextBoxオブジェクトのメモリを確保し、初期化を実施する。
 */
GTextBox* GWNewGTextBox( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GTextBox *pNewObject;

/* 	pNewObject = (GTextBox*)malloc(sizeof(GTextBox)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GTextBox*)GMMemoryAlloc( ucType, ucPlane, sizeof(GTextBox));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GTextBox) );

	GWInitGTextBox( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GTextBox* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GTextBoxオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGTextBox( GTextBox* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GTEXTBOX;
	pSelf->usFormatID = 0;
#ifndef __GDELETE_PROP_BORDER__
	pSelf->usBorderID = 0;
#endif/* __GDELETE_PROP_BORDER__ */
	pSelf->usFontID = 0;
	pSelf->gcNormalColor = 0;
#ifndef __GDELETE_PROP_FOCUS__
	pSelf->gcFocusColor 	= 0;
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pSelf->gcDisableColor = 0;
#endif/* __GDELETE_PROP_ENABLE__ */

	pSelf->pString = NULL;
	pSelf->pSubString = NULL;
	pSelf->ulLimitLength = 32;
	pSelf->ulCaretPos = 0;

	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &((GBaseWindow*)pSelf)->ucMemorySpaceType, &((GBaseWindow*)pSelf)->ucMemorySpacePlane );
/* 	pSelf->pString = (char*)malloc( sizeof(char) * (pSelf->ulLimitLength + 1) ); */
	/* pSelf->pString = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(char) * (pSelf->ulLimitLength + 1) ); */
	pSelf->pString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (pSelf->ulLimitLength + 1) );
	/* memset( pSelf->pString, 0, sizeof(char) * pSelf->ulLimitLength + 1 ); */
	GDMZeroClear( pSelf->pString, sizeof(GTCHAR) * (pSelf->ulLimitLength + 1) );

/* 	pSelf->pSubString = (char*)malloc( sizeof(char) * (unsigned long)(pSelf->ulLimitLength*1.5 + 1) ); */
	/* pSelf->pSubString = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(char) * ((unsigned long)ceil(pSelf->ulLimitLength*1.5) + 1) ); */
	/*  浮動小数禁止対応 >> */
	/* pSelf->pSubString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * ((unsigned long)ceil(pSelf->ulLimitLength*1.5) + 1) ); */
	pSelf->pSubString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (pSelf->ulLimitLength + ( (pSelf->ulLimitLength + 1 ) / 2 ) + 1) );
	/*  浮動小数禁止対応 << */

	/* memset( pSelf->pSubString, 0, sizeof(char) * ((unsigned long)ceil(pSelf->ulLimitLength*1.5) + 1) ); */
	/*  浮動小数禁止対応 >> */
	/* memset( pSelf->pSubString, 0, sizeof(GTCHAR) * ((unsigned long)ceil(pSelf->ulLimitLength*1.5) + 1) ); */
	GDMZeroClear( pSelf->pSubString, sizeof(GTCHAR) * (pSelf->ulLimitLength + ( (pSelf->ulLimitLength + 1 ) / 2 ) + 1) );
	/*  浮動小数禁止対応 << */

#ifndef __GDELETE_PROP_RANGE__
	GDMZeroClear( &pSelf->gvMaxValue, sizeof(GValue) );
	GDMZeroClear( &pSelf->gvMinValue, sizeof(GValue) );
#endif/* __GDELETE_PROP_RANGE__ */

	pSelf->fUserBuffer = FALSE;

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
 *						GTextBoxでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GTextBox )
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
 *						GTextBoxでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GTextBox )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列種類設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucType;	:文字列種類
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示文字列の種類を設定する。
 *						ucTypeは以下の値のいずれかを設定する。
 *							GTEXT_TYPE_STRING:	文字列
 *							GTEXT_TYPE_SHORT:	short値
 *							GTEXT_TYPE_USHORT:	unsigned short値
 *							GTEXT_TYPE_LONG:	long値
 *							GTEXT_TYPE_ULONG:	unsigned long値
 *							GTEXT_TYPE_FLOAT:	float値
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */	
void GTextBox_SetTextType( void * pSelf, unsigned char ucType )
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
	if( ((GTextBox*)pSelf)->ucTextType == ucType ){
		return;
	}
#endif

	((GTextBox*)pSelf)->ucTextType = ucType;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列種類取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	GTEXT_TYPE_STRING:	文字列
 *						GTEXT_TYPE_SHORT:	short値
 *						GTEXT_TYPE_USHORT:	unsigned short値
 *						GTEXT_TYPE_LONG:	long値
 *						GTEXT_TYPE_ULONG:	unsigned long値
 *						GTEXT_TYPE_FLOAT:	float値
 *						上記以外:不正な設定
 *
 *	<description>	:	表示文字列の種類を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */	
unsigned char GTextBox_GetTextType( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->ucTextType;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列表示フォーマットリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:表示フォーマットとして
 *												 の文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスへ表示する時のフォーマットとして
 *						使用する文字列リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetFormatID( void *pSelf, unsigned short usID )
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
	if( ((GTextBox*)pSelf)->usFormatID == usID ){
		return;
	}
#endif

	((GTextBox*)pSelf)->usFormatID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列表示フォーマットリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	文字列リソースID
 *
 *	<description>	:	表示フォーマットとして使用する文字列リソースID設定を
 *						取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GTextBox_GetFormatID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->usFormatID;
}

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
void GTextBox_SetBorderID( void * pSelf, unsigned short usID )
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
	if( ((GTextBox*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GTextBox*)pSelf)->usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
unsigned short GTextBox_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GTextBox*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GTextBox*)pSelf)->usFontID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
unsigned short GTextBox_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->usFontID;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCaption *pCaption;	:キャプション情報へのポインタ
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
void GTextBox_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if( &((GTextBox*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GTextBox*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GTextBox*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GTextBox*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GTextBox*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GTextBox*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GTextBox*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GTextBox*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GTextBox*)pSelf)->gcCaption = *pCaption;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
GCaption *GTextBox_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GTextBox*)pSelf)->gcCaption;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
void GTextBox_SetNormalColor( void * pSelf, GColor gcColor )
{
	GColor gcBefore,gcAfter;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GTextBox*)pSelf)->gcNormalColor == gcColor ){
		return;
	}
#endif

	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	((GTextBox*)pSelf)->gcNormalColor = gcColor;
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
GColor GTextBox_GetNormalColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->gcNormalColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
void GTextBox_SetFocusColor( void * pSelf, GColor gcColor )
{
	GColor gcBefore,gcAfter;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GTextBox*)pSelf)->gcFocusColor == gcColor ){
		return;
	}
#endif

	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	((GTextBox*)pSelf)->gcFocusColor = gcColor;
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
GColor GTextBox_GetFocusColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->gcFocusColor;
}
#endif/* __GDELETE_PROP_FOCUS__ */

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
void GTextBox_SetDisableColor( void * pSelf, GColor gcColor )
{
	GColor gcBefore,gcAfter;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GTextBox*)pSelf)->gcDisableColor == gcColor ){
		return;
	}
#endif

	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	((GTextBox*)pSelf)->gcDisableColor = gcColor;
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
GColor GTextBox_GetDisableColor( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->gcDisableColor;
}
#endif/* __GDELETE_PROP_ENABLE__ */


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	パスワード表示状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:パスワード表示状態
 *												FALSE:	通常表示状態
 *												TRUE:	パスワード表示状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、パスワード表示を
 *						するかしないかの設定をする。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetPasswordStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_PASSWORD ) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_PASSWORD, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	パスワード表示状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	通常表示状態
 *						TRUE:	パスワード表示状態
 *
 *	<description>	:	テキストボックスの表示状態が通常表示状態か
 *						パスワード表示かを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetPasswordStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_PASSWORD );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:コンマ付き表示状態
 *												FALSE:	通常表示状態
 *												TRUE:	コンマ付き表示状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、コンマ付き表示を
 *						するかしないかの設定をする。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */

void GTextBox_SetCommaStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_COMMA ) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_COMMA, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	通常表示状態
 *						TRUE:	コンマ付き表示状態
 *
 *	<description>	:	テキストボックスの表示状態が通常表示状態か
 *						コンマ付き表示状態かを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetCommaStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_COMMA );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	数値入力不可状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:数値入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、数値入力を
 *						拒否するかしないかの設定をする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetRefuseInputNumberStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_NUM, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	数値入力不可状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、数値入力を
 *						拒否するかしないかの設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetRefuseInputNumberStatus(  void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_NUM );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角小文字入力不可状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:半角小文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角小文字入力を
 *						拒否するかしないかの設定をする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetRefuseInputSmallLetterStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_SML, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角小文字入力不可状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角小文字入力を
 *						拒否するかしないかの設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetRefuseInputSmallLetterStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_SML );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角大文字入力不可状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:半角大文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角大文字入力を
 *						拒否するかしないかの設定をする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetRefuseInputCapitalLetterStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_CPT, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角大文字入力不可状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角大文字入力を
 *						拒否するかしないかの設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetRefuseInputCapitalLetterStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_CPT );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角記号入力不可状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:半角記号入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角記号入力を
 *						拒否するかしないかの設定をする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetRefuseInputSymbolLetterStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_SYM, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角記号入力不可状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角記号入力を
 *						拒否するかしないかの設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetRefuseInputSymbolLetterStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_SYM );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	全角文字入力不可状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:全角文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、全角文字入力を
 *						拒否するかしないかの設定をする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetRefuseInputFullLetterStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_FULL, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	全角文字入力不可状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、全角文字入力を
 *						拒否するかしないかの設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetRefuseInputFullLetterStatus(  void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_REFUSE_FULL );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値チェック状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:最大値チェック状態設定
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に
 * 						最大値チェックを実施するしないを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetCheckMaxStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_CHK_MAX, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値チェック状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最大値チェック
 *						を実施するしないの設定を取得する。 
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetCheckMaxStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_CHK_MAX );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値チェック状態設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short fStatus;	:最小値チェック状態設定
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に
 * 						最小値チェックを実施するしないを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetCheckMinStatus( void* pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GTEXT_STYLE_CHK_MIN, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値チェック状態取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最小値チェック
 *						を実施するしないの設定を取得する。 
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_GetCheckMinStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return 	GWGetVmt( GTextBox_VMT, pSelf)->GetStyleStatus( pSelf, GTEXT_STYLE_CHK_MIN );
}

#ifndef __GDELETE_PROP_RANGE__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GValue gvValue;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に最大値を
 *						チェックする時の最大値を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetMaxValue( void* pSelf, GValue gvValue )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GTextBox*)pSelf)->gvMaxValue = gvValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	最大値(GValue)
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最大値を
 *						チェックする時の最大値を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
GValue GTextBox_GetMaxValue( void* pSelf )
{
#ifdef CHECK_PARAMETER
	GValue retValue;

	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		retValue.lValue = 0;
/* 		return retValue;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->gvMaxValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GValue gvValue;	:最小値
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に最小値を
 *						チェックする時の最小値を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetMinValue( void* pSelf, GValue gvValue )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GTextBox*)pSelf)->gvMinValue = gvValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	最小値(GValue)
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最小値を
 *						チェックする時の最小値を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
GValue GTextBox_GetMinValue( void* pSelf )
{
#ifdef CHECK_PARAMETER
	GValue retValue;

	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		retValue.lValue = 0;
/* 		return retValue;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->gvMinValue;
}
#endif/* __GDELETE_PROP_RANGE__ */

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
void GTextBox_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 文字列バッファのメモリ解放 */
	/* ユーザバッファ未使用の場合、NULLでないければメインバッファ解放 */
	if( ((GTextBox*)pSelf)->fUserBuffer == FALSE && ((GTextBox*)pSelf)->pString != NULL ){
/* 		free( ((GTextBox*)pSelf)->pString ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GTextBox*)pSelf)->pString );
	}
	/* サブバッファはNULLでなければ解放 */
	if( ((GTextBox*)pSelf)->pSubString != NULL ){
/* 		free( ((GTextBox*)pSelf)->pSubString ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GTextBox*)pSelf)->pSubString );
	}
	GWGetGControlVMT()->Delete( pSelf );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxProperty*にキャストしている。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GTextBoxProperty *pProperty;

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

	pProperty = (GTextBoxProperty*)pImport;

	((GTextBox*)pSelf)->usInputStringID = pProperty->usInputStringID;

	((GTextBox*)pSelf)->usFormatID = pProperty->usFormatID;
	((GTextBox*)pSelf)->gcCaption = pProperty->gcCaption;
	((GTextBox*)pSelf)->usFontID = pProperty->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	((GTextBox*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	((GTextBox*)pSelf)->gcNormalColor = pProperty->gcNormalColor;			/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	((GTextBox*)pSelf)->gcFocusColor = pProperty->gcFocusColor;				/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	((GTextBox*)pSelf)->gcDisableColor = pProperty->gcDisableColor;			/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	((GTextBox*)pSelf)->ucTextType = pProperty->ucType;					/* 種類						*/
	
	GWGetVmt( GTextBox_VMT, pSelf)->SetStringBuffer( pSelf, pProperty->ulLimitLength, NULL );
#ifndef __GDELETE_PROP_RANGE__
/*  2005.02.03 Import時の不具合対応 >> */
	((GTextBox*)pSelf)->gvMaxValue.ulValue = pProperty->ulMaxValue;
	((GTextBox*)pSelf)->gvMinValue.ulValue = pProperty->ulMinValue;
/*  2005.02.03 Import時の不具合対応 << */
#endif/* __GDELETE_PROP_RANGE__ */
	((GTextBox*)pSelf)->nBackGroundPattern = pProperty->nBackGroundPattern;
#ifndef __GDELETE_PROP_FOCUS__
	((GTextBox*)pSelf)->ucFocusEffect = pProperty->ucFocusEffect;
#endif/* __GDELETE_PROP_FOCUS__ */

#ifndef __GDELETE_PROP_SCROLL__
	((GControl*)pSelf)->gcsScroll.gcspProperty = pProperty->gcspProperty;
#endif/* __GDELETE_PROP_SCROLL__ */

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &((GControl*)pSelf)->gcbBlink,  &pProperty->gcbpProperty );

	if( GWGetVmt( GControl_VMT, pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
		if( pPanel != NULL ){
			GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, (GControl*)pSelf );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxProperty*にキャストしている。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GTextBoxProperty *pProperty;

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

	GWGetGControlVMT()->ExportProperty( (GControl*)pSelf, pExport );

	pProperty = (GTextBoxProperty*)pExport;

	pProperty->usFormatID = ((GTextBox*)pSelf)->usFormatID;
	pProperty->gcCaption = ((GTextBox*)pSelf)->gcCaption;
	pProperty->usFontID = ((GTextBox*)pSelf)->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GTextBox*)pSelf)->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	pProperty->gcNormalColor = ((GTextBox*)pSelf)->gcNormalColor;			/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->gcFocusColor = ((GTextBox*)pSelf)->gcFocusColor;				/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableColor = ((GTextBox*)pSelf)->gcDisableColor;			/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	pProperty->ucType = ((GTextBox*)pSelf)->ucTextType;					/* 種類						*/
	pProperty->ulLimitLength = ((GTextBox*)pSelf)->ulLimitLength;
#ifndef __GDELETE_PROP_RANGE__
/*  2005.02.03 Import時の不具合対応 >> */
	pProperty->ulMaxValue = ((GTextBox*)pSelf)->gvMaxValue.ulValue;
	pProperty->ulMinValue = ((GTextBox*)pSelf)->gvMinValue.ulValue;
/*  2005.02.03 Import時の不具合対応 << */
#endif/* __GDELETE_PROP_RANGE__ */
	pProperty->nBackGroundPattern = ((GTextBox*)pSelf)->nBackGroundPattern;
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->ucFocusEffect = ((GTextBox*)pSelf)->ucFocusEffect;
#endif/* __GDELETE_PROP_FOCUS__ */
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GTextBoxオブジェクトのクライアント領域の描画処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	short fBorder;
	GColor gcStyle;
	HGFONT hFont;
	/* char *pszString; */
	GTCHAR *pszString=NULL;
	long i,lLength;
	unsigned long ulCursorPos;
	GCursor gcCursor={0,0x000000};
	HGDRAW hDraw;
#ifdef CHECK_PARAMETER
	int nCondition = 1;
#endif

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
	GWGetVmt( GTextBox_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 状態確認 */
	fBorder = GWGetVmt( GTextBox_VMT, pSelf)->CheckBorder( pSelf );
	gcStyle = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle(  pSelf );

#ifndef __GDELETE_PROP_BORDER__
	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
										((GTextBox*)pSelf)->usBorderID, fBorder );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
								1,1,((GTextBox*)pSelf)->usBorderID, fBorder );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, gcStyle );
	GDDrawRect( hDraw, &grInside );

	/* キャプション文字列表示 */
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE
									&& ((GTextBox*)pSelf)->pString != NULL ){
		hFont = GDSetSimpleFontResource( hDraw, ((GTextBox*)pSelf)->usFontID );
		/* if( strlen( ((GTextBox*)pSelf)->pString ) > ((GTextBox*)pSelf)->ulCaretPos ){  */
		if( _gtslen( ((GTextBox*)pSelf)->pString ) > ((GTextBox*)pSelf)->ulCaretPos ){ 
			/* strncpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString, ((GTextBox*)pSelf)->ulCaretPos ); */
			_gtsncpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString, ((GTextBox*)pSelf)->ulCaretPos );
			((GTextBox*)pSelf)->pSubString[((GTextBox*)pSelf)->ulCaretPos]='\0';
		}else{
			/* strcpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString ); */
			_gtscpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString );
		}
		ulCursorPos = GDGetStringLength( hDraw, ((GTextBox*)pSelf)->pSubString );
		
		/* パスワード表示確認 */
		if( GWGetVmt( GTextBox_VMT, pSelf)->GetPasswordStatus( pSelf ) == TRUE ){
			/* パスワード表示 */
			lLength = GDGetStringLength( hDraw, ((GTextBox*)pSelf)->pString );
			/* strcpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString ); */
			_gtscpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString );
			for( i = 0; i < lLength; i++ ){
				((GTextBox*)pSelf)->pSubString[i] = '*';
			}
			((GTextBox*)pSelf)->pSubString[lLength] = 0;
			pszString = ((GTextBox*)pSelf)->pSubString;
		}else if( GWGetVmt( GTextBox_VMT, pSelf)->GetCommaStatus( pSelf ) == TRUE && GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == FALSE ){
			GWGetVmt( GTextBox_VMT, pSelf)->CreateCommaString( pSelf );
			pszString = ((GTextBox*)pSelf)->pSubString;
		}else{
			/* 通常表示 */
			pszString = ((GTextBox*)pSelf)->pString;
		}
		/* Caret表示確認 */
#ifndef __GDELETE_PROP_BLINK__
		if( !( GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == FALSE && GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING && GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */

#ifndef __GDELETE_PROP_FOCUS__
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE && GWGetVmt( GTextBox_VMT, pSelf)->GetFocusEffect( pSelf ) == GFOCUS_EFFECT_CURSOR){
				/* Caret表示 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				GDDrawCaptionCursorString( hDraw, &grInside, 
						&((GTextBox*)pSelf)->gcCaption, &gcCursor, ulCursorPos, pszString );
			}else{
#endif/* __GDELETE_PROP_FOCUS__ */
				/* 通常表示 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if(  GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == FALSE && GWGetVmt( GTextBox_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&((GTextBox*)pSelf)->gcCaption,pszString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif/* __GDELETE_PROP_SCROLL__ */
					GDDrawCaptionString( hDraw, &grInside, &((GTextBox*)pSelf)->gcCaption, pszString );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif/* __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_FOCUS__
			}
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_BLINK__
		}
#endif/* __GDELETE_PROP_BLINK__ */
		GFReleaseFont( hFont );
	}

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( !(GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE ) ){
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
				hFont = GDSetSimpleFontResource( hDraw, ((GTextBox*)pSelf)->usFontID ); /* 登録 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcCaption = ((GTextBox*)pSelf)->gcCaption;
				gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
				if( GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == FALSE && GWGetVmt( GTextBox_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&gcCaption, pszString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif/* __GDELETE_PROP_SCROLL__ */
					/* 通常表示 */
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pszString );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif/* __GDELETE_PROP_SCROLL__ */
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
				GFReleaseFont( hFont );								  /* 開放 */
			}else if( GWGetVmt( GTextBox_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
				GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
				GDDrawRect( hDraw, &grInside );
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			}
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GCTextBoxオブジェクトの枠状態を確認する。
 *						現時点では常時FALSE。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_CheckBorder( void * pSelf )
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
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの状態色確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	オブジェクトの状態色
 *
 *	<description>	:	GCTextBoxオブジェクトの状態色を確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GTextBox_CheckStyle( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GTextBox*)pSelf)->nBackGroundPattern == NO_DRAW ) return NO_DRAW_COLOR;
#ifndef __GDELETE_PROP_ENABLE__
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetEnableStatus( pSelf ) == FALSE ) return ((GTextBox*)pSelf)->gcDisableColor;
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_FOCUS__
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE ) return ((GTextBox*)pSelf)->gcFocusColor;
#endif/* __GDELETE_PROP_FOCUS__ */
	return ((GTextBox*)pSelf)->gcNormalColor;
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
/* short GTextBox_SetString( void * pSelf, const char *pString ) */
short GTextBox_SetString( void * pSelf, const GTCHAR *pString )
{
	long lCount;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pString == NULL ) return FALSE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( _gtscmp( pString, ((GTextBox*)pSelf)->pString ) == 0 ){
		return TRUE;
	}
#endif

	/* lCount = min( strlen( pString ), ((GTextBox*)pSelf)->ulLimitLength ); */
	lCount = min( _gtslen( pString ), ((GTextBox*)pSelf)->ulLimitLength );
	/* memset( ((GTextBox*)pSelf)->pString, 0, lCount + 1 ); */
	GDMZeroClear( ((GTextBox*)pSelf)->pString, (lCount + 1)*sizeof(GTCHAR) );
	/* memcpy( ((GTextBox*)pSelf)->pString, pString, lCount ); */
	memcpy( ((GTextBox*)pSelf)->pString, pString, lCount*sizeof(GTCHAR) );
	/* ((GTextBox*)pSelf)->ulCaretPos = strlen(((GTextBox*)pSelf)->pString); */
	((GTextBox*)pSelf)->ulCaretPos = _gtslen(((GTextBox*)pSelf)->pString);

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );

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
/* short GTextBox_GetString( void * pSelf, char *pString, long lMaxCount ) */
short GTextBox_GetString( void * pSelf, GTCHAR *pString, long lMaxCount )
{
	long lCount;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pString == NULL ) return FALSE;
	if( ((GTextBox*)pSelf)->pString == NULL ) return FALSE;

	/* lCount = strlen( ((GTextBox*)pSelf)->pString ); */
	lCount = _gtslen( ((GTextBox*)pSelf)->pString );
	if( lCount + 1 > lMaxCount )
		/* memcpy( pString, ((GTextBox*)pSelf)->pString, lMaxCount ); */
		memcpy( pString, ((GTextBox*)pSelf)->pString, lMaxCount*sizeof(GTCHAR) );
	else
		/* memcpy( pString, ((GTextBox*)pSelf)->pString, lCount + 1 ); */
		memcpy( pString, ((GTextBox*)pSelf)->pString, (lCount + 1)*sizeof(GTCHAR) );

	return TRUE;
}

/*
 *	<summary>		:	キャプション文字列中の改行をチェック
 *
 *	<parameter>		:	(i)void *	pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE	:改行あり
 *						TRUE	:改行なし
 *
 *	<description>	:	pSelfで示されるテキストボックスに設定されている
 *						キャプション文字列中に改行文字コード(CRとLF)が
 *						あるか否かを確認する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.64('07.06.21)	K.Hara		新規作成
 *
 */
static short	GTextBox_CheckLineFeed(void *pSelf)
{
	GTCHAR *	pString = ((GTextBox *)pSelf)->pString;
	short		fFind = FALSE;

#ifdef CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif

	while(*pString != (GTCHAR)'\0') {
		if(*pString == (GTCHAR)'\r' || *pString == (GTCHAR)'\n') {
			fFind = TRUE;
			break;
		}
		pString++;
	}

	return fFind;
}

/*
 *	<summary>		:	文字列最後尾の文字の表示位置を取得
 *
 *	<parameter>		:	(i)void *	pSelf;		:オブジェクト
 *						(i)GTCHAR *	pString;	:文字列
 *						(o)GRect *	pClipRect;	:表示位置矩形座標
 *
 *	<return>		:	0	:コントロール範囲外
 *						1	:交差
 *						2	:コントロール範囲内
 *
 *	<description>	:	引数pStringで指定された文字列をコントロールに描画する
 *						際に、文字列の最後尾の文字が表示される位置を算出し、
 *						pClipRectに矩形座標値として格納して返す。
 *
 *						その際、pClipRectとコントロールのクライアント領域の位置
 *						の関係を戻り値として返す。
 *
 *	<histroy>		:  1.64('07.06.21)	K.Hara		新規作成
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- 位置計算に左マージン,上マージンを２重に反映していた
 *							  不具合を修正
 *							- 位置計算に立体枠サイズが反映されていなかった不具合
 *							  を修正
 *
 */
short	GTextBox_GetDrawPos(void *pSelf, GTCHAR *pString, GRect *pClipRect)
{
	GWDC *		pDC;
	HGDRAW		hDraw;

	GRect		grLogical;
	GRect		grPhysical;
	GRect		grCharRect;
	GRect		grInside;
	GPoint		gpRight;
	GCaption *	pCaption;
	HGFONT		hFont;				/* フォントハンドル			*/
	GFontPattern	sizeInfo;

	short		nXScale = 1;
	short		nYScale = 1;
	short		nWidth;
	short		nHeight;
	short		nOffsetY;

	short		nSpaceWidth = 0;	/* スペースの文字列幅 */

	/**/
	pCaption = &((GTextBox *)pSelf)->gcCaption;

	/* クライアント領域取得				*/
	GWGetVmt(GTextBox_VMT, pSelf)->GetClientRect(pSelf, &grLogical);

	/* クライアント領域に立体枠を反映	*/
#ifndef	__GDELETE_PROP_BORDER__
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource(NULL, &grLogical, &grInside, GWGetVmt(GScreen_VMT, GWGetScreen())->GetID(GWGetScreen()), ((GBaseWindow *)pSelf)->usLayerID, ((GTextBox *)pSelf)->usBorderID, 0);
#else  /*_DISABLE_GLAYER_*/
	GDDrawRectBorderResource(NULL, &grLogical, &grInside, 1, 1, ((GTextBox *)pSelf)->usBorderID, 0);
#endif /*_DISABLE_GLAYER_*/
	grLogical = grInside;
#else  /*__GDELETE_PROP_BORDER__*/
#endif /*__GDELETE_PROP_BORDER__*/

	/* ハンドル取得				*/
	pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW(pDC);

	/* フォントハンドラ確認		*/
	if(hDraw->hFont == NULL) {
		return FALSE;
	}

	hFont = GDSetSimpleFontResource(hDraw, ((GTextBox *)pSelf)->usFontID);

	/* フォントスケール取得		*/
	if(((GFontHandle *)hDraw->hFont)->nAttributeType == ATTR_TYPE_GFONTSTRUCT) {
		if(((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucXScale > 0) {
			nXScale = ((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucXScale;
		}
		if(((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucYScale > 0) {
			nYScale = ((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucYScale;
		}
	}

	/* マージン調整				*/
	GRDuplicateRect(&grLogical, &grPhysical);
	grPhysical.nXmin = (short)(grPhysical.nXmin + pCaption->nLeftMargin  );
	grPhysical.nXmax = (short)(grPhysical.nXmax - pCaption->nRightMargin );
	grPhysical.nYmin = (short)(grPhysical.nYmin + pCaption->nTopMargin	 );
	grPhysical.nYmax = (short)(grPhysical.nYmax - pCaption->nBottomMargin);
	if(grPhysical.nXmin > grPhysical.nXmax) {
		GFReleaseFont(hFont);
		return FALSE;
	}
	if(grPhysical.nYmin > grPhysical.nYmax) {
		GFReleaseFont(hFont);
		return FALSE;
	}

	/* １文字の高さを取得する	*/
	nHeight = (short)(GDGetCharHeight(hDraw, (short)'A') * nYScale);

	/* スペースの文字幅を取得する */
	nSpaceWidth = GDGetCharWidth(hDraw, (short)' ');

	switch(pCaption->ucVPosition) {
		default:
		case GCAPTION_POS_TOP:
			nOffsetY = 0;
			break;
		case GCAPTION_POS_CENTER:
			nOffsetY = (short)(((grPhysical.nYmax - grPhysical.nYmin + 1) - nHeight) / 2);
			break;
		case GCAPTION_POS_BOTTOM:
			nOffsetY = (short)((grPhysical.nYmax - grPhysical.nYmin + 1) - nHeight);
			break;
	}

	/* ペン位置(hDraw->gptPenPosition.nX)を移動	*/
	GDMoveTo(hDraw, (short)grPhysical.nXmin, (short)(grPhysical.nYmin + nOffsetY));

	/* 文字数分、ペン位置を移動					*/
	sizeInfo.pcChar = pString;
	for(;;) {
		if(gftFunctionTable.fpGPIGetFontSizeInfo(hDraw->hFont, &sizeInfo)) {
			if(*sizeInfo.pcNextChar == (GTCHAR)'\0') {
				break;
			}

			/* 文字列ポインタを次に進める */
			sizeInfo.pcChar = sizeInfo.pcNextChar;

			/* ペン位置を文字幅だけ進める */
			nWidth = sizeInfo.nWidth - (sizeInfo.nLeftMargin + sizeInfo.nRightMargin);
			hDraw->gptPenPosition.nX = hDraw->gptPenPosition.nX + (nWidth * nXScale);
		}
		else {
			sizeInfo.pcChar++;
		}
	}
	GFReleaseFont(hFont);

	/* 末尾文字の表示位置を算出					*/
	nWidth = sizeInfo.nWidth - (sizeInfo.nLeftMargin + sizeInfo.nRightMargin);
	grCharRect.nXmin = hDraw->gptPenPosition.nX;
	grCharRect.nYmin = hDraw->gptPenPosition.nY;
	grCharRect.nXmax = grCharRect.nXmin + (nWidth * nXScale) - 1
							+ (nSpaceWidth * nXScale);	/* 横方向は最後にカレット分としてもう１文字分の	*/
	grCharRect.nYmax = grCharRect.nYmin + nHeight - 1;	/* 幅を追加する。拡張テキストボックスはGPI側で	*/
														/* カレット表示をするようにしたのでカレット幅が	*/
														/* ここでは分からない為。文字幅を超えるカレット	*/
														/* は使用できない旨、GPIShowCarretの仕様制限と	*/
														/* する											*/
	gpRight.nX = grCharRect.nXmax;
	gpRight.nY = grCharRect.nYmax;

	if(!GRInceptRect(&grPhysical, &grCharRect, pClipRect)) {	/* 範囲外	*/
		return 0;
	}
	else if(!GRPointInRect(&gpRight, &grPhysical)) {			/* 交差		*/
		return 1;
	}
	else {														/* 範囲内	*/
		return 2;
	}
}

/*
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usCharCode;	:文字コード
 *						(i)unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						文字コードとして1バイト分の文字がusCharCodeに
 *						設定されている場合には、半角文字として処理し
 *						2バイト分の文字が設定されている場合には全角文字として
 *						処理する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *							   Y.Myoi	   				 (2006.03.21)
 *										-	Unicode時文字列長チェックがなかった不具合を修正
 *
 *						1.64('07.06.21)	K.Hara
 *							- キャプション文字列の最後尾に入力する場合に、
 *							  以下の条件がそろえば、入力文字のみ描画する
 *							  よう、最適化を実施
 *							  <条件>
 *								・左寄せ
 *								・改行なし
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- AddRefreshRectをコールする際、自コントロール以下の
 *							  再描画を無い固定としていたため、条件(背景塗りつぶしなし)
 *							  によって文字が消されない不具合を修正
 *
 */
void GTextBox_Char( void * pSelf, unsigned short usCharCode, unsigned long ulStatus )
{
	GTCHAR buf[3];
	int		fTail = FALSE;
	GRect	grBounds;
	unsigned char ucDirection	= 0;	/*	文字の読み方向 左 to 右 */
	unsigned char ucHCaptionPos	= 0;	/*	Caption 横位置 */
	int iIndex;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef _UNICODE 
	/* 文字列長チェック(MBCS) */
	if( ((usCharCode & 0xFF00) == 0) && _gtslen( ((GTextBox*)pSelf)->pString ) > ((GTextBox*)pSelf)->ulLimitLength - 1 ){
		return;
	}else if( ((usCharCode & 0xFF00) != 0) && _gtslen( ((GTextBox*)pSelf)->pString ) > ((GTextBox*)pSelf)->ulLimitLength - 2 ){
		return;
	}
#else
	/* 文字列長チェック(Unicode) */
	if( _gtslen( ((GTextBox*)pSelf)->pString ) > ((GTextBox*)pSelf)->ulLimitLength - 1 ){
		return;
	}
#endif

	if( GWGetVmt( GTextBox_VMT, pSelf)->ConfirmCharacter( pSelf, usCharCode ) == FALSE ){
		return;
	}

	/* if( ((GTextBox*)pSelf)->ulCaretPos == strlen( ((GTextBox*)pSelf)->pString ) ){ */
	if( ((GTextBox*)pSelf)->ulCaretPos == _gtslen( ((GTextBox*)pSelf)->pString ) ){
		fTail = TRUE;
		/*  2004.09.09 ビッグエンディアン時半角設定できない不具合対応>> */
		/* memcpy( buf,&usCharCode, 2 ); */
		if((usCharCode & 0xFF00) == 0){
			buf[0] = (GTCHAR)usCharCode;
			buf[1] = '\0';
		}else if((usCharCode & 0xFF00) != 0){
			memcpy( buf,&usCharCode, 2 );
			buf[2] = '\0';
		}
		/*  2004.09.09 ビッグエンディアン時半角設定できない不具合対応<< */
#ifdef _UNICODE
		memcpy( buf,&usCharCode, 2 );	/*  2004.09.09 ビッグエンディアン時半角設定できない不具合対応 */
		buf[1] = '\0';
		_gtscat( ((GTextBox*)pSelf)->pString,buf );
		((GTextBox*)pSelf)->ulCaretPos++;
#else
		/* buf[2] = '\0'; */			/*  2004.09.09 ビッグエンディアン時半角設定できない不具合対応 */

		/* strcat( ((GTextBox*)pSelf)->pString,buf ); */
		_gtscat( ((GTextBox*)pSelf)->pString,buf );
		if( (usCharCode & 0xFF00) == 0){
			((GTextBox*)pSelf)->ulCaretPos++;
		}else if( (usCharCode & 0xFF00) != 0){
			((GTextBox*)pSelf)->ulCaretPos+=2;
		}
#endif
	}else{
		/* strcpy( ((GTextBox*)pSelf)->pSubString,&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] ); */
		_gtscpy( ((GTextBox*)pSelf)->pSubString,&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
#ifdef _UNICODE
		((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] = (GTCHAR)usCharCode;
		_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+1],((GTextBox*)pSelf)->pSubString );
		((GTextBox*)pSelf)->ulCaretPos++;
#else
		if( (usCharCode & 0xFF00) == 0 ){
			((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] = (char)usCharCode;
			/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+1],((GTextBox*)pSelf)->pSubString ); */
			_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+1],((GTextBox*)pSelf)->pSubString );
			((GTextBox*)pSelf)->ulCaretPos++;
		}else if( (usCharCode & 0xFF00) != 0 ){
			/* memcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],&usCharCode,2); */
			memcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],&usCharCode,2*sizeof(GTCHAR));
			/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+2],((GTextBox*)pSelf)->pSubString ); */
			_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+2],((GTextBox*)pSelf)->pSubString );
			((GTextBox*)pSelf)->ulCaretPos+=2;
		}
#endif
	}

	/* 以下の条件に合致する場合のみ、入力された文字の範囲のみ再描画	*/
	/* を行い描画高速化を図る。										*/
	
	/* 文字の読み3方向*/
	ucDirection = (unsigned char)GRCLoadFont( ((GTextBox*)pSelf)->usFontID )->ucDirection;
	ucHCaptionPos = ((GTextBox *)pSelf)->gcCaption.ucHPosition;
	if( ucDirection == GFONTATTR_RDIRECTION_R_TO_L){
		switch( ucHCaptionPos ){
		case GCAPTION_POS_LEFT:
			ucHCaptionPos = GCAPTION_POS_RIGHT;
			break;
		case GCAPTION_POS_RIGHT:
			ucHCaptionPos = GCAPTION_POS_LEFT;
			break;
		default:
			ucHCaptionPos = GCAPTION_POS_CENTER;
		}
	}
	if( ucHCaptionPos == GCAPTION_POS_LEFT &&								/* 左寄せで、			*/
	   !GTextBox_CheckLineFeed(pSelf) &&									/* 改行なしで、			*/
	   fTail) {																/* 末尾に追加ならば		*/
		short	nStatus;

		/* 末尾に追加した文字の表示位置を計算			*/
		if( GWGetVmt( GTextBox_VMT, pSelf)->GetPasswordStatus( pSelf ) == TRUE )
		{
			/* パスワード入力ならば文字をアスタリスクに置き換えて算出	*/
			GWDC *	pDC;		/**/
			HGDRAW	hDraw;		/**/
			int		nLength;	/**/

			pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());	/*					*/
			hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);					/* 描画ハンドル取得	*/
			nLength = GDGetStringLength( hDraw, ((GTextBox*)pSelf)->pString );	/* 文字数取得		*/
			for( iIndex = 0; iIndex < nLength; iIndex++ )
			{
				((GTextBox*)pSelf)->pSubString[iIndex] = '*';
			}
			((GTextBox*)pSelf)->pSubString[iIndex] = '\0';
		}else{
			/* パスワード入力でなければそのままで算出					*/
			_gtscpy(((GTextBox*)pSelf)->pSubString,((GTextBox*)pSelf)->pString);
		}

		nStatus = GTextBox_GetDrawPos(pSelf, ((GTextBox *)pSelf)->pSubString, &grBounds);
		if(nStatus == 0) {
			if(GWGetVmt(GTextBox_VMT, pSelf)->GetFocusEffect(pSelf) == GFOCUS_EFFECT_CURSOR) {
				/* カーソル表示ありならば、入力文字がコントロール範囲外	*/
				/* になる場合は、文字列の表示位置をずらし、入力文字が	*/
				/* 範囲の右端になるようにするために、従来どおり全文字	*/
				/* 再描画する											*/
				/* （従来処理実行）										*/
			}
			else {
				/* カーソル表示なしならば、入力文字がコントロール範囲外	*/
				/* になる場合は、表示しない								*/
				return;
			}
		}
		else if(nStatus == 2 || GWGetVmt(GTextBox_VMT, pSelf)->GetFocusEffect(pSelf) != GFOCUS_EFFECT_CURSOR) {
			GWGetVmt(GTextBox_VMT, pSelf)->AddRefreshRect(pSelf, &grBounds,
					GWGetVmt(GTextBox_VMT, pSelf)->CheckBGEraseStatus(pSelf, GWGetVmt(GTextBox_VMT, pSelf)->CheckStyle(pSelf),
																			 GWGetVmt(GTextBox_VMT, pSelf)->CheckStyle(pSelf)));
			return;
		}
	}

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						キーイベントを消費しない場合にはFALSEを、
 *						消費する場合にはTRUEを返す。
 *						対応しているキーコードは以下の通りである。
 *							GK_BACKSPACE:	1文字戻る(消去あり)
 *							GK_LEFT:		1文字戻る(消去無し)
 *							GK_RIGHT		1文字進む(消去無し)
 *							GK_DELETE		1文字消去
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *						2007.02.26	K. Hara
 *						- 継承元(GControl_KeyPress)の戻り値を判定していなかった
 *						  ため、フォーカス移動等が正常動作していなかった。
 *						  戻り値を判定するように変更。
 *
 *						1.64('07.06.16)	K. Hara
 *						- 本関数内で未処理なコードが来ても再描画を行っていた
 *						  必要なときのみ再描画処理をおこなうように修正
 *
 *						1.64('07.06.21)	K.Hara
 *							- キャプション文字列の最後尾を削除する場合に、
 *							  以下の条件がそろえば、削除文字のみ描画する
 *							  よう、最適化を実施
 *							  <条件>
 *								・左寄せ
 *								・改行なし
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- AddRefreshRectをコールする際、自コントロール以下の
 *							  再描画を無い固定としていたため、条件(背景塗りつぶしなし)
 *							  によって文字が消されない不具合を修正
 */
long GTextBox_KeyPress( void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	GTCHAR *pChar;
	HGFONT hFont;
	HGDRAW hDraw;
	GWDC *pDC = GWGetVmt( GScreen_VMT, GWGetScreen())->GetWDC( GWGetScreen() );
	short	fRedraw = TRUE;
	short	fTail = FALSE;
	GRect	grBounds;
	unsigned char ucDirection	= 0;	/*	文字の読み方向 左 to 右*/
	unsigned char ucHCaptionPos	= 0;	/*	Caption 横位置 */
	int iIndex = 0;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GTextBox*)pSelf)->usFontID );
	
	switch(usKeyCode){
		case GK_BACKSPACE:	/* １文字戻る */
			GDMZeroClear( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->ulLimitLength + 1 );
			/* 先頭以外の場合は1文字戻る */
			if( ((GTextBox*)pSelf)->ulCaretPos > 0 ){
				/* 消去処理 */
				/* if( strlen( ((GTextBox*)pSelf)->pString ) <= ((GTextBox*)pSelf)->ulCaretPos ){ */
				if( _gtslen( ((GTextBox*)pSelf)->pString ) <= ((GTextBox*)pSelf)->ulCaretPos ){
					fTail = TRUE;
					/* 削除前の文字列をpSubStringに保持	*/
					_gtscpy(((GTextBox *)pSelf)->pSubString, ((GTextBox *)pSelf)->pString);
					//一つ前が改行なら２つ消す
					if( (((GTextBox*)pSelf)->ulCaretPos >= 2)&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-2] == '\r')&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-1] == '\n') ){
						pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
										/* &((GTextBox*)pSelf)->pString[strlen( ((GTextBox*)pSelf)->pString )] ); */
										&((GTextBox*)pSelf)->pString[_gtslen( ((GTextBox*)pSelf)->pString )] );
						*pChar = '\0';
						/* ((GTextBox*)pSelf)->ulCaretPos = strlen( ((GTextBox*)pSelf)->pString ); */
						((GTextBox*)pSelf)->ulCaretPos = _gtslen( ((GTextBox*)pSelf)->pString );

					}

					pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
									/* &((GTextBox*)pSelf)->pString[strlen( ((GTextBox*)pSelf)->pString )] ); */
									&((GTextBox*)pSelf)->pString[_gtslen( ((GTextBox*)pSelf)->pString )] );
					*pChar = '\0';
					/* ((GTextBox*)pSelf)->ulCaretPos = strlen( ((GTextBox*)pSelf)->pString ); */
					((GTextBox*)pSelf)->ulCaretPos = _gtslen( ((GTextBox*)pSelf)->pString );
				}else{
					/* strcpy( ((GTextBox*)pSelf)->pSubString,&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] ); */
					_gtscpy( ((GTextBox*)pSelf)->pSubString,&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
					//一つ前が改行なら２つ消す
					if( (((GTextBox*)pSelf)->ulCaretPos >= 2)&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-2] == '\r')&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-1] == '\n') ){
						pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
										&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
	#ifdef _UNICODE
						((GTextBox*)pSelf)->ulCaretPos--;	
	#else
						((GTextBox*)pSelf)->ulCaretPos-= (&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] - pChar);
	#endif
						/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString ); */
						_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString );

					}
					pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
									&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
#ifdef _UNICODE
					((GTextBox*)pSelf)->ulCaretPos--;	
#else
					((GTextBox*)pSelf)->ulCaretPos-= (&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] - pChar);
#endif
					/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString ); */
					_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString );
				}
			}
			break;
		case GK_LEFT:	/* 1文字戻る(消去無し)*/
			/* 先頭以外の場合は1文字戻る */
			if( ((GTextBox*)pSelf)->ulCaretPos > 0 ){
				//一つ前が改行なら２つ戻る
				if( (((GTextBox*)pSelf)->ulCaretPos >= 2)&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-2] == '\r')&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos-1] == '\n') ){
					pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
									&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
	#ifdef _UNICODE
					((GTextBox*)pSelf)->ulCaretPos--;	
	#else
					((GTextBox*)pSelf)->ulCaretPos -= &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] - pChar; 
	#endif
				}
				pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
								&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
#ifdef _UNICODE
				((GTextBox*)pSelf)->ulCaretPos--;	
#else
				((GTextBox*)pSelf)->ulCaretPos -= &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] - pChar; 
#endif
			}
			break;
		case GK_RIGHT:	/* 1文字進む */
			/* 最後以外の場合は1文字進む */
			/* if( ((GTextBox*)pSelf)->ulCaretPos < strlen( ((GTextBox*)pSelf)->pString ) ){ */
			if( ((GTextBox*)pSelf)->ulCaretPos < _gtslen( ((GTextBox*)pSelf)->pString ) ){
				//今が改行なら２つ進む
				if( ((GTextBox*)pSelf)->ulCaretPos+1 < _gtslen( ((GTextBox*)pSelf)->pString )&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] == '\r')&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+1] == '\n') ){
					pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
									&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
	#ifdef _UNICODE
					((GTextBox*)pSelf)->ulCaretPos++;	
	#else
					((GTextBox*)pSelf)->ulCaretPos+= pChar - &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos]; 
	#endif
				}
				pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
								&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
#ifdef _UNICODE
				((GTextBox*)pSelf)->ulCaretPos++;	
#else
				((GTextBox*)pSelf)->ulCaretPos+= pChar - &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos]; 
#endif
			}
			break;
		case GK_DELETE:	/* 1文字消去 */
			GDMZeroClear( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->ulLimitLength + 1 );
			/* カーソル位置の文字を削除する */
			/* if( ((GTextBox*)pSelf)->ulCaretPos < strlen( ((GTextBox*)pSelf)->pString ) ){ */
			if( ((GTextBox*)pSelf)->ulCaretPos < _gtslen( ((GTextBox*)pSelf)->pString ) ){
				//今が改行なら２つ消す
				if( ((GTextBox*)pSelf)->ulCaretPos+1 < _gtslen( ((GTextBox*)pSelf)->pString )&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] == '\r')&&(((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos+1] == '\n') ){
					pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
										&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
					/* strcpy( ((GTextBox*)pSelf)->pSubString,pChar ); */
					_gtscpy( ((GTextBox*)pSelf)->pSubString,pChar );
					/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString ); */
					_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString );
				}
				pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
									&((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos] );
				/* strcpy( ((GTextBox*)pSelf)->pSubString,pChar ); */
				_gtscpy( ((GTextBox*)pSelf)->pSubString,pChar );
				/* strcpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString ); */
				_gtscpy( &((GTextBox*)pSelf)->pString[((GTextBox*)pSelf)->ulCaretPos],((GTextBox*)pSelf)->pSubString );
			}
			break;
		default:
			fRedraw = FALSE;
			break;
	}
	GFReleaseFont( hFont );

	if(fRedraw) {
		/* 以下の条件に合致する場合のみ、削除された文字の範囲のみ再描画	*/
		/* を行い描画高速化を図る。										*/

		/* 文字の読み3方向 YangJian 20071017 アラビア語対応*/
		ucDirection = (unsigned char)GRCLoadFont( ((GTextBox*)pSelf)->usFontID )->ucDirection;
		ucHCaptionPos = ((GTextBox *)pSelf)->gcCaption.ucHPosition;
		if( ucDirection == GFONTATTR_RDIRECTION_R_TO_L){
			switch( ucHCaptionPos ){
			case GCAPTION_POS_LEFT:
				ucHCaptionPos = GCAPTION_POS_RIGHT;
				break;
			case GCAPTION_POS_RIGHT:
				ucHCaptionPos = GCAPTION_POS_LEFT;
				break;
			default:
				ucHCaptionPos = GCAPTION_POS_CENTER;
			}
		}
			
		if( ucHCaptionPos == GCAPTION_POS_LEFT && 						/* 左寄せで、			*/
		   !GTextBox_CheckLineFeed(pSelf) &&							/* 改行なしで、			*/
		   fTail) {														/* 末尾を削除ならば		*/
			short	nStatus;

			/* 末尾に追加した文字の表示位置を計算			*/
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetPasswordStatus( pSelf ) == TRUE )
			{
				/* パスワード入力ならば文字をアスタリスクに置き換え	*/
				int		nLength;	/**/

				nLength = GDGetStringLength(hDraw, ((GTextBox*)pSelf)->pSubString);	/* 文字数取得	*/
				for( iIndex = 0; iIndex < nLength; iIndex++ )
				{
					((GTextBox*)pSelf)->pSubString[iIndex] = '*';
				}
				((GTextBox*)pSelf)->pSubString[iIndex] = '\0';
			}

			nStatus = GTextBox_GetDrawPos(pSelf, ((GTextBox *)pSelf)->pSubString, &grBounds);
			if(nStatus == 0) {
				if(GWGetVmt(GTextBox_VMT, pSelf)->GetFocusEffect(pSelf) == GFOCUS_EFFECT_CURSOR) {
					/* カーソル表示ありならば、入力文字がコントロール範囲外	*/
					/* になる場合は、文字列の表示位置をずらし、入力文字が	*/
					/* 範囲の右端になるようにするために、従来どおり全文字	*/
					/* 再描画する											*/
					/* （従来処理実行）										*/
				}
				else {
					/* カーソル表示なしならば、入力文字がコントロール範囲外	*/
					/* になる場合は、表示しない								*/
					fRedraw = FALSE;	/* 以降の処理をキャンセル	*/
				}
			}
			else if(nStatus == 2 || GWGetVmt(GTextBox_VMT, pSelf)->GetFocusEffect(pSelf) != GFOCUS_EFFECT_CURSOR) {
				GWGetVmt(GTextBox_VMT, pSelf)->AddRefreshRect(pSelf, &grBounds,
					GWGetVmt(GTextBox_VMT, pSelf)->CheckBGEraseStatus(pSelf, GWGetVmt(GTextBox_VMT, pSelf)->CheckStyle(pSelf),
																			 GWGetVmt(GTextBox_VMT, pSelf)->CheckStyle(pSelf)));
				fRedraw = FALSE;		/* 以降の処理をキャンセル	*/
			}
		}
	}

	if(fRedraw) {
		/* 再描画領域登録(背景再描画あり) */
		GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
			GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																	   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
		/* アニメーション用キャッシュバッファクリア	*/
		GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
	}

	/* 標準の処理呼出 */
	return GWGetGControlVMT()->KeyPress( (GControl*)pSelf, usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示数値設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GValue gvValue;	:設定値
 *
 *	<return>		:	0:	正常値
 *						GTEXT_ERROR_UNDER_MIN_LIMIT:最小値以下
 *						GTEXT_ERROR_OVER_MAX_LIMIT:最大値以上
 *
 *	<description>	:	テキストボックスに表示する値を設定する。
 *						表示フォーマットにしたがって数値を文字列に変換する。
 *						このとき、最大値と最小値の値をチェックし範囲外の時に
 *						は戻り値にエラーを返す。
 *						なお、エラーチェックを行うのは、
 *							GTEXT_TYPE_SHORT
 *							GTEXT_TYPE_USHORT
 *							GTEXT_TYPE_LONG
 *							GTEXT_TYPE_ULONG
 *						の時に実施する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_SetValue( void* pSelf, GValue gvValue )
{
	short nRet = 0;
	/* char *pFormat; */
	GTCHAR *pFormat;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFormat = GRCLoadString( ((GTextBox*)pSelf)->usFormatID );

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	_gtscpy( ((GTextBox*)pSelf)->pSubString, ((GTextBox*)pSelf)->pString );
#endif
	switch( ((GTextBox*)pSelf)->ucTextType ){
		case GTEXT_TYPE_STRING:
			/* 無処理 */
			break;
		case GTEXT_TYPE_SHORT:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE && 
					gvValue.nValue < ((GTextBox*)pSelf)->gvMinValue.nValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE && 
					gvValue.nValue > ((GTextBox*)pSelf)->gvMaxValue.nValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			/* sprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.nValue ); */
			_sgtprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.nValue );
			break;
		case GTEXT_TYPE_USHORT:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE && 
					gvValue.usValue < ((GTextBox*)pSelf)->gvMinValue.usValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE && 
					gvValue.usValue > ((GTextBox*)pSelf)->gvMaxValue.usValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			/* sprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.usValue ); */
			_sgtprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.usValue );
			break;
		case GTEXT_TYPE_LONG:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE &&
						gvValue.lValue < ((GTextBox*)pSelf)->gvMinValue.lValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE &&
						gvValue.lValue > ((GTextBox*)pSelf)->gvMaxValue.lValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			/* sprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.lValue ); */
			_sgtprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.lValue );
			break;
		case GTEXT_TYPE_ULONG:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf) == TRUE &&
						gvValue.ulValue < ((GTextBox*)pSelf)->gvMinValue.ulValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE && 
						gvValue.ulValue > ((GTextBox*)pSelf)->gvMaxValue.ulValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			/* sprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.ulValue ); */
			_sgtprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.ulValue );
			break;
		case GTEXT_TYPE_FLOAT:
#ifndef PROHIBIT_FLOATING_DECIMAL
			/* 範囲チェックは実施しない */
			/* sprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.fValue ); */
			_sgtprintf( ((GTextBox*)pSelf)->pString, pFormat, gvValue.fValue );
#endif
			break;
	}

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( _gtscmp( ((GTextBox*)pSelf)->pString,((GTextBox*)pSelf)->pSubString ) == 0 ){
		return nRet;
	}
#endif
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
	return nRet;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示数値設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GValue *gvValue;	:値を格納するGValue変数へのポインタ
 *
 *	<return>		:	0:	正常値
 *						GTEXT_ERROR_UNDER_MIN_LIMIT:最小値以下
 *						GTEXT_ERROR_OVER_MAX_LIMIT:最大値以上
 *
 *	<description>	:	テキストボックスに表示している値を取得する。
 *						表示フォーマットにしたがって文字列を数値に変換する。
 *						このとき、最大値と最小値の値をチェックし範囲外の時に
 *						は戻り値にエラーを返す。
 *						なお、エラーチェックを行うのは、
 *							GTEXT_TYPE_SHORT
 *							GTEXT_TYPE_USHORT
 *							GTEXT_TYPE_LONG
 *							GTEXT_TYPE_ULONG
 *						の時に実施する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						gvValueがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short  GTextBox_GetValue( void* pSelf, GValue *gvValue )
{
	short nRet = 0;
	/* char *pFormat; */
	GTCHAR *pFormat;
	/*  2004.08.03 mod by ILC GEN2ALL-35 >> */
	signed int nWork;
	unsigned int usWork;
	/*  2004.08.03 mod by ILC GEN2ALL-35 << */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gvValue == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pFormat = GRCLoadString( ((GTextBox*)pSelf)->usFormatID );

	switch( ((GTextBox*)pSelf)->ucTextType ){
		case GTEXT_TYPE_STRING:
			break;
		case GTEXT_TYPE_SHORT:
			/* sscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->nValue ); */
			/*  2004.08.03 mod by ILC GEN2ALL-35 >> */
			/* _sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->nValue ); */
			_sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &nWork );
			gvValue->nValue = (short)nWork;
			/*  2004.08.03 mod by ILC GEN2ALL-35 << */
			/* if( strlen( ((GTextBox*)pSelf)->pString ) == 0 ){ */
			if( _gtslen( ((GTextBox*)pSelf)->pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE 
					&& gvValue->nValue < ((GTextBox*)pSelf)->gvMinValue.nValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE 
					&& gvValue->nValue > ((GTextBox*)pSelf)->gvMaxValue.nValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			break;
		case GTEXT_TYPE_USHORT:
			/* sscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->usValue ); */
			/*  2004.08.03 mod by ILC GEN2ALL-35 >> */
			/* _sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->usValue ); */
			_sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &usWork );
			gvValue->usValue = (unsigned short)usWork;
			/*  2004.08.03 mod by ILC GEN2ALL-35 << */
			/* if( strlen( ((GTextBox*)pSelf)->pString ) == 0 ){ */
			if( _gtslen( ((GTextBox*)pSelf)->pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE 
				&& gvValue->usValue < ((GTextBox*)pSelf)->gvMinValue.usValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE 
				&& gvValue->usValue > ((GTextBox*)pSelf)->gvMaxValue.usValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			break;
		case GTEXT_TYPE_LONG:
			/* sscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->lValue ); */
			_sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->lValue );
			/* if( strlen( ((GTextBox*)pSelf)->pString ) == 0 ){ */
			if( _gtslen( ((GTextBox*)pSelf)->pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE 
				&& gvValue->lValue < ((GTextBox*)pSelf)->gvMinValue.lValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE 
				&& gvValue->lValue > ((GTextBox*)pSelf)->gvMaxValue.lValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			break;
		case GTEXT_TYPE_ULONG:
			/* sscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->ulValue ); */
			_sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->ulValue );
			/* if( strlen( ((GTextBox*)pSelf)->pString ) == 0 ){ */
			if( _gtslen( ((GTextBox*)pSelf)->pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMinStatus( pSelf ) == TRUE 
				&& gvValue->ulValue < ((GTextBox*)pSelf)->gvMinValue.ulValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetCheckMaxStatus( pSelf ) == TRUE 
				&& gvValue->ulValue > ((GTextBox*)pSelf)->gvMaxValue.ulValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif/* __GDELETE_PROP_RANGE__ */
			break;
		case GTEXT_TYPE_FLOAT:
#ifndef PROHIBIT_FLOATING_DECIMAL
			/* sscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->fValue ); */
			_sgtscanf( ((GTextBox*)pSelf)->pString, pFormat, &gvValue->fValue );
#endif
			break;
	}
	return nRet;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示バッファ設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long ulBufferSize;	:バッファサイズ
 *						(i)char *pStringBuffer; :文字列バッファ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	表示バッファを設定する。
 *						pStringBufferがNULLの場合は、内部的にメモリを確保する。
 *						文字列バッファが指定してある場合は、そのバッファを
 *						設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *						pStringBufferがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
/* short GTextBox_SetStringBuffer( void* pSelf, unsigned long ulBufferSize, char *pStringBuffer ) */
short GTextBox_SetStringBuffer( void* pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer )
{
	/* char *pBuffer; */
	GTCHAR *pBuffer;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pStringBuffer == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return FALSE; */
/* 	} */
/* #endif */

	if( pStringBuffer == NULL ){
/* 		pBuffer = (char*)malloc( sizeof(char) * ( ulBufferSize + 1) ); */
		/* pBuffer = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(char) * (ulBufferSize + 1) ); */
		pBuffer = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (ulBufferSize + 1) );
		if( pBuffer == NULL ) return FALSE;
		/* memset( pBuffer, 0, sizeof(char) * ulBufferSize ); */
		GDMZeroClear( pBuffer, sizeof(GTCHAR) * ulBufferSize );
	}else{
		pBuffer = pStringBuffer;
	}
	/* memcpy( pBuffer, ((GTextBox*)pSelf)->pString, min( ((GTextBox*)pSelf)->ulLimitLength, ulBufferSize ) ); */
	memcpy( pBuffer, ((GTextBox*)pSelf)->pString, sizeof(GTCHAR)*min( ((GTextBox*)pSelf)->ulLimitLength, ulBufferSize ) );

	if( ((GTextBox*)pSelf)->fUserBuffer == FALSE ){
		if( ((GTextBox*)pSelf)->pString != NULL ){
/* 			free( ((GTextBox*)pSelf)->pString ); */
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GTextBox*)pSelf)->pString );
		}
	}

	if( pStringBuffer != NULL )
		((GTextBox*)pSelf)->fUserBuffer = TRUE;
	else
		((GTextBox*)pSelf)->fUserBuffer = FALSE;

	((GTextBox*)pSelf)->pString = pBuffer;

	if( ((GTextBox*)pSelf)->pSubString != NULL ){
/* 		free( ((GTextBox*)pSelf)->pSubString ); */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GTextBox*)pSelf)->pSubString );
	}
/* 	((GTextBox*)pSelf)->pSubString = (char*)malloc( sizeof(char) * ( ulBufferSize + 1 ) ); */
	/* ((GTextBox*)pSelf)->pSubString = (char*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(char) * ( ulBufferSize + 1 ) ); */
	/*  浮動小数禁止対応 >> */
	/* ((GTextBox*)pSelf)->pSubString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * ((unsigned long)ceil(ulBufferSize*1.5)+1) ); */
	((GTextBox*)pSelf)->pSubString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (ulBufferSize + ( (ulBufferSize + 1 ) / 2 ) + 1));
	/*  浮動小数禁止対応 << */
	if( ((GTextBox*)pSelf)->pSubString == NULL ){
		if( ((GTextBox*)pSelf)->fUserBuffer == FALSE && ((GTextBox*)pSelf)->pString != NULL ){
/* 			free( ((GTextBox*)pSelf)->pString ); */
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GTextBox*)pSelf)->pString );
		}
		return FALSE;
	}
	
	/* memset( ((GTextBox*)pSelf)->pSubString, 0, sizeof(char) * ulBufferSize ); */
	GDMZeroClear( ((GTextBox*)pSelf)->pSubString, sizeof(GTCHAR) * ulBufferSize );

	((GTextBox*)pSelf)->ulLimitLength = ulBufferSize;
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示バッファ取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned long *ulBufferSize;	:バッファサイズを
 *														 格納する変数への
 *														 ポインタ
 *
 *	<return>		:	表示バッファのアドレス
 *
 *	<description>	:	表示バッファを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 *						ulBufferSizeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
/* char* GTextBox_GetStringBuffer( void* pSelf, unsigned long *ulBufferSize  ) */
GTCHAR* GTextBox_GetStringBuffer( void* pSelf, unsigned long *ulBufferSize  )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ulBufferSize == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	*ulBufferSize = ((GTextBox*)pSelf)->ulLimitLength;
	return ((GTextBox*)pSelf)->pString;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字コード確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usCharCode;	:確認する文字コード
 *
 *	<return>		:	FALSE:	入力不可
 *						TRUE:	入力可
 *
 *	<description>	:	指定文字コードが入力可能文字か確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GTextBox_ConfirmCharacter( void* pSelf, unsigned short usCharCode )
{
#ifdef _UNICODE
	GTCHAR szNumber[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
	GTCHAR szSmallLetter[]={0x0061,0x0062,0x0063,0x0064,0x0065,0x0066,0x0067,0x0068,0x0069,0x006A,0x006B,0x006C,0x006D,0x006E,0x006F,0x0070,0x0071,0x0072,0x0073,0x0074,0x0075,0x0076,0x0077,0x0078,0x0079,0x007A,0x0000};
	GTCHAR szLargeLetter[]={0x0041,0x0042,0x0043,0x0044,0x0045,0x0046,0x0047,0x0048,0x0049,0x004A,0x004B,0x004C,0x004D,0x004E,0x004F,0x0050,0x0051,0x0052,0x0053,0x0054,0x0055,0x0056,0x0057,0x0058,0x0059,0x005A,0x0000};
	GTCHAR szSymbolLetter[]={0x0020,0x0021,0x0022,0x0023,0x0024,0x0025,0x0026,0x0027,0x0028,0x0029,0x002A,0x002B,0x002C,0x002D,0x002E,0x002F,0x003A,0x003B,0x003C,0x003D,0x003E,0x003F,0x0040,0x005B,0x005C,0x005D,0x005E,0x005F,0x0060,0x007B,0x007C,0x007D,0x007E,0x0000};
	GTCHAR szUnsignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
	GTCHAR szSignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x002D,0x0000};
	GTCHAR szFloatLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x002D,0x002E,0x0000};
#else
	char szNumber[]="0123456789";
	char szSmallLetter[]="abcdefghijklmnopqrstuvwxyz";
	char szLargeLetter[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char szSymbolLetter[]=" !\"#$%&'()-=^~|@`[{;+:*]},<.>/?\\_";
	char szUnsignedLetter[]="0123456789";
	char szSignedLetter[]="0123456789-";
	char szFloatLetter[]="0123456789-.";
#endif

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GWGetVmt( GTextBox_VMT, pSelf)->IsSameness( pSelf, ( char )usCharCode ) == TRUE ){
		return TRUE;	
	}

	switch( GWGetVmt( GTextBox_VMT, pSelf)->GetTextType( pSelf ) ){
		case GTEXT_TYPE_STRING:	/* 文字列 */
			if( GWGetVmt( GTextBox_VMT, pSelf)->GetRefuseInputNumberStatus( pSelf ) == TRUE ){
				/* if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, "0123456789") == TRUE ) */
				if( (( usCharCode & 0xFF00) == 0 ) && GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, szNumber) == TRUE )
					return FALSE;
			}

			if( GWGetVmt( GTextBox_VMT, pSelf)->GetRefuseInputSmallLetterStatus( pSelf ) == TRUE ){
				/* if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, "abcdefghijklmnopqrstuvwxyz") == TRUE ) */
				if( (( usCharCode & 0xFF00) == 0 ) && GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, szSmallLetter) == TRUE )
					return FALSE;
			}

			if( GWGetVmt( GTextBox_VMT, pSelf)->GetRefuseInputCapitalLetterStatus( pSelf ) == TRUE ){
				/* if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == TRUE ) */
				if( (( usCharCode & 0xFF00) == 0 ) && GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, szLargeLetter) == TRUE )
					return FALSE;
			}

			if( GWGetVmt( GTextBox_VMT, pSelf)->GetRefuseInputSymbolLetterStatus( pSelf ) == TRUE ){
				/* if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, " !\"#$%&'()-=^~|@`[{;+:*]},<.>/?\\_") == TRUE ) */
				if( (( usCharCode & 0xFF00) == 0 ) && GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf,  (char)usCharCode, szSymbolLetter) == TRUE )
					return FALSE;
			}

			if( GWGetVmt( GTextBox_VMT, pSelf)->GetRefuseInputFullLetterStatus( pSelf ) == TRUE ){
				if( ( usCharCode & 0xFF00) != 0 ) 
					return FALSE;
			}
			break;
		case GTEXT_TYPE_SHORT:	/* short	*/
		case GTEXT_TYPE_LONG:	/* long		*/
			if( (( usCharCode & 0xFF00) != 0 ) || GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf, (char)usCharCode, 
							/* "0123456789-") == FALSE ){ */
							szSignedLetter) == FALSE ){
				return FALSE;
			}
			break;
		case GTEXT_TYPE_USHORT:	/* unsigned short */
		case GTEXT_TYPE_ULONG:	/* unsigned long */
			if( (( usCharCode & 0xFF00) != 0 ) || GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf, (char)usCharCode, 
							/* "0123456789") == FALSE ){ */
							szUnsignedLetter) == FALSE ){
				return FALSE;
			}
			break;
		case GTEXT_TYPE_FLOAT:	/* float */
			if( (( usCharCode & 0xFF00) != 0 ) || GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf, (char)usCharCode, 
							/* "0123456789-.") == FALSE ){ */
							szFloatLetter) == FALSE ){
				return FALSE;
			}
			break;
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字コードの検索
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)char c;		:確認する文字コード
 *						(i)char* search;:検索文字
 *
 *	<return>		:	FALSE:	指定文字は検索文字には存在しない
 *						TRUE:	指定文字は検索文字には存在する
 *
 *	<description>	:	指定文字コードが検索文字に存在するか確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						searchがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
/* short GTextBox_FindCharacter( void* pSelf, char c, char* search ) */
short GTextBox_FindCharacter( void* pSelf, GTCHAR c, GTCHAR* search )
{
	long l;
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
	if (search == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* lLen = strlen(search); */
	lLen = _gtslen(search);

	for( l = 0; l < lLen; l++ ){
		if( search[l] == c ) return TRUE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示用文字列の作成
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示中の文字列をコンマつきに変換する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_CreateCommaString( void *pSelf )
{
	/* char cTemp; */
	GTCHAR cTemp;
	short nStart,nEnd;
	long l,lLen,lPos,nCount;
#ifdef _UNICODE
	GTCHAR szUnsignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
#else
	char szUnsignedLetter[]="0123456789";
#endif
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 文字列およびfloatの場合は、実施しない。 */
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetTextType( pSelf ) == GTEXT_TYPE_STRING 
			|| GWGetVmt( GTextBox_VMT, pSelf)->GetTextType( pSelf ) == GTEXT_TYPE_FLOAT ){
		/* pSubStringが不定値になるので、pStringをコピーする */
		_gtscpy(((GTextBox *)pSelf)->pSubString, ((GTextBox *)pSelf)->pString );
		return;
	}
	
	/*
	 * <方針>
	 * 文字列を解析して正しい位置にカンマをつけるのは難しいため、下から
	 * 3文字(3バイト)ずつを区切りとしてカンマをつける。
	 * ただし、数値が見つかった位置から開始し、数値以外の文字が見つかった
	 * 時点で終了とする。
	 */
	 nCount = 0;
	 lPos = 0;
	 nStart = nEnd = FALSE;
	 /* lLen = strlen( ((GTextBox*)pSelf)->pString ); */
	 lLen = _gtslen( ((GTextBox*)pSelf)->pString );
	 for( l = lLen - 1; l >= 0; l-- ){
		/* if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf, (char)((GTextBox*)pSelf)->pString[l], "0123456789") == TRUE  */
		if( GWGetVmt( GTextBox_VMT, pSelf)->FindCharacter( pSelf, (char)((GTextBox*)pSelf)->pString[l], szUnsignedLetter) == TRUE 
													&& nEnd == FALSE ){
			if( nStart == FALSE ){
				nStart = TRUE;
			}

			/* カンマをつける桁か確認 */
			if( nCount == 3 ){
				((GTextBox*)pSelf)->pSubString[lPos++]=',';
				nCount = 0;
			}
			/* 文字コピー */
			((GTextBox*)pSelf)->pSubString[lPos++]=((GTextBox*)pSelf)->pString[l];
			nCount++;
		}else{
			/* 既に数値文字が開始している場合は、終了する */
			if( nStart == TRUE ){
				nEnd = TRUE;
			}
			/* 文字コピー */
			((GTextBox*)pSelf)->pSubString[lPos++] = ((GTextBox*)pSelf)->pString[l];
		}
	}

	 /*  入替 */
	 for( l = 0, lPos -=1; l < lPos; l++, lPos-- ){
		cTemp = ((GTextBox*)pSelf)->pSubString[l];
		((GTextBox*)pSelf)->pSubString[l] = ((GTextBox*)pSelf)->pSubString[lPos];
		((GTextBox*)pSelf)->pSubString[lPos] = cTemp;
	 }

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:フォーカスあり/なしの状態
 *												FALSE:	フォーカスなし
 *												TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 */
void GTextBox_SetFocusStatus( void *pSelf, short fStatus )
{
	GColor gcBefore, gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetVmt( GTextBox_VMT, pSelf)->GetFocusStatus( pSelf ) == fStatus ){
		return;
	}
#endif
	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	GWGetVmt( GTextBox_VMT, pSelf)->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GColor ucBeforeColor;	:変更前の背景色
 *						(i)GColor ucAfterColor;		:変更後の背景色
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景色の変化から背景の再描画状態を取得する。
 */
short GTextBox_CheckBGEraseStatus( void *pSelf, GColor ucBeforeColor, GColor ucAfterColor )
{
	if( ucAfterColor == -1 ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景塗り潰し状態設定
 *
 *	<parameter>		:	(i)void *pSelf;
 *						(i)short nBackGroundPattern;	:背景の塗り潰し状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景色の塗り潰し状態を設定する。
 *						対応する塗り潰し状態はNO_DRAWとFILL_BACK_COLOR
 */
void GTextBox_SetBackGroundPattern( void *pSelf, short nBackGroundPattern )
{
	GColor gcBefore, gcAfter;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GTextBox*)pSelf)->nBackGroundPattern == nBackGroundPattern ){
		return;
	}
#endif

	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	((GTextBox*)pSelf)->nBackGroundPattern = nBackGroundPattern;	
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景塗り潰し取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	背景の塗り潰し状態
 *							NO_DRAW:塗り潰しなし
 *							FILL_BACK_COLOR:背景塗り潰し
 *
 *	<description>	:	背景色の塗り潰し状態を設定する。
 *						対応する塗り潰し状態はNO_DRAWよFILL_BACK_COLOR
 */
short GTextBox_GetBackGroundPattern( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->nBackGroundPattern;
}


#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned char ucFocusEffect;	
 *													:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_NON:			効果なし
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GTextBox_SetFocusEffect( void *pSelf, unsigned char ucFocusEffect )
{
	GColor gcBefore, gcAfter;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GTextBox*)pSelf)->ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif

	gcBefore = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );
	((GTextBox*)pSelf)->ucFocusEffect = ucFocusEffect;	
	gcAfter = GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GTextBox_VMT, pSelf)->CleanImageData( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_NON:			効果なし
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GTextBox_GetFocusEffect( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GTextBox*)pSelf)->ucFocusEffect;
}
#endif/* __GDELETE_PROP_FOCUS__ */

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
short GTextBox_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	GPoint gptSize;

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GTextBox*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GTextBox_VMT, pSelf)->GetClientRect( pSelf, &grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID, 
								((GTextBox*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GTextBox*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	gptSize = GDGetStringSize( hDraw, ((GTextBox*)pSelf)->pString  );
	if( grInside.nXmax - grInside.nXmin + 1 - ( ((GTextBox*)pSelf)->gcCaption.nLeftMargin + ((GTextBox*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grInside.nYmax - grInside.nYmin + 1 - ( ((GTextBox*)pSelf)->gcCaption.nTopMargin + ((GTextBox*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif/* __GDELETE_PROP_SCROLL__ */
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
short GTextBox_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	short nStringWidth,nAreaWidth;

	if( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GTextBox*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GTextBox_VMT, pSelf)->GetClientRect( pSelf, &grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID, 
								((GTextBox*)pSelf)->usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, ((GTextBox*)pSelf)->usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */
	nStringWidth = GDGetStringWidth( hDraw, ((GTextBox*)pSelf)->pString  );
	nAreaWidth = (short)((grInside.nXmax - grInside.nXmin + 1) - ( ((GTextBox*)pSelf)->gcCaption.nLeftMargin + ((GTextBox*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GTextBox*)pSelf)->gcCaption.ucHPosition ){
			case GCAPTION_POS_LEFT:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nStringWidth ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_CENTER:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nStringWidth / 2 + nAreaWidth / 2  ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_RIGHT:
				if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth ){
					nRet = TRUE;
				}
				break;
		}

	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif/* __GDELETE_PROP_SCROLL__ */
	return nRet;
}

/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/22)	
 *
 *	<summary>		:	チェック入力可能文字の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	チェック文字列
 
 *
 *	<description>	:   チェック入力可能文字の取得
 */
GTCHAR *GTextBox_GetCheckLetter( void *pSelf )
{
	GTCHAR *pLetter = GRCLoadString( ( ( GTextBox* )pSelf )->usInputStringID );
	return pLetter;
}

/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/22)	
 *
 *	<summary>		:	チェック入力可能文字と入力文字同じですか
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	false: 同じではない
 *                      true : 同じです
 *
 *	<description>	:   チェック入力可能文字と入力文字同じですか
 */
short GTextBox_IsSameness( void *pSelf, char usInputLetter )
{
	int iLength;
	int nIndex;
	GTCHAR *pCheckLetter = GWGetVmt( GTextBox_VMT, pSelf)->GetCheckLetter( pSelf );
	if( pCheckLetter != NULL )
	{
		iLength = _gtslen( pCheckLetter );
		for( nIndex = 0; nIndex < iLength; nIndex++ )
		{
			if( usInputLetter == pCheckLetter[nIndex] )
			{
				return TRUE;
			}
		}
		if(nIndex == iLength)
		{
			return FALSE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  2.00  関数作成	(2007/10/31)	
 *
 *	<summary>		:	カーソルを位置設定する
 *
 *	<parameter>		:	(i)void *pSelf: オブジェクト
 *						(i)unsigned short usPos: カーソル位置
 *
 *	<return>		:	なし
 *                      
 *
 *	<description>	:   カーソルを位置設定する
 */
void GTextBox_SetCursorPosition( void *pSelf, unsigned short usPos )
{
	
	GWDC *pDC ;
	HGDRAW hDraw;
	GTCHAR *pChar;
	unsigned short i;
	long j;
	unsigned short usCaretPosNow = 0;
	long lStrLength;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	
	pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );
		
	lStrLength = GDGetStringLength( hDraw, ((GTextBox*)pSelf)->pString );
	
	if (  lStrLength > usPos ) {

		for( i = 0; i < usPos; i++){
			pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
				&((GTextBox*)pSelf)->pString[usCaretPosNow] );
			usCaretPosNow = pChar -	&((GTextBox*)pSelf)->pString[0];
			
		}
		((GTextBox*)pSelf)->ulCaretPos = usCaretPosNow;
	}

	else {
		for( j=0; j<lStrLength;j++){
			pChar = GDGetNextChar( hDraw, ((GTextBox*)pSelf)->pString, 
				&((GTextBox*)pSelf)->pString[usCaretPosNow] );
			usCaretPosNow = pChar -	&((GTextBox*)pSelf)->pString[0];
		}
		((GTextBox*)pSelf)->ulCaretPos = usCaretPosNow;//&m_pString[lStrLength] - &m_pString[0] ;
	}

	GWGetVmt( GTextBox_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
				GWGetVmt( GTextBox_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ),
																		   GWGetVmt( GTextBox_VMT, pSelf)->CheckStyle( pSelf ) ) );

}

/*
 *	<histroy>		:  2.00  関数作成	(2007/10/31)	
 *
 *	<summary>		:	カーソルを位置取得する
 *
 *	<parameter>		:	(i)void *pSelf: オブジェクト
 *						(i)unsigned short *usPos: カーソル位置
 *
 *	<return>		:	なし
 *                      
 *
 *	<description>	:   カーソルを位置取得する
 */
void GTextBox_GetCursorPosition ( void *pSelf,unsigned short *ucPos )
{
	GTCHAR *pChar;
	GWDC *pDC;
	HGDRAW hDraw ;
	unsigned short usCaretPosSum = 0;
	unsigned short usCaretPosNow = (unsigned short)((GTextBox*)pSelf)->ulCaretPos;
	
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if ( usCaretPosNow == 0) {
		*ucPos = 0;
		return ;
	}

	pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );
	do{
		pChar = GDGetPrevChar( hDraw, ((GTextBox*)pSelf)->pString, 
			&((GTextBox*)pSelf)->pString[usCaretPosNow] );
		usCaretPosNow -= &((GTextBox*)pSelf)->pString[usCaretPosNow] - pChar;
		usCaretPosSum++;
	}while( ((GTextBox*)pSelf)->pString != pChar );
	
	*ucPos = usCaretPosSum;
}
