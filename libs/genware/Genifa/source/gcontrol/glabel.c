#include <stdlib.h>
#include <string.h>
#include <glabel.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GLabel用関数テーブル
 *
 *	<description>	:	GLabelおよびその親クラスで定義している関数
 *						テーブル構造体である。GLabelおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GLabel_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GLabel_MessageProcedure,
	GLabel_CallBackMessageProcedure,
	GLabel_GetType,
	GLabel_GetID,
	GLabel_GetXPosition,
	GLabel_GetYPosition,
	GLabel_GetPosition,
	GLabel_GetWidth,
	GLabel_GetHeight,
	GLabel_GetSize,
	GLabel_SetBounds,
	GLabel_GetBounds,
	GLabel_CalcClientRect,
	GLabel_GetClientRect,
	GLabel_ClientToScreen,
	GLabel_GetStyle,
	GLabel_SetVisibleStatus,
	GLabel_GetVisibleStatus,
	GLabel_SetEnableStatus,
	GLabel_GetEnableStatus,
	GLabel_SetConsumableStatus,
	GLabel_GetConsumableStatus,
	GLabel_SetCaptionStatus,
	GLabel_GetCaptionStatus,
	GLabel_SetFocusStatus,
	GLabel_GetFocusStatus,
	GLabel_SetStyleStatus,
	GLabel_GetStyleStatus,
	GLabel_SetParent,
	GLabel_GetParent,
	GLabel_SetFocusInformation,
	GLabel_GetFocusInformation,
	GLabel_Create,
	GLabel_Delete,
	GLabel_ImportProperty,
	GLabel_ExportProperty,
	GLabel_Paint,
	GLabel_OnDraw,
	GLabel_OnNcDraw,
	GLabel_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GLabel_MouseMove,
	GLabel_OnMouseMove,
	GLabel_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GLabel_LButtonPress,
	GLabel_OnLButtonPress,
	GLabel_OnNcLButtonPress,
	GLabel_LButtonRelease,
	GLabel_OnLButtonRelease,
	GLabel_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GLabel_RButtonPress,
	GLabel_OnRButtonPress,
	GLabel_OnNcRButtonPress,
	GLabel_RButtonRelease,
	GLabel_OnRButtonRelease,
	GLabel_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GLabel_KeyPress,
	GLabel_KeyRelease,
	GLabel_SetFocus,
	GLabel_KillFocus,
	GLabel_Timer,
	GLabel_User,
	GLabel_Char,
	GLabel_Close,
	GLabel_DeleteChild,
	GLabel_SetMemorySpace,
	GLabel_GetMemorySpace,
	GLabel_SetDrawForceStatus,
	GLabel_GetDrawForceStatus,
	GLabel_SetRedrawStatus,
	GLabel_GetRedrawStatus,
	GLabel_ClearDrawStatus,
	GLabel_AddDirtyRect,
	GLabel_SetPrevTimerObject,
	GLabel_GetPrevTimerObject,
	GLabel_SetNextTimerObject,
	GLabel_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GLabel_AddDirtyRectLayer,
	GLabel_SetDrawForceStatusLayer,
	GLabel_GetDrawForceStatusLayer,
	GLabel_SetRedrawStatusLayer,
	GLabel_GetRedrawStatusLayer,
	GLabel_SetLayerID,
	GLabel_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GLabel_HoldImageData,
	GLabel_GetImageData,
	GLabel_CleanImageData,
	GLabel_Active,
	GLabel_OnActive,
	GLabel_SetActiveStatus,
	GLabel_GetActiveStatus,

	GLabel_OnCreate,
	GLabel_PreDelete,
	GLabel_PreKeyPress,
	GLabel_PreKeyRelease,
	GLabel_OnUser,
	GLabel_PrePress,
	GLabel_PreRelease,
	GLabel_PrePaint,
	GLabel_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GLabel_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GLabel_OnUpdateDB,	/* GUIデータベース対応 */
	GLabel_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GLabel_CallBackMessage,
	GLabel_SetPrevBlinkControl,
	GLabel_GetPrevBlinkControl,
	GLabel_SetNextBlinkControl,
	GLabel_GetNextBlinkControl,
	GLabel_SetBlinkStatus,
	GLabel_GetBlinkStatus,
	GLabel_SetBlinkEnableStatus,
	GLabel_GetBlinkEnableStatus,
	GLabel_StartCaptionBlink,
	GLabel_StopCaptionBlink,
	GLabel_SetBlinkType,
	GLabel_GetBlinkType,
	GLabel_SetPrevScrollControl,
	GLabel_GetPrevScrollControl,
	GLabel_SetNextScrollControl,
	GLabel_GetNextScrollControl,
	GLabel_StartCaptionScroll,
	GLabel_StopCaptionScroll,
	GLabel_PauseCaptionScroll,
	GLabel_RestartCaptionScroll,
	GLabel_SetCaptionScrollStatus,
	GLabel_GetCaptionScrollStatus,
	GLabel_IsCaptionOutOfBounds,
	GLabel_SetCaptionScrollDelayTime,
	GLabel_GetCaptionScrollDelayTime,
	GLabel_SetCaptionScrollRefreshTime,
	GLabel_GetCaptionScrollRefreshTime,
	GLabel_SetCaptionScrollMovementValue,
	GLabel_GetCaptionScrollMovementValue,
	GLabel_SetCaptionScrollStartPosition,
	GLabel_GetCaptionScrollStartPosition,
	GLabel_SetCaptionScrollPosition,
	GLabel_GetCaptionScrollPosition,
	GLabel_IsCaptionScrollFinish,
	GLabel_SetCaptionScrollEnable,
	GLabel_GetCaptionScrollEnable,
	GLabel_UpdateScroll,
	GLabel_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GLabel_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GLabelメソッド */
	GLabel_SetFontID,
	GLabel_GetFontID,
	GLabel_SetStringID,
	GLabel_GetStringID,
	GLabel_SetCaption,
	GLabel_GetCaption,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GLabel関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GLabelオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GLabel_VMT *GWGetGLabelVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GLabelオブジェクトのメモリを確保し、初期化を実施する。
 */
GLabel* GWNewGLabel( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GLabel *pNewObject;

/* 	pNewObject = (GLabel*)malloc(sizeof(GLabel)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GLabel*)GMMemoryAlloc( ucType, ucPlane, sizeof(GLabel));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GLabel) );

	GWInitGLabel( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GLabel* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GLabelオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGLabel( GLabel* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GLABEL;

	pSelf->usFontID		= 0;
	pSelf->usStringID	= 0;

	GDMZeroClear( &pSelf->gcCaption, sizeof(GCaption));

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
 *						GLabelでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GLabel )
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
 *						GLabelでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GLabel )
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
void GLabel_SetFontID( void * pSelf, unsigned short usID )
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
	if( ((GLabel*)pSelf)->usFontID == usID ){
		return;
	}
#endif

	((GLabel*)pSelf)->usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GLabel_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GLabel_VMT, pSelf)->CleanImageData( pSelf );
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
unsigned short GLabel_GetFontID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GLabel*)pSelf)->usFontID;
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
void GLabel_SetStringID( void * pSelf, unsigned short usID )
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
	if( ((GLabel*)pSelf)->usStringID == usID ){
		return;
	}
#endif

	((GLabel*)pSelf)->usStringID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GLabel_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GLabel_VMT, pSelf)->CleanImageData( pSelf );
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
unsigned short GLabel_GetStringID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GLabel*)pSelf)->usStringID;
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
void GLabel_SetCaption( void * pSelf, GCaption *pCaption  )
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
	if( &((GLabel*)pSelf)->gcCaption != pCaption ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( (((GLabel*)pSelf)->gcCaption.gcColor == pCaption->gcColor) &&
			(((GLabel*)pSelf)->gcCaption.ucHPosition == pCaption->ucHPosition) &&
			(((GLabel*)pSelf)->gcCaption.ucVPosition == pCaption->ucVPosition) &&
			(((GLabel*)pSelf)->gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
			(((GLabel*)pSelf)->gcCaption.nTopMargin == pCaption->nTopMargin) &&
			(((GLabel*)pSelf)->gcCaption.nRightMargin == pCaption->nRightMargin) &&
			(((GLabel*)pSelf)->gcCaption.nBottomMargin == pCaption->nBottomMargin)){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GLabel*)pSelf)->gcCaption = *pCaption;
	
	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GLabel_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
	/* アニメーション用キャッシュバッファクリア	*/
	GWGetVmt( GLabel_VMT, pSelf)->CleanImageData( pSelf );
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
GCaption *GLabel_GetCaption( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GLabel*)pSelf)->gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GLabelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGLabelオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLabelProperty*にキャストしている。
 *						引数にはGLabelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GLabel_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GPanel *pPanel;
	GLabelProperty *pProperty;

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

	pProperty = (GLabelProperty*)pImport;

	((GLabel*)pSelf)->usStringID = pProperty->usStringID;
	((GLabel*)pSelf)->usFontID = pProperty->usFontID;
	memcpy( &((GLabel*)pSelf)->gcCaption, &pProperty->gcCaption, sizeof(GCaption) );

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
 *											 GLabelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GLabelオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLabelProperty*にキャストしている。
 *						引数にはGLabelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLabel_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GLabelProperty *pProperty;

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

	pProperty = (GLabelProperty*)pExport;

	pProperty->usStringID = ((GLabel*)pSelf)->usStringID;
	pProperty->usFontID = ((GLabel*)pSelf)->usFontID;
	memcpy( &pProperty->gcCaption, &((GLabel*)pSelf)->gcCaption, sizeof(GCaption) );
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
 *	<description>	:	GLabelオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GLabel_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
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
	GWGetVmt( GLabel_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
	if( !( GWGetVmt( GLabel_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE &&
		GWGetVmt( GLabel_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_VISIBLE_STRING &&
		GWGetVmt( GLabel_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ) ){
#endif/* __GDELETE_PROP_BLINK__ */
		if( GWGetVmt( GLabel_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE 
				&& ((GLabel*)pSelf)->usStringID != 0 ){
			hFont = GDSetSimpleFontResource( hDraw, ((GLabel*)pSelf)->usFontID );
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GLabel_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grClient, 
									&((GLabel*)pSelf)->gcCaption,GRCLoadString( ((GLabel*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grClient, &((GLabel*)pSelf)->gcCaption, ((GLabel*)pSelf)->usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GFReleaseFont( hFont );
		}
#ifndef __GDELETE_PROP_BLINK__
	}
#endif/* __GDELETE_PROP_BLINK__ */

#ifndef __GDELETE_PROP_BLINK__
	if( GWGetVmt( GLabel_VMT, pSelf)->GetBlinkEnableStatus( pSelf ) == TRUE && GWGetVmt( GLabel_VMT, pSelf)->GetBlinkStatus( pSelf ) == GCBLINK_BLINK_ON ){
		if( GWGetVmt( GLabel_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_STRING_COLOR ){
			hFont = GDSetSimpleFontResource( hDraw, ((GLabel*)pSelf)->usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = ((GLabel*)pSelf)->gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GWGetVmt( GLabel_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) != GCSCROLL_STATUS_STOP && ( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grClient, 
									&gcCaption,GRCLoadString( ((GLabel*)pSelf)->usStringID ), ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pSelf)->gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif/* __GDELETE_PROP_SCROLL__ */
				GDDrawCaptionStringResource( hDraw, &grClient, 
										&gcCaption, ((GLabel*)pSelf)->usStringID ); /* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif/* __GDELETE_PROP_SCROLL__ */
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
		}else if( GWGetVmt( GLabel_VMT, pSelf)->GetBlinkType( pSelf ) == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pSelf)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grClient );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif/* __GDELETE_PROP_BLINK__ */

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
short GLabel_IsCaptionOutOfBounds( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GLabel*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GLabel_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	gptSize = GDGetStringSize( hDraw, GRCLoadString( ((GLabel*)pSelf)->usStringID )  );
	if( grClient.nXmax - grClient.nXmin + 1 - ( ((GLabel*)pSelf)->gcCaption.nLeftMargin + ((GLabel*)pSelf)->gcCaption.nRightMargin ) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grClient.nYmax - grClient.nYmin + 1 - ( ((GLabel*)pSelf)->gcCaption.nTopMargin + ((GLabel*)pSelf)->gcCaption.nBottomMargin ) < gptSize.nY ){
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
short GLabel_IsCaptionScrollFinish( void *pSelf )
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;

	if( ((GControl*)pSelf)->gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() );

	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );
	hFont = GDSetSimpleFontResource( hDraw, ((GLabel*)pSelf)->usFontID ); /* 登録 */

	GWGetVmt( GLabel_VMT, pSelf)->GetClientRect( pSelf, &grClient);
	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( ((GLabel*)pSelf)->usStringID )  );
	nAreaWidth = (short)((grClient.nXmax - grClient.nXmin + 1) - ( ((GLabel*)pSelf)->gcCaption.nLeftMargin + ((GLabel*)pSelf)->gcCaption.nRightMargin ));

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( ((GControl*)pSelf)->gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( ((GLabel*)pSelf)->gcCaption.ucHPosition ){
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
