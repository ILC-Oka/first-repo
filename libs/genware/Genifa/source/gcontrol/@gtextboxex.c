#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "gtchar.h"
#include "gscreen.h"
#include "gprivate.h"
#include "gtextboxex.h"

#include "gpiex.h"

/*
 *	<summary>		:	GTextBox用関数テーブル
 *
 *	<description>	:	GTextBoxおよびその親クラスで定義している関数
 *						テーブル構造体である。GTextBoxおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GTextBoxEx_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GTextBoxEx_MessageProcedure,
	GTextBoxEx_CallBackMessageProcedure,
	GTextBoxEx_GetType,
	GTextBoxEx_GetID,
	GTextBoxEx_GetXPosition,
	GTextBoxEx_GetYPosition,
	GTextBoxEx_GetPosition,
	GTextBoxEx_GetWidth,
	GTextBoxEx_GetHeight,
	GTextBoxEx_GetSize,
	GTextBoxEx_SetBounds,
	GTextBoxEx_GetBounds,
	GTextBoxEx_CalcClientRect,
	GTextBoxEx_GetClientRect,
	GTextBoxEx_ClientToScreen,
	GTextBoxEx_GetStyle,
	GTextBoxEx_SetVisibleStatus,
	GTextBoxEx_GetVisibleStatus,
	GTextBoxEx_SetEnableStatus,
	GTextBoxEx_GetEnableStatus,
	GTextBoxEx_SetConsumableStatus,
	GTextBoxEx_GetConsumableStatus,
	GTextBoxEx_SetCaptionStatus,
	GTextBoxEx_GetCaptionStatus,
	GTextBoxEx_SetFocusStatus,
	GTextBoxEx_GetFocusStatus,
	GTextBoxEx_SetStyleStatus,
	GTextBoxEx_GetStyleStatus,
	GTextBoxEx_SetParent,
	GTextBoxEx_GetParent,
	GTextBoxEx_SetFocusInformation,
	GTextBoxEx_GetFocusInformation,
	GTextBoxEx_Create,
	GTextBoxEx_Delete,
	GTextBoxEx_ImportProperty,
	GTextBoxEx_ExportProperty,
	GTextBoxEx_Paint,
	GTextBoxEx_OnDraw,
	GTextBoxEx_OnNcDraw,
	GTextBoxEx_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GTextBoxEx_MouseMove,
	GTextBoxEx_OnMouseMove,
	GTextBoxEx_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GTextBoxEx_LButtonPress,
	GTextBoxEx_OnLButtonPress,
	GTextBoxEx_OnNcLButtonPress,
	GTextBoxEx_LButtonRelease,
	GTextBoxEx_OnLButtonRelease,
	GTextBoxEx_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GTextBoxEx_RButtonPress,
	GTextBoxEx_OnRButtonPress,
	GTextBoxEx_OnNcRButtonPress,
	GTextBoxEx_RButtonRelease,
	GTextBoxEx_OnRButtonRelease,
	GTextBoxEx_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GTextBoxEx_KeyPress,
	GTextBoxEx_KeyRelease,
	GTextBoxEx_SetFocus,
	GTextBoxEx_KillFocus,
	GTextBoxEx_Timer,
	GTextBoxEx_User,
	GTextBoxEx_Char,
	GTextBoxEx_Close,
	GTextBoxEx_DeleteChild,
	GTextBoxEx_SetMemorySpace,
	GTextBoxEx_GetMemorySpace,
	GTextBoxEx_SetDrawForceStatus,
	GTextBoxEx_GetDrawForceStatus,
	GTextBoxEx_SetRedrawStatus,
	GTextBoxEx_GetRedrawStatus,
	GTextBoxEx_ClearDrawStatus,
	GTextBoxEx_AddDirtyRect,
	GTextBoxEx_SetPrevTimerObject,
	GTextBoxEx_GetPrevTimerObject,
	GTextBoxEx_SetNextTimerObject,
	GTextBoxEx_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GTextBoxEx_AddDirtyRectLayer,
	GTextBoxEx_SetDrawForceStatusLayer,
	GTextBoxEx_GetDrawForceStatusLayer,
	GTextBoxEx_SetRedrawStatusLayer,
	GTextBoxEx_GetRedrawStatusLayer,
	GTextBoxEx_SetLayerID,
	GTextBoxEx_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GTextBoxEx_HoldImageData,
	GTextBoxEx_GetImageData,
	GTextBoxEx_CleanImageData,
	GTextBoxEx_Active,
	GTextBoxEx_OnActive,
	GTextBoxEx_SetActiveStatus,
	GTextBoxEx_GetActiveStatus,
	GTextBoxEx_OnCreate,
	GTextBoxEx_PreDelete,
	GTextBoxEx_PreKeyPress,
	GTextBoxEx_PreKeyRelease,
	GTextBoxEx_OnUser,
	GTextBoxEx_PrePress,
	GTextBoxEx_PreRelease,
	GTextBoxEx_PrePaint,
	GTextBoxEx_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GTextBoxEx_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GTextBoxEx_OnUpdateDB,	/* GUIデータベース対応 */
	GTextBoxEx_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GTextBoxEx_CallBackMessage,
	GTextBoxEx_SetPrevBlinkControl,
	GTextBoxEx_GetPrevBlinkControl,
	GTextBoxEx_SetNextBlinkControl,
	GTextBoxEx_GetNextBlinkControl,
	GTextBoxEx_SetBlinkStatus,
	GTextBoxEx_GetBlinkStatus,
	GTextBoxEx_SetBlinkEnableStatus,
	GTextBoxEx_GetBlinkEnableStatus,
	GTextBoxEx_StartCaptionBlink,
	GTextBoxEx_StopCaptionBlink,
	GTextBoxEx_SetBlinkType,
	GTextBoxEx_GetBlinkType,
	GTextBoxEx_SetPrevScrollControl,
	GTextBoxEx_GetPrevScrollControl,
	GTextBoxEx_SetNextScrollControl,
	GTextBoxEx_GetNextScrollControl,
	GTextBoxEx_StartCaptionScroll,
	GTextBoxEx_StopCaptionScroll,
	GTextBoxEx_PauseCaptionScroll,
	GTextBoxEx_RestartCaptionScroll,
	GTextBoxEx_SetCaptionScrollStatus,
	GTextBoxEx_GetCaptionScrollStatus,
	GTextBoxEx_IsCaptionOutOfBounds,
	GTextBoxEx_SetCaptionScrollDelayTime,
	GTextBoxEx_GetCaptionScrollDelayTime,
	GTextBoxEx_SetCaptionScrollRefreshTime,
	GTextBoxEx_GetCaptionScrollRefreshTime,
	GTextBoxEx_SetCaptionScrollMovementValue,
	GTextBoxEx_GetCaptionScrollMovementValue,
	GTextBoxEx_SetCaptionScrollStartPosition,
	GTextBoxEx_GetCaptionScrollStartPosition,
	GTextBoxEx_SetCaptionScrollPosition,
	GTextBoxEx_GetCaptionScrollPosition,
	GTextBoxEx_IsCaptionScrollFinish,
	GTextBoxEx_SetCaptionScrollEnable,
	GTextBoxEx_GetCaptionScrollEnable,
	GTextBoxEx_UpdateScroll,
	GTextBoxEx_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GTextBoxEx_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GTextBoxメソッド */
	GTextBoxEx_SetTextType,
	GTextBoxEx_GetTextType,
#ifndef __GDELETE_PROP_BORDER__
	GTextBoxEx_SetBorderID,
	GTextBoxEx_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GTextBoxEx_SetNormalColor,
	GTextBoxEx_GetNormalColor,
#ifndef __GDELETE_PROP_FOCUS__
	GTextBoxEx_SetFocusColor,
	GTextBoxEx_GetFocusColor,
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GTextBoxEx_SetDisableColor,
	GTextBoxEx_GetDisableColor,
#endif/* __GDELETE_PROP_ENABLE__ */
	GTextBoxEx_SetFontID,
	GTextBoxEx_GetFontID,
	GTextBoxEx_SetCaption,
	GTextBoxEx_GetCaption,
	GTextBoxEx_SetRefuseInputNumberStatus,
	GTextBoxEx_GetRefuseInputNumberStatus,
	GTextBoxEx_SetRefuseInputSmallLetterStatus,
	GTextBoxEx_GetRefuseInputSmallLetterStatus,
	GTextBoxEx_SetRefuseInputCapitalLetterStatus,
	GTextBoxEx_GetRefuseInputCapitalLetterStatus,
	GTextBoxEx_SetRefuseInputSymbolLetterStatus,
	GTextBoxEx_GetRefuseInputSymbolLetterStatus,
	GTextBoxEx_SetRefuseInputFullLetterStatus,
	GTextBoxEx_GetRefuseInputFullLetterStatus,
	GTextBoxEx_SetCheckMaxStatus,
	GTextBoxEx_GetCheckMaxStatus,
	GTextBoxEx_SetCheckMinStatus,
	GTextBoxEx_GetCheckMinStatus,
	GTextBoxEx_SetPasswordStatus,
	GTextBoxEx_GetPasswordStatus,
	GTextBoxEx_SetCommaStatus,
	GTextBoxEx_GetCommaStatus,
#ifndef __GDELETE_PROP_RANGE__
	GTextBoxEx_SetMaxValue,
	GTextBoxEx_GetMaxValue,
	GTextBoxEx_SetMinValue,
	GTextBoxEx_GetMinValue,
#endif/* __GDELETE_PROP_RANGE__ */
	GTextBoxEx_SetStringBuffer,
	GTextBoxEx_GetStringBuffer,
	GTextBoxEx_SetString,
	GTextBoxEx_GetString,
	GTextBoxEx_SetValue,
	GTextBoxEx_GetValue,
	GTextBoxEx_CheckBorder,
	GTextBoxEx_CheckStyle,
	GTextBoxEx_ConfirmCharacter,
	GTextBoxEx_FindCharacter,
	GTextBoxEx_SetFormatID,
	GTextBoxEx_GetFormatID,
	GTextBoxEx_CreateCommaString,
	GTextBoxEx_CheckBGEraseStatus,
	GTextBoxEx_SetBackGroundPattern,
	GTextBoxEx_GetBackGroundPattern,
#ifndef __GDELETE_PROP_FOCUS__
	GTextBoxEx_SetFocusEffect,
	GTextBoxEx_GetFocusEffect,
#endif/* __GDELETE_PROP_FOCUS__ */
	GTextBoxEx_GetCheckLetter,
	GTextBoxEx_IsSameness,
	GTextBox_SetCursorPosition,
	GTextBox_GetCursorPosition,
	/* GTextBoxメソッド */

	GTextBoxEx_SetInputMode,
	GTextBoxEx_GetInputMode,
	GTextBoxEx_SetConvertMode,
	GTextBoxEx_GetConvertMode,
	GTextBoxEx_SetCapslockMode,
	GTextBoxEx_GetCapslockMode,
};

/*
 *	<summary>		:	GTextBoxEx関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GTextBoxExオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GTextBoxEx_VMT *GWGetGTextBoxExVMT( void )
{
	return &vmt;
}

/*
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GTextBoxExオブジェクトのメモリを確保し、初期化を実施する。
 */
GTextBoxEx	*GWNewGTextBoxEx( void )
{
	unsigned char ucType,ucPlane;
	GTextBoxEx *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GTextBoxEx*)GMMemoryAlloc( ucType, ucPlane, sizeof(GTextBoxEx));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GTextBoxEx) );

	GWInitGTextBoxEx( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GTextBoxEx* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GTextBoxExオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGTextBoxEx( GTextBoxEx *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGTextBox( (GTextBox *)pSelf );

	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;
	((GBaseWindow*)pSelf)->usType = GTEXTBOXEX;

	pSelf->gcRomModeColor = 0x0000;		/* ローマ字カーソル色	*/

	pSelf->szFepBuff[0] = 0x0000;		/* ローマ字変換用バッファ	*/
	pSelf->szFepBuff[1] = 0x0000;
	pSelf->szFepBuff[2] = 0x0000;
	pSelf->szFepBuff[3] = 0x0000;

	return TRUE;
}

/*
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
 *						GTextBoxExでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GTextBoxEx )
GInheritMP( GTextBox )

/*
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
 *						GTextBoxExでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GTextBoxEx )
GEndClassCBMP()

/*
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
short GTextBoxEx_ImportProperty(void * pSelf, const GBaseWindowProperty *pImport)
{
	GTextBoxExProperty *	pProperty;

#ifdef CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if(pImport == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif

	if(GWGetGTextBoxVMT()->ImportProperty((GTextBox *)pSelf, pImport) == FALSE) {
		return FALSE;
	}

	pProperty = (GTextBoxExProperty *)pImport;

	((GTextBoxEx *)pSelf)->gcRomModeColor = pProperty->gcRomModeColor;	/* ローマ字カーソル色	*/

	return TRUE;
}

/*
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
void GTextBoxEx_ExportProperty(void *pSelf, GBaseWindowProperty *pExport)
{
	GTextBoxExProperty *	pProperty;

#ifdef CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif
#ifdef CHECK_PARAMETER
	if(pExport == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif

	GWGetGTextBoxVMT()->ExportProperty((GTextBox *)pSelf, pExport);

	pProperty = (GTextBoxExProperty *)pExport;

	pProperty->gcRomModeColor = ((GTextBoxEx *)pSelf)->gcRomModeColor;	/* ローマ字カーソル色	*/

	return;
}

/*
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
 *
 *	<histroy>		:
 *						1.64('07.06.20)	K. Hara
 *						- 親オブジェクト(GTextBox)のDeleteをコールしていなかった
 *						  ため、親オブジェクトで取得していたメモリの開放が行わ
 *						  れずメモリリークしていた。
 *						  親オブジェクトのDeleteをコールするように変更
 *
 */
void GTextBoxEx_Delete( void *pSelf )
{
	GWDC *		pDC;	/*  */
	HGDRAW		hDraw;	/*  */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return; */
	}
#endif

	/*  カレットを消去する */
	pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

	GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);

	/* 親オブジェクト(GTextBox)の処理をコールする		*/
	GWGetGTextBoxVMT()->Delete( pSelf );
}


/*
 *	<summary>		:	カレット情報取得
 *
 *	<parameter>		:	(i)void *	pSelf;	:オブジェクト
 *						(i)HGFONT	hFont;	:フォントハンドル
 *						(i)unsigned long ulCursorPos;	:文字列上のカーソル表示位置[文字数]
 *						(o)short *	pStringWidth;		:文字列全体の幅
 *						(o)short *	pCursorPosWidth;	:文字列先頭からカーソルまでの距離
 *						(o)short *	pCaretWidth;		:カレット幅
 *						(o)short *	pCaretHeight;		:カレット高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	拡張テキストボックスに設定されているキャプション文字列
 *						(pString)に表示されるカレットに関する情報を算出し、引数
 *						で渡されるポインタの先に格納して返す
 *
 *	<histroy>		:	1.64('07.06.20)	K. Hara	新規作成
 *
 */
static void GTextBoxEx_GetCaretInfo(void *pSelf, HGFONT hFont, unsigned long ulCursorPos,
									  short *pStringWidth,
									  short *pCursorPosWidth,
									  short *pCaretWidth,
									  short *pCaretHeight)
{
	GFontPattern	sizeInfo;			/*							*/

	unsigned long	i;					/* 汎用ループカウンタ		*/

#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
	}
#endif
	
	/* 引数チェック	*/
	if(pSelf == NULL || hFont == NULL) {
		*pStringWidth     = 1;				/* 文字列全体の長さ[pixel]						*/
		*pCursorPosWidth  = 1;				/* 文字列先頭からカーソル位置までの距離[pixel]	*/
		*pCaretWidth  = 0;					/* カレット描画対象となる文字の幅				*/
		*pCaretHeight = 0;					/* カレット描画対象となる文字の高さ				*/
		return;
	}

	/* 戻り値初期化		*/
	*pStringWidth     = 1;				/* 文字列全体の長さ[pixel]						*/
	*pCursorPosWidth  = 1;				/* 文字列先頭からカーソル位置までの距離[pixel]	*/
	*pCaretWidth  = hFont->pgfaAttribute->usWidth;	/* カレット描画対象となる文字の幅	*/
	*pCaretHeight = hFont->pgfaAttribute->usHeight;	/* カレット描画対象となる文字の高さ	*/

	/* 文字列幅およびキャレット位置までの文字幅を算出	*/
	sizeInfo.pcChar = ((GTextBox *)pSelf)->pString;
	for(i = 0; *sizeInfo.pcChar != (GTCHAR)'\0';i ++) {
		if(gftFunctionTable.fpGPIGetFontSizeInfo( hFont, &sizeInfo )) {
			short	nCharWidth;	/* 文字幅	*/

			nCharWidth = (sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin) * hFont->pgfaAttribute->ucXScale;
			*pStringWidth += nCharWidth;
			/* キャレット位置以前ならば...	*/
			if(i < ulCursorPos) {
				*pCursorPosWidth += nCharWidth;
			}
			if(i <= ulCursorPos) {
				*pCaretWidth  = (sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin)
												 * hFont->pgfaAttribute->ucXScale;
				*pCaretHeight = sizeInfo.nHeight * hFont->pgfaAttribute->ucYScale;
			}
		}
		sizeInfo.pcChar = sizeInfo.pcNextChar;
	}

	return;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
void GTextBoxEx_DrawControl(  void * pSelf, GWDC *pDC )
{
	GCaption		gcCaption;
	GRect			grClient;
	GRect			grInside;
	HGFONT			hFont;
	GTCHAR			*pszString = NULL;
	unsigned long	ulCursorPos;
	HGDRAW			hDraw;
	unsigned long	i,ulLength;
	GRect			grPhysical;
	short			nStringWidth;		/* 文字列幅 */
	short			nWidth;				/* カーソル位置までの文字列幅 */
	short			nCaretWidth;		/* カレット位置の文字幅 */
	short			nCaretHeight;		/* カレット位置の文字高さ */
//	short			nCaretWidth;		/* カレット位置の文字幅 */
//	short			nCaretHeight;		/* カレット位置の文字高さ */
	GBaseWindow *	pBase  = (GBaseWindow *)pSelf;
	GTextBox *		pTextBox   = (GTextBox   *)pSelf;
	GTextBoxEx *	pTextBoxEx = (GTextBoxEx *)pSelf;
	GCursor			gcuCursor;
	GBaseWindow 	*pFocusObject;		/* フォーカスオブジェクト */

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif/*CHECK_PARAMETER*/
#ifdef	CHECK_PARAMETER
	if(pDC == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif/*CHECK_PARAMETER*/

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GTextBox_VMT, pTextBox)->GetClientRect( pTextBox, &grClient );

	/* 枠描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
								GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								pTextBox->usBorderID, GWGetVmt( GTextBox_VMT, pTextBox)->CheckBorder(pTextBox));
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 1, 1, pTextBox->usBorderID, GWGetVmt( GTextBox_VMT, pTextBox)->CheckBorder(pTextBox));
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GWGetVmt( GTextBox_VMT, pTextBox)->CheckStyle(  pTextBox ) );
	GDDrawRect( hDraw, &grInside );

	/* キャプション文字列表示 */
	if( GWGetVmt( GTextBox_VMT, pTextBox)->GetCaptionStatus( pTextBox ) == TRUE
									&& pTextBox->pString != NULL )
	{
		/* フォントの取得 */
		hFont = GDSetSimpleFontResource( hDraw, pTextBox->usFontID );

		/* 文字列の間にキャレット有りか？ */
		if( _gtslen( pTextBox->pString ) > pTextBox->ulCaretPos )
		{
			/*  キャレット位置までの文字列を取得 */
			_gtsncpy( pTextBox->pSubString, pTextBox->pString, pTextBox->ulCaretPos );
			pTextBox->pSubString[pTextBox->ulCaretPos]='\0';
		}else
		{
			/*  全ての文字列を取得 */
			_gtscpy( pTextBox->pSubString, pTextBox->pString );
		}

		/*  文字列の長さでキャレット位置を取得 */
		ulCursorPos = GDGetStringLength( hDraw, pTextBox->pSubString );
		
		/* パスワード表示確認 */
		if( GWGetVmt( GTextBox_VMT, pTextBox )->GetPasswordStatus( pTextBox ) == TRUE ){
			/* パスワード表示 */
			ulLength = GDGetStringLength( hDraw, pTextBox->pString );
			_gtscpy( pTextBox->pSubString, pTextBox->pString );
			for( i = 0; i < ulLength; i++ ){
				pTextBox->pSubString[i] = '*';
			}
			pTextBox->pSubString[ulLength] = 0;
			pszString = pTextBox->pSubString;

		}else if( GWGetVmt( GTextBox_VMT, pTextBox )->GetCommaStatus( pTextBox ) == TRUE &&
				  GWGetVmt( GTextBox_VMT, pTextBox )->GetFocusStatus( pTextBox ) == FALSE){
			GWGetVmt( GTextBox_VMT, pTextBox)->CreateCommaString( pTextBox );
			pszString = pTextBox->pSubString;
		}else{
			/* 通常表示 */
			/* 全ての文字列を取得 */
			pszString = pTextBox->pString;
		}
		/* 文字描画エリアのマージン調整 */
		GRDuplicateRect( &grInside, &grPhysical );
		grPhysical.nXmin = (short)(grPhysical.nXmin + pTextBox->gcCaption.nLeftMargin);
		grPhysical.nXmax = (short)(grPhysical.nXmax - pTextBox->gcCaption.nRightMargin);
		grPhysical.nYmin = (short)(grPhysical.nYmin + pTextBox->gcCaption.nTopMargin);
		grPhysical.nYmax = (short)(grPhysical.nYmax - pTextBox->gcCaption.nBottomMargin);
		if( grPhysical.nXmin > grPhysical.nXmax )
		{
			return;
		}
		if( grPhysical.nYmin > grPhysical.nYmax )
		{
			return;
		}

		/**/
		GTextBoxEx_GetCaretInfo(pSelf, hFont, ulCursorPos,
				&nStringWidth,
				&nWidth,
				&nCaretWidth,
				&nCaretHeight);

		/* 「非フォーカス」かつ「ブリンクする」かつ
		   「ブリンクタイプは表示・非表示」かつ「ブリンク状態ON」
			以外の場合 */
		if( !( GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == FALSE
			&& GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkEnableStatus( pTextBox ) == TRUE
			&& GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkType( pTextBox ) == GCBLINK_CHANGE_VISIBLE_STRING
			&& GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkStatus( pTextBox ) == GCBLINK_BLINK_ON ) ){
			/*--------------------------------*/
			/* カレットの描画 */
			/* フォーカス有り、キャレット有り表示か？ */
			if((GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == TRUE)
			&& (GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusEffect( pTextBox ) == GFOCUS_EFFECT_CURSOR))
			{
				/*-----------*/
				/* 文字の描画 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcuCursor.ucType = 0x80;
				if(pBase->ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
					gcuCursor.ucType |= GPI_CARET_INP_ROMA;
				}
				if(pBase->ulStyle & GTEXTBOXEX_CAPSLOCK_ON) {
					gcuCursor.ucType |= GPI_CARET_CAPSLOCK_ENABLE;
				}
				if(pBase->ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
					gcuCursor.ucType |= GPI_CARET_OVERWRITE_MODE;
				}
				GDShowCaret(hDraw, gcuCursor.ucType, 0, 0, 0, 0, 0);	/* 一旦消す */
				gcuCursor.ucType |= GPI_CARET_SHOW;
				gcuCursor.gcColor = pTextBoxEx->gcRomModeColor;
				GDDrawCaptionCursorString( hDraw, &grInside, &((GTextBox*)pSelf)->gcCaption, &gcuCursor, ulCursorPos, pszString );
			}else {
				/* 「非フォーカス」かつ「スクロール状態が停止ではない」かつ
					「スクロールアクションがスクロールまたはエンド」*/
				if(  GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == FALSE
				  && GWGetVmt( GTextBox_VMT, pTextBox)->GetCaptionScrollStatus( pTextBox ) != GCSCROLL_STATUS_STOP
				  && ( ((GControl*)pTextBox)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL 
				    || ((GControl*)pTextBox)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){
					/* スクロール表示 */
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&(pTextBox)->gcCaption, pszString, ((GControl*)pTextBox)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pTextBox)->gcsScroll.lScrollPosition );
				
				}else{
					/* 通常表示 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
					GDDrawCaptionString( hDraw, &grInside, &pTextBox->gcCaption, pszString );
				}

				/* 画面切換え時にフォーカスありの拡張テキストボックスでカレット描画後、フォーカスなしの */
				/* 拡張テキストボックス描画でカレットを消す処理が行われないようにするため、フォーカスオ */
				/* ブジェクトが拡張テキストボックスでない場合カレットを消す								*/
				pFocusObject = (GBaseWindow*)GWGetVmt(GScreen_VMT, GWGetScreen())->GetFocus(GWGetScreen());

				if(pFocusObject == NULL){
					/* カレットを消す */
					GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
				else if(GWGetVmt(GBaseWindow_VMT, pFocusObject)->GetType(pFocusObject) != GTEXTBOXEX)
				{
					/* カレットを消す */
					GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
				/* 拡張テキストの設定が「フォーカス時カーソル表示しない」場合カレットを消す					*/
				else if( (GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == TRUE)
				 	  && (GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusEffect( pTextBox ) == GFOCUS_EFFECT_NON) )
				{
					/* カレットを消す */
					GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
			}
		}
		GFReleaseFont( hFont );
	}

	/* ブリンク設定「する」でブリンク状態がON */
	if( GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkEnableStatus( pTextBox ) == TRUE 
	 && GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkStatus( pTextBox ) == GCBLINK_BLINK_ON )
	{
		/* 非フォーカス時 */
		if( !(GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == TRUE ) ){
			/* ブリンク時文字色変える場合 */
			if( GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkType( pTextBox ) == GCBLINK_CHANGE_STRING_COLOR ){
				hFont = GDSetSimpleFontResource( hDraw, pTextBox->usFontID ); /* 登録 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcCaption = pTextBox->gcCaption;
				gcCaption.gcColor = GCBGetCaptionBlinkColor( &((GControl*)pTextBox)->gcbBlink );
				/* 「非フォーカス」かつ「スクロール状態が"停止"でない」かつ
					「スクロール動作状態がスクロール中またはスクロール終わり」
				*/
				if( GWGetVmt( GTextBox_VMT, pTextBox)->GetFocusStatus( pTextBox ) == FALSE
					&& GWGetVmt( GTextBox_VMT, pTextBox)->GetCaptionScrollStatus( pTextBox ) != GCSCROLL_STATUS_STOP
					&& ( ((GControl*)pTextBox)->gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL
					|| ((GControl*)pTextBox)->gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&gcCaption, pszString, ((GControl*)pTextBox)->gcsScroll.gcspProperty.ucStartPosition, ((GControl*)pTextBox)->gcsScroll.lScrollPosition ); /* 描画 */
				}else{
					/* 通常表示 */
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pszString );
				}
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
				GFReleaseFont( hFont );								  /* 開放 */
			}else if( GWGetVmt( GTextBox_VMT, pTextBox)->GetBlinkType( pTextBox ) == GCBLINK_CHANGE_WHOLE_COLOR ){
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
				GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &((GControl*)pTextBox)->gcbBlink ) );	/* 塗潰しブラシ設定	*/
				GDDrawRect( hDraw, &grInside );
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			}
		}
	}

	return;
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
 *	<histroy>		:
 *						1.64('07.09.04)	Y. Kanbara
 *						- ローマ字入力モードの場合、カーソル移動先で
 *						バッファに蓄えた文字が表示される不具合を修正。
 *						ローマ字入力モードで左右を押下した場合キーを
 *						無効にする処理を追加。	
 *
 */
long GTextBoxEx_KeyPress( void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	int		nLen;
	GTextBoxEx *pTextBoxEx = (GTextBoxEx *)pSelf;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif/*CHECK_PARAMETER*/

	nLen = _gtslen(&pTextBoxEx->szFepBuff[0]);
	if(nLen > 0)
	{	
	if(usKeyCode == GK_BACKSPACE) {
			pTextBoxEx->szFepBuff[nLen - 1] = '\0';
		}
		/* 左右キーが入力されるとバッファクリア */
		else if(usKeyCode == GK_LEFT) {
			pTextBoxEx->szFepBuff[0] = 0x0000;
		}
		/* 右キーは最後で無いならクリア */
		else if(usKeyCode == GK_RIGHT && ((GTextBox*)pSelf)->ulCaretPos < _gtslen(((GTextBox*)pSelf)->pString)){
			pTextBoxEx->szFepBuff[0] = 0x0000;
		}
	}

#if	0	/* デバッグ用コードです*/
	/* 特殊キーの処理を記述									*/
	else if(usKeyCode == KEY_INSERT) {	/*  Insert Key */
		/* 挿入/上書きモードを切り換える		*/
		((GBaseWindow *)pSelf)->ulStyle ^= GTEXTBOXEX_INPUTMODE_OVERWRITE;
		GWGetVmt(GTextBoxEx_VMT, pSelf)->AddRefreshRect(pSelf, NULL, 0);
	}
	else if(usKeyCode == KEY_ROM) {	/*  */
		/* 通常/ローマ字入力モードを切り換える	*/
		((GBaseWindow *)pSelf)->ulStyle ^= GTEXTBOXEX_CONVERTMODE_ROM;
		GWGetVmt(GTextBoxEx_VMT, pSelf)->AddRefreshRect(pSelf, NULL, 0);
	}
#endif	/**/

	/* 親オブジェクト(GTextBox)の処理をコールする			*/
	return GWGetGTextBoxVMT()->KeyPress(pSelf, usKeyCode, ulStatus);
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
 *	<histroy>		:
 *						1.64('07.09.04)	Y. Kanbara
 *						- "j"+"a"が"ｼﾞｬ"にならず"ｼﾞ"になる不具合修正。		
 *						入力された文字数を元に変換後の文字数を設定していた
 *						ため、変換後の文字数が変換前の文字数より大きい場合に
 *						正しく出力されなかった。
 *						変換後の文字数の最大4を元に出力するように修正。
 *
 */
void GTextBoxEx_Char(void *pSelf, unsigned short usCharCode, unsigned long ulStatus)
{
	GWDC *		pDC;
	HGDRAW		hDraw;
	GTextBox *	pTextBox   = (GTextBox   *)pSelf;
	GTextBoxEx *pTextBoxEx = (GTextBoxEx *)pSelf;
	GTCHAR *	pcNextChar;
	short		fFEP = FALSE;	/* カナ変換中TRUE	*/

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif/*CHECK_PARAMETER*/

	/* カナ変換がポーティングされていれば...	*/
	if(gftFunctionTable.fpGPIConvRomaToKana != NULL) {
		GTCHAR *	pszKanaBuff;
		int			i, nLen;
		short		nResult;

		/* 変換モードがローマ字モードならば...					*/
		if(((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
			/* ローマ字カナ変換	*/
			nLen = _gtslen(&pTextBoxEx->szFepBuff[0]);
			pTextBoxEx->szFepBuff[nLen    ] = (GTCHAR)usCharCode;	/* 一旦バッファに保存	*/
			pTextBoxEx->szFepBuff[nLen + 1] = 0x0000;				/*						*/
			nResult = gftFunctionTable.fpGPIConvRomaToKana(&pTextBoxEx->szFepBuff[0], &pszKanaBuff);
			if(nResult == GPI_R2K_MATCH) {
				/* 一旦入力した確定前のアルファベットを消す */
				for(i = 0; i < nLen; i++) {
					GWGetGTextBoxVMT()->KeyPress(pSelf, GK_BACKSPACE, ulStatus);
				}
				/* 上書きモードの場合は、確定したカナ文字分の文字を消去する */
				if(((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
					nLen = _gtslen(pszKanaBuff);
					if(nLen > 0) {
						for(i = 0; i < nLen; i++) {
							GWGetGTextBoxVMT()->KeyPress(pSelf, GK_DELETE, ulStatus);
						}
					}
				}
				/* 確定したカナ文字列を入力		*/
				while(*pszKanaBuff) {
					GWGetGTextBoxVMT()->Char(pSelf, *pszKanaBuff, ulStatus);
					pszKanaBuff++;
				}
				pTextBoxEx->szFepBuff[0] = 0x0000;		/* バッファクリア	*/
				return;
			}
			else if(nResult == GPI_R2K_NONE) {
				pTextBoxEx->szFepBuff[0] = 0x0000;		/* バッファクリア	*/
			}
			else {
				fFEP = TRUE;		/* 変換中		*/
			}
		}
	}

	/* 入力モードが上書きモードならば、カーソル位置の文字を	*/
	/* 削除してから従来の処理をコールする					*/
	if((((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) && !fFEP) {
		/* 描画ハンドル取得		*/
		pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
		hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

		if(pTextBox->ulCaretPos < _gtslen(pTextBox->pString)) {
			pcNextChar = GDGetNextChar(hDraw, pTextBox->pString, &pTextBox->pString[pTextBox->ulCaretPos]);
			_gtscpy(pTextBox->pSubString, pcNextChar);
			_gtscpy(&pTextBox->pString[pTextBox->ulCaretPos], pTextBox->pSubString);
		}

	}

	/* 変換モードが通常モードならば...					*/
	/* 親オブジェクト(GTextBox)の処理をコールする		*/
	if(fFEP) {	/* 変換中ならば一時的に入力制限を広げ、確定前の文字を入力させる	*/
		((GTextBox *)pSelf)->ulLimitLength += 3;
	}
	GWGetGTextBoxVMT()->Char(pSelf, usCharCode, ulStatus);
	if(fFEP) {	/* 元に戻す														*/
		((GTextBox *)pSelf)->ulLimitLength -= 3;
	}

	return;
}

/*
 *	<summary>	:	入力モード設定
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *					(i)short nMode;		:入力モード
 *											(GTEXTBOXEX_INPUTMODE_INSERT/
											 GTEXTBOXEX_INPUTMODE_OVERWRITE)
 *
 *	<return>	:	設定前の入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_SetInputMode(void *pSelf, short nMode)
{
	GBaseWindow *	pBaseWindow;	/*  */

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/**/
	pBaseWindow = (GBaseWindow *)pSelf;

	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_INPUTMODE_OVERWRITE:
			pBaseWindow->ulStyle |= GTEXTBOXEX_INPUTMODE_OVERWRITE;
			break;
		case GTEXTBOXEX_INPUTMODE_INSERT:
			pBaseWindow->ulStyle &= (~GTEXTBOXEX_INPUTMODE_OVERWRITE);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GWGetVmt(GTextBoxEx_VMT, pSelf)->AddRefreshRect(pSelf, NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	入力モード取得
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>	:	設定されている入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_GetInputMode(void *pSelf)
{
#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return GTEXTBOXEX_INPUTMODE_INSERT;
	}
#endif/*CHECK_PARAMETER*/

	/* スタイルで戻り値を変更	*/
	if(((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
		return GTEXTBOXEX_INPUTMODE_OVERWRITE;
	}
	else {
		return GTEXTBOXEX_INPUTMODE_INSERT;
	}
}

/*
 *	<summary>	:	入力文字変換モード設定
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *					(i)short nMode;		:入力モード
 *											(GTEXTBOXEX_CONVERTMODE_NONE/
											 GTEXTBOXEX_CONVERTMODE_ROM)
 *
 *	<return>	:	設定前の入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_SetConvertMode(void *pSelf, short nMode)
{
	GBaseWindow *	pBaseWindow;	/*  */

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/**/
	pBaseWindow = (GBaseWindow *)pSelf;

	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_CONVERTMODE_ROM:
			pBaseWindow->ulStyle |= GTEXTBOXEX_CONVERTMODE_ROM;
			break;
		case GTEXTBOXEX_CONVERTMODE_NONE:
			pBaseWindow->ulStyle &= (~GTEXTBOXEX_CONVERTMODE_ROM);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GWGetVmt(GTextBoxEx_VMT, pSelf)->AddRefreshRect(pSelf, NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	入力文字変換モード取得
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>	:	設定されている変換モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_GetConvertMode(void *pSelf)
{
#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return GTEXTBOXEX_CONVERTMODE_NONE;
	}
#endif/*CHECK_PARAMETER*/

	/* スタイルで戻り値を変更	*/
	if(((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
		return GTEXTBOXEX_CONVERTMODE_ROM;
	}
	else {
		return GTEXTBOXEX_CONVERTMODE_NONE;
	}
}

/*
 *	<summary>	:	CapsLock状態設定
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *					(i)short nMode;		:CapsLock状態
 *											(GTEXTBOXEX_CAPSLOCK_ON/GTEXTBOXEX_CAPSLOCK_OFF)
 *
 *	<return>	:	設定前のCapsLock状態が返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_SetCapslockMode(void *pSelf, short nMode)
{
	GBaseWindow *	pBaseWindow;	/*  */

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/**/
	pBaseWindow = (GBaseWindow *)pSelf;

	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_CAPSLOCK_ON:
			pBaseWindow->ulStyle |= GTEXTBOXEX_CAPSLOCK_ON;
			break;
		case GTEXTBOXEX_CAPSLOCK_OFF:
			pBaseWindow->ulStyle &= (~GTEXTBOXEX_CAPSLOCK_ON);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GWGetVmt(GTextBoxEx_VMT, pSelf)->AddRefreshRect(pSelf, NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	CapsLock状態取得
 *
 *	<parameter>	:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>	:	設定されているCapsLock状態が返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GTextBoxEx_GetCapslockMode(void *pSelf)
{
#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return GTEXTBOXEX_CAPSLOCK_OFF;
	}
#endif/*CHECK_PARAMETER*/

	/* スタイルで戻り値を変更	*/
	if(((GBaseWindow *)pSelf)->ulStyle & GTEXTBOXEX_CAPSLOCK_ON) {
		return GTEXTBOXEX_CAPSLOCK_ON;
	}
	else {
		return GTEXTBOXEX_CAPSLOCK_OFF;
	}
}

/*
 *	<summary>		:	表示/非表示の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	非表示
 *												TRUE:	表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示/非表示状態を設定する。
 *						表示/非表示を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		: 
 *
 */
void	GTextBoxEx_SetVisibleStatus(void *pSelf, short fStatus)
{
#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return;
	}
#endif/*CHECK_PARAMETER*/

	/* 非表示ならばカレットを消去する		*/
	if(!fStatus) {
		GWDC *	pDC = GWGetVmt(GScreen_VMT, GWGetScreen())->GetWDC(GWGetScreen());
		HGDRAW	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

		GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
	}

	/* 親オブジェクト(GTextBox)の処理をコールする		*/
	GWGetGTextBoxVMT()->SetVisibleStatus(pSelf, fStatus);
}

