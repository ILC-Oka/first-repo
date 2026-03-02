#include <stdlib.h>
#include <string.h>
#include <gstatictext.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GStaticText用関数テーブル
 *
 *	<description>	:	GStaticTextおよびその親クラスで定義している関数
 *						テーブル構造体である。GStaticTextおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GStaticText_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GStaticText_MessageProcedure,
	GStaticText_CallBackMessageProcedure,
	GStaticText_GetType,
	GStaticText_GetID,
	GStaticText_GetXPosition,
	GStaticText_GetYPosition,
	GStaticText_GetPosition,
	GStaticText_GetWidth,
	GStaticText_GetHeight,
	GStaticText_GetSize,
	GStaticText_SetBounds,
	GStaticText_GetBounds,
	GStaticText_CalcClientRect,
	GStaticText_GetClientRect,
	GStaticText_ClientToScreen,
	GStaticText_GetStyle,
	GStaticText_SetVisibleStatus,
	GStaticText_GetVisibleStatus,
	GStaticText_SetEnableStatus,
	GStaticText_GetEnableStatus,
	GStaticText_SetConsumableStatus,
	GStaticText_GetConsumableStatus,
	GStaticText_SetCaptionStatus,
	GStaticText_GetCaptionStatus,
	GStaticText_SetFocusStatus,
	GStaticText_GetFocusStatus,
	GStaticText_SetStyleStatus,
	GStaticText_GetStyleStatus,
	GStaticText_SetParent,
	GStaticText_GetParent,
	GStaticText_SetFocusInformation,
	GStaticText_GetFocusInformation,
	GStaticText_Create,
	GStaticText_Delete,
	GStaticText_ImportProperty,
	GStaticText_ExportProperty,
	GStaticText_Paint,
	GStaticText_OnDraw,
	GStaticText_OnNcDraw,
	GStaticText_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GStaticText_MouseMove,
	GStaticText_OnMouseMove,
	GStaticText_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GStaticText_LButtonPress,
	GStaticText_OnLButtonPress,
	GStaticText_OnNcLButtonPress,
	GStaticText_LButtonRelease,
	GStaticText_OnLButtonRelease,
	GStaticText_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GStaticText_RButtonPress,
	GStaticText_OnRButtonPress,
	GStaticText_OnNcRButtonPress,
	GStaticText_RButtonRelease,
	GStaticText_OnRButtonRelease,
	GStaticText_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GStaticText_KeyPress,
	GStaticText_KeyRelease,
	GStaticText_SetFocus,
	GStaticText_KillFocus,
	GStaticText_Timer,
	GStaticText_User,
	GStaticText_Char,
	GStaticText_Close,
	GStaticText_DeleteChild,
	GStaticText_SetMemorySpace,
	GStaticText_GetMemorySpace,
	GStaticText_SetDrawForceStatus,
	GStaticText_GetDrawForceStatus,
	GStaticText_SetRedrawStatus,
	GStaticText_GetRedrawStatus,
	GStaticText_ClearDrawStatus,
	GStaticText_AddDirtyRect,
	GStaticText_SetPrevTimerObject,
	GStaticText_GetPrevTimerObject,
	GStaticText_SetNextTimerObject,
	GStaticText_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GStaticText_AddDirtyRectLayer,
	GStaticText_SetDrawForceStatusLayer,
	GStaticText_GetDrawForceStatusLayer,
	GStaticText_SetRedrawStatusLayer,
	GStaticText_GetRedrawStatusLayer,
	GStaticText_SetLayerID,
	GStaticText_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GStaticText_HoldImageData,
	GStaticText_GetImageData,
	GStaticText_CleanImageData,
	GStaticText_Active,
	GStaticText_OnActive,
	GStaticText_SetActiveStatus,
	GStaticText_GetActiveStatus,

	GStaticText_OnCreate,
	GStaticText_PreDelete,
	GStaticText_PreKeyPress,
	GStaticText_PreKeyRelease,
	GStaticText_OnUser,
	GStaticText_PrePress,
	GStaticText_PreRelease,
	GStaticText_PrePaint,
	GStaticText_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GStaticText_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GStaticText_OnUpdateDB,	/* GUIデータベース対応 */
	GStaticText_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GStaticText_CallBackMessage,
	GStaticText_SetPrevBlinkControl,
	GStaticText_GetPrevBlinkControl,
	GStaticText_SetNextBlinkControl,
	GStaticText_GetNextBlinkControl,
	GStaticText_SetBlinkStatus,
	GStaticText_GetBlinkStatus,
	GStaticText_SetBlinkEnableStatus,
	GStaticText_GetBlinkEnableStatus,
	GStaticText_StartCaptionBlink,
	GStaticText_StopCaptionBlink,
	GStaticText_SetBlinkType,
	GStaticText_GetBlinkType,
	GStaticText_SetPrevScrollControl,
	GStaticText_GetPrevScrollControl,
	GStaticText_SetNextScrollControl,
	GStaticText_GetNextScrollControl,
	GStaticText_StartCaptionScroll,
	GStaticText_StopCaptionScroll,
	GStaticText_PauseCaptionScroll,
	GStaticText_RestartCaptionScroll,
	GStaticText_SetCaptionScrollStatus,
	GStaticText_GetCaptionScrollStatus,
	GStaticText_IsCaptionOutOfBounds,
	GStaticText_SetCaptionScrollDelayTime,
	GStaticText_GetCaptionScrollDelayTime,
	GStaticText_SetCaptionScrollRefreshTime,
	GStaticText_GetCaptionScrollRefreshTime,
	GStaticText_SetCaptionScrollMovementValue,
	GStaticText_GetCaptionScrollMovementValue,
	GStaticText_SetCaptionScrollStartPosition,
	GStaticText_GetCaptionScrollStartPosition,
	GStaticText_SetCaptionScrollPosition,
	GStaticText_GetCaptionScrollPosition,
	GStaticText_IsCaptionScrollFinish,
	GStaticText_SetCaptionScrollEnable,
	GStaticText_GetCaptionScrollEnable,
	GStaticText_UpdateScroll,
	GStaticText_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GStaticText_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GStaticTextメソッド */
#ifndef __GDELETE_PROP_BORDER__
	GStaticText_SetBorderID,
	GStaticText_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GStaticText_SetFontID,
	GStaticText_GetFontID,
	GStaticText_SetStringID,
	GStaticText_GetStringID,
	GStaticText_SetCaption,
	GStaticText_GetCaption,
	GStaticText_SetBackColor,
	GStaticText_GetBackColor,
	GStaticText_SetString,
	GStaticText_GetString,
	GStaticText_SetStringBuffer,
	GStaticText_GetStringBuffer,
	GStaticText_SetTextColor,
	GStaticText_GetTextColor,
	GStaticText_SetBackGroundPattern,
	GStaticText_GetBackGroundPattern,
	GStaticText_CheckBorder,
	GStaticText_CheckStyle,
	GStaticText_CheckBGEraseStatus,
	GStaticText_SetLeading,
	GStaticText_GetLeading,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GStaticText関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GStaticTextオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GStaticText_VMT *GWGetGStaticTextVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GStaticTextオブジェクトのメモリを確保し、初期化を実施する。
 */
GStaticText* GWNewGStaticText( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GStaticText *pNewObject;

/* 	pNewObject = (GStaticText*)malloc(sizeof(GStaticText)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GStaticText*)GMMemoryAlloc( ucType, ucPlane, sizeof(GStaticText));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GStaticText) );

	GWInitGStaticText( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GStaticText* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GStaticTextオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGStaticText( GStaticText* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 派生元の初期化処理呼び出し */
	GWInitGControl( (GControl*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	/* オブジェクトの種類設定 */
	((GBaseWindow*)pSelf)->usType = GSTATICTEXT;

	pSelf->usFontID		= 0;
	pSelf->usStringID	= 0;

	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));

#ifndef __GDELETE_PROP_BORDER__
	pSelf->usBorderID	= 0;							/* 立体枠 */
#endif/* __GDELETE_PROP_BORDER__ */
	pSelf->nBackGroundPattern = 0;						/* 背景色パターン */
	pSelf->gcBackColor = 0;								/* 背景色 */

	pSelf->pString = NULL;								/* 表示文字列バッファ */
	pSelf->ulLimitLength = 0;							/* 文字列長 */
	pSelf->ucLineDisplayMode = LINE_DISPLAY_MODE_NOUSE;	/* 折り返し情報 */
	pSelf->usLeading = 0;								/* 行間ピッチ初期値設定 */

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
 *						GStaticTextでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GStaticText )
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
 *						GStaticTextでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GStaticText )
GEndClassCBMP()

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
void GStaticText_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GStaticText*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GStaticText*)pSelf)->usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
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
unsigned short GStaticText_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GStaticText*)pSelf)->usFontID;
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
void GStaticText_SetStringID( void * pSelf, unsigned short usID )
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
	/* 指定文字列リソースIDが現在のIDと同一で、表示文字列バッファもNULLの場合は再描画しない */
	if( (((GStaticText*)pSelf)->usStringID == usID ) && (((GStaticText*)pSelf)->pString == NULL )){
		return;
	}
#endif

	/* 文字列リソースID登録 */
	((GStaticText*)pSelf)->usStringID = usID;
	/* 文字列描画時にpStringに文字列がある場合はそちらを優先するため、pStringにNULLを代入 */
	((GStaticText*)pSelf)->pString = NULL;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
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
unsigned short GStaticText_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GStaticText*)pSelf)->usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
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
void GStaticText_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if( &((GStaticText*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GStaticText*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GStaticText*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GStaticText*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GStaticText*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GStaticText*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GStaticText*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GStaticText*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GStaticText*)pSelf)->gcCaption = *pCaption;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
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
GCaption *GStaticText_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GStaticText*)pSelf)->gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GStaticTextProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGStaticTextオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGStaticTextProperty*にキャストしている。
 *						引数にはGStaticTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GStaticText_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GStaticTextProperty *pProperty;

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

	pProperty = (GStaticTextProperty*)pImport;

	((GStaticText*)pSelf)->usStringID = pProperty->usStringID;
	((GStaticText*)pSelf)->usFontID = pProperty->usFontID;
	memcpy( &((GStaticText*)pSelf)->gcCaption, &pProperty->gcCaption, sizeof(GCaption) );

	((GStaticText*)pSelf)->ucLineDisplayMode = pProperty->ucLineDisplayMode;	/* 折り返し */
	((GStaticText*)pSelf)->usLeading = pProperty->usLeading;					/* 行間ピッチ */
	((GStaticText*)pSelf)->nBackGroundPattern= pProperty->nBackGroundPattern;	/* 背景色パターン */
	((GStaticText*)pSelf)->gcBackColor = pProperty->gcBackColor;				/* 背景色 */

#ifndef __GDELETE_PROP_BORDER__
	((GStaticText*)pSelf)->usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */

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
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GStaticTextProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GStaticTextオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGStaticTextProperty*にキャストしている。
 *						引数にはGStaticTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GStaticText_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GStaticTextProperty *pProperty;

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

	pProperty = (GStaticTextProperty*)pExport;

	pProperty->usStringID = ((GStaticText*)pSelf)->usStringID;
	pProperty->usFontID = ((GStaticText*)pSelf)->usFontID;
	memcpy( &pProperty->gcCaption, &((GStaticText*)pSelf)->gcCaption, sizeof(GCaption) );

	pProperty->ucLineDisplayMode = ((GStaticText*)pSelf)->ucLineDisplayMode;		/* 折り返し */
	pProperty->usLeading = ((GStaticText*)pSelf)->usLeading;						/* 行間ピッチ */
	pProperty->nBackGroundPattern = ((GStaticText*)pSelf)->nBackGroundPattern;		/* 背景色パターン */
	pProperty->gcBackColor = ((GStaticText*)pSelf)->gcBackColor;					/* 背景色 */

#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = ((GStaticText*)pSelf)->usBorderID;					/* 立体枠 */
#endif/* __GDELETE_PROP_BORDER__ */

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
 *	<description>	:	GStaticTextオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GStaticText_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	short fBorder;
	GColor gcStyle;
	HGFONT hFont;
	HGDRAW hDraw;
	unsigned short usOrgLeading;
	GTCHAR *pString;

	if (pSelf == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return;
	}
	if (pDC == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
#endif
		return;
	}

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* 行間ピッチ保存 */
	usOrgLeading = GDGetTextLeading( hDraw );

	/* 行間ピッチ設定 */
	GDSetTextLeading( hDraw, ((GStaticText*)pSelf)->usLeading );

	/* クライアント領域取得 */
	GWGetVmt( GStaticText_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 状態確認 */
	fBorder = GWGetVmt( GStaticText_VMT, pSelf)->CheckBorder( pSelf );
	gcStyle = GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle(  pSelf );

#ifndef __GDELETE_PROP_BORDER__
	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GStaticText*)pSelf)->usBorderID, fBorder );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
										1, 1, ((GStaticText*)pSelf)->usBorderID, fBorder );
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

	/* 文字列の設定 */
	if( ((GStaticText*)pSelf)->pString == NULL ) {
		pString = GRCLoadString( ((GStaticText*)pSelf)->usStringID );
	}else{
		pString = ((GStaticText*)pSelf)->pString;
	}

#ifndef __GDELETE_PROP_BLINK__
	if( !( GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
		GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
		GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
		if( GWGetVmt( GStaticText_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE 
				/* && ((GStaticText*)pSelf)->usStringID != 0 ){ */
				&& pString != NULL ){
			hFont = GDSetSimpleFontResource( hDraw, ((GStaticText*)pSelf)->usFontID );
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GStaticText_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				/* GDDrawCaptionScrollString( hDraw, &grClient, 
									&((GStaticText*)pSelf)->gcCaption,GRCLoadString( ((GStaticText*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); */ /* 描画 */
				/* 内接矩形 */
				GDDrawCaptionScrollString( hDraw, &grInside, 
									&((GStaticText*)pSelf)->gcCaption, pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				/* GDDrawCaptionStringResource( hDraw, &grClient, &((GStaticText*)pSelf)->gcCaption, ((GStaticText*)pSelf)->usStringID ); */
				/* 内接矩形 */
				if( ((GStaticText*)pSelf)->ucLineDisplayMode == LINE_DISPLAY_MODE_NOUSE ){
					/* 折り返しなし */
					GDDrawCaptionString( hDraw, &grInside, &((GStaticText*)pSelf)->gcCaption, pString );
				}else{
					/* 折り返しあり */
					GDDrawCaptionStringLineDispMode( hDraw, &grInside, &((GStaticText*)pSelf)->gcCaption, pString );
				}
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GFReleaseFont( hFont );
		}
#ifndef __GDELETE_PROP_BLINK__
	}
#endif/* __GDELETE_PROP_BLINK__ */

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
			hFont = GDSetSimpleFontResource( hDraw, ((GStaticText*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GStaticText*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GStaticText_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				/* GDDrawCaptionScrollString( hDraw, &grClient, 
									&gcCaption,GRCLoadString( ((GStaticText*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); */ /* 描画 */
				/* 内接矩形 */
				GDDrawCaptionScrollString( hDraw, &grInside, 
									&gcCaption, pString, ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				/* GDDrawCaptionStringResource( hDraw, &grClient, 
										&gcCaption, ((GStaticText*)pSelf)->usStringID );*/ /* 描画 */
				/* 内接矩形 */
				if( ((GStaticText*)pSelf)->ucLineDisplayMode == LINE_DISPLAY_MODE_NOUSE ){
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pString ); /* 描画 */
				}else{
					GDDrawCaptionStringLineDispMode( hDraw, &grInside, &gcCaption, pString ); /* 描画 */
				}
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
		}else if( GWGetVmt( GStaticText_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			/* GDDrawRect( hDraw, &grClient ); */
			/* 内接矩形 */
			GDDrawRect( hDraw, &grInside );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

	/* 行間ピッチ復元 */
	GDSetTextLeading( hDraw, usOrgLeading );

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
short GStaticText_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;
	GTCHAR *pString;

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GStaticText*)pSelf)->usFontID ); /* 登録 */

	/* 文字列の設定 */
	if( ((GStaticText*)pSelf)->pString == NULL ) {
		 pString = GRCLoadString( ((GStaticText*)pSelf)->usStringID );
	}else{
		pString = ((GStaticText*)pSelf)->pString;
	}

	GWGetVmt( GStaticText_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	/* gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GStaticText*)pSelf)->usStringID )  ); */
	gptSize = GDGetStringSize( hDraw, pString );
	if( grClient.nXmax - grClient.nXmin + 1 - ( ((GStaticText*)pSelf)->gcCaption.nLeftMargin + ((GStaticText*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grClient.nYmax - grClient.nYmin + 1 - ( ((GStaticText*)pSelf)->gcCaption.nTopMargin + ((GStaticText*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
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
short GStaticText_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;
	GTCHAR *pString;

	if( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GStaticText*)pSelf)->usFontID ); /* 登録 */

	/* 文字列の設定 */
	if( ((GStaticText*)pSelf)->pString == NULL ) {
		 pString = GRCLoadString( ((GStaticText*)pSelf)->usStringID );
	}else{
		pString = ((GStaticText*)pSelf)->pString;
	}

	GWGetVmt( GStaticText_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	nStringWidth = GDGetStringWidth( hDraw, pString );
	nAreaWidth = (short)((grClient.nXmax - grClient.nXmin + 1) - ( ((GStaticText*)pSelf)->gcCaption.nLeftMargin + ((GStaticText*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GStaticText*)pSelf)->gcCaption.ucHPosition ){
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
void GStaticText_SetBorderID( void * pSelf, unsigned short usID )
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
	if( ((GStaticText*)pSelf)->usBorderID == usID ){
		return;
	}
#endif

	((GStaticText*)pSelf)->usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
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
unsigned short GStaticText_GetBorderID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GStaticText*)pSelf)->usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
void GStaticText_SetBackColor( void* pSelf, GColor gcColor )
{
	GColor gcAfter;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GStaticText*)pSelf)->gcBackColor == gcColor ){
		return;
	}
#endif

	((GStaticText*)pSelf)->gcBackColor = gcColor;
	gcAfter = GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf );
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */

GColor GStaticText_GetBackColor( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GStaticText*)pSelf)->gcBackColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
short GStaticText_SetString( void* pSelf, GTCHAR *pString )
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
	if( ((GStaticText*)pSelf)->pString != NULL) {
		if( _gtscmp( pString, ((GStaticText*)pSelf)->pString ) == 0 ){
			return TRUE;
		}
	}
#endif

	/* 既存文字列の判定 */
	if( ((GStaticText*)pSelf)->pString != NULL) {
		/* 既存の文字列領域を開放する */
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GStaticText*)pSelf)->pString );
	}

	/* 表示文字列長の取得 */
	lCount = _gtslen( pString );

	/* 表示文字列領域を確保する */
	((GStaticText*)pSelf)->pString = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * ( lCount + 1) );
	GDMZeroClear( ((GStaticText*)pSelf)->pString, (lCount + 1)*sizeof(GTCHAR) );

	/* 文字列をコピーする */
	memcpy( ((GStaticText*)pSelf)->pString, pString, lCount*sizeof(GTCHAR) );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL, 
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
short GStaticText_GetString( void* pSelf, GTCHAR *pString, long lMaxCount )
{
	long lCount;
	GTCHAR *pWork;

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

	/* コピー元文字列を決定する */
	if( ((GStaticText*)pSelf)->pString == NULL ) {
		/* リソース文字列を表示中 */
		pWork = GRCLoadString( ((GStaticText*)pSelf)->usStringID );
	} else {
		/* pStringの文字列を表示中 */
		pWork = ((GStaticText*)pSelf)->pString;
	}

	lCount = _gtslen( pWork );

	if( lCount + 1 > lMaxCount ){
		memcpy( pString, pWork, lMaxCount*sizeof(GTCHAR) );
	} else {
		memcpy( pString, pWork, (lCount + 1)*sizeof(GTCHAR) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
short GStaticText_SetStringBuffer( void *pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer )
{
	GTCHAR *pBuffer;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pStringBuffer == NULL ){
		pBuffer = (GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (ulBufferSize + 1) );
		if( pBuffer == NULL ) return FALSE;
		GDMZeroClear( pBuffer, sizeof(GTCHAR) * ulBufferSize );
	}else{
		pBuffer = pStringBuffer;
	}

	if( ((GStaticText*)pSelf)->pString != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GStaticText*)pSelf)->pString );
	}

	((GStaticText*)pSelf)->pString = pBuffer;

	((GStaticText*)pSelf)->ulLimitLength = ulBufferSize;

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
GTCHAR* GStaticText_GetStringBuffer( void *pSelf , unsigned long *ulBufferSize )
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

	*ulBufferSize = ((GStaticText*)pSelf)->ulLimitLength;
	return ((GStaticText*)pSelf)->pString;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
void GStaticText_SetTextColor( void *pSelf, GColor gcTextColor )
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
	if(((GStaticText*)pSelf)->gcCaption.gcColor == gcTextColor)
	{
		return;
	}
#endif

	((GStaticText*)pSelf)->gcCaption.gcColor = gcTextColor;

	if(GWGetVmt( GStaticText_VMT, pSelf )->GetCaptionStatus(pSelf) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
			GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
		/* アニメーション用キャッシュバッファクリア	*/
		GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
	}
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 *	<exception>		:	
 *						
 *						
 */
GColor GStaticText_GetTextColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GStaticText*)pSelf)->gcCaption.gcColor;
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
void GStaticText_SetBackGroundPattern( void *pSelf, short nBackGroundPattern )
{
	GColor gcAfter;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GStaticText*)pSelf)->nBackGroundPattern == nBackGroundPattern ){
		return;
	}
#endif

	((GStaticText*)pSelf)->nBackGroundPattern = nBackGroundPattern;	
	gcAfter = GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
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
short GStaticText_GetBackGroundPattern( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GStaticText*)pSelf)->nBackGroundPattern;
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
GColor GStaticText_CheckStyle( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* if( ((GStaticText*)pSelf)->nBackGroundPattern == NO_DRAW ){ */
	if( GWGetVmt( GStaticText_VMT, pSelf)->GetBackGroundPattern( pSelf ) == NO_DRAW ){
		 return NO_DRAW_COLOR;
	}

	return ((GStaticText*)pSelf)->gcBackColor;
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
short GStaticText_CheckBGEraseStatus( void *pSelf, GColor ucAfterColor )
{
	if( ucAfterColor == -1 ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}


/*
 *	<histroy>		:  1.60('05.06.06)		- 関数作成
 *
 *	<summary>		:	行間ピッチ設定
 *
 *	<parameter>		:	(i) void *pSelf;			: オブジェクト
 *						(i) unsigned short Leading;	: 行間ピッチ(0～32)[ピクセル]
 *
 *	<return>		:	なし
 *
 *	<description>	:	行間ピッチを設定する
 *						設定された行間ピッチはオブジェクト内のメンバ変数usLeadingに保持され、
 *						描画(DrawControl)時に、GDSetTextLeadingを使用してGDrawに設定される
 *
 */
void GStaticText_SetLeading( void *pSelf, unsigned short usLeading )
{
#ifdef	CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif/* CHECK_PARAMETER */

	/*  引数チェック */
	if(usLeading >= 33) {
		return;
	}

	/* 変化無しならば再描画もなし	*/
	if(((GStaticText*)pSelf)->usLeading == usLeading) {
		return;
	}

	((GStaticText*)pSelf)->usLeading = usLeading;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GStaticText_VMT, pSelf)->AddRefreshRect( pSelf, NULL,
		GWGetVmt( GStaticText_VMT, pSelf)->CheckBGEraseStatus( pSelf, GWGetVmt( GStaticText_VMT, pSelf)->CheckStyle( pSelf ) ) );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GStaticText_VMT, pSelf)->CleanImageData( pSelf );
}


/*
 *	<histroy>		:  1.60('05.06.06)		- 関数作成
 *
 *	<summary>		:	行間ピッチ取得
 *
 *	<parameter>		:	(i) void *pSelf;			: オブジェクト
 *
 *	<return>		:	行間ピッチ(0～)[ピクセル]
 *
 *	<description>	:	設定されている行間ピッチを返す
 *
 */
unsigned short GStaticText_GetLeading( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif/* CHECK_PARAMETER */

	return ((GStaticText*)pSelf)->usLeading;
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
 *	<description>	:	GCStaticTextオブジェクトの枠状態を確認する。
 *						現時点では常時FALSE。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GStaticText_CheckBorder( void * pSelf )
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
 *	<histroy>		:  1.00    関数作成		（2002/07/27)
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
 *						★現在この関数は呼び出されない
 */
void GStaticText_Delete( void *pSelf )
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
	if( ((GStaticText*)pSelf)->pString != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GStaticText*)pSelf)->pString );
	}

	GWGetGControlVMT()->Delete( pSelf );
}

