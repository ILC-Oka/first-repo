#include <stdlib.h>
#include <string.h>
#include <gnumbmp.h>
#include <gscreen.h>

#include "genifa.h"
#include "gprivate.h"

/*
 *	<summary>		:	GNumbmp用関数テーブル
 *
 *	<description>	:	GNumbmpおよびその親クラスで定義している関数
 *						テーブル構造体である。GNumbmpおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GNumbmp_VMT vmt=
{
		/* GControl	>> */
	/* GBaseWindow	>> */
	GNumbmp_MessageProcedure,
	GNumbmp_CallBackMessageProcedure,
	GNumbmp_GetType,
	GNumbmp_GetID,
	GNumbmp_GetXPosition,
	GNumbmp_GetYPosition,
	GNumbmp_GetPosition,
	GNumbmp_GetWidth,
	GNumbmp_GetHeight,
	GNumbmp_GetSize,
	GNumbmp_SetBounds,
	GNumbmp_GetBounds,
	GNumbmp_CalcClientRect,
	GNumbmp_GetClientRect,
	GNumbmp_ClientToScreen,
	GNumbmp_GetStyle,
	GNumbmp_SetVisibleStatus,
	GNumbmp_GetVisibleStatus,
	GNumbmp_SetEnableStatus,
	GNumbmp_GetEnableStatus,
	GNumbmp_SetConsumableStatus,
	GNumbmp_GetConsumableStatus,
	GNumbmp_SetCaptionStatus,
	GNumbmp_GetCaptionStatus,
	GNumbmp_SetFocusStatus,
	GNumbmp_GetFocusStatus,
	GNumbmp_SetStyleStatus,
	GNumbmp_GetStyleStatus,
	GNumbmp_SetParent,
	GNumbmp_GetParent,
	GNumbmp_SetFocusInformation,
	GNumbmp_GetFocusInformation,
	GNumbmp_Create,
	GNumbmp_Delete,
	GNumbmp_ImportProperty,
	GNumbmp_ExportProperty,
	GNumbmp_Paint,
	GNumbmp_OnDraw,
	GNumbmp_OnNcDraw,
	GNumbmp_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GNumbmp_MouseMove,
	GNumbmp_OnMouseMove,
	GNumbmp_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GNumbmp_LButtonPress,
	GNumbmp_OnLButtonPress,
	GNumbmp_OnNcLButtonPress,
	GNumbmp_LButtonRelease,
	GNumbmp_OnLButtonRelease,
	GNumbmp_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GNumbmp_RButtonPress,
	GNumbmp_OnRButtonPress,
	GNumbmp_OnNcRButtonPress,
	GNumbmp_RButtonRelease,
	GNumbmp_OnRButtonRelease,
	GNumbmp_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GNumbmp_KeyPress,
	GNumbmp_KeyRelease,
	GNumbmp_SetFocus,
	GNumbmp_KillFocus,
	GNumbmp_Timer,
	GNumbmp_User,
	GNumbmp_Char,
	GNumbmp_Close,
	GNumbmp_DeleteChild,
	GNumbmp_SetMemorySpace,
	GNumbmp_GetMemorySpace,
	GBaseWindow_SetDrawForceStatus,
	GNumbmp_GetDrawForceStatus,
	GNumbmp_SetRedrawStatus,
	GNumbmp_GetRedrawStatus,
	GNumbmp_ClearDrawStatus,
	GNumbmp_AddDirtyRect,
	GNumbmp_SetPrevTimerObject,
	GNumbmp_GetPrevTimerObject,
	GNumbmp_SetNextTimerObject,
	GNumbmp_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GNumbmp_AddDirtyRectLayer,
	GNumbmp_SetDrawForceStatusLayer,
	GNumbmp_GetDrawForceStatusLayer,
	GNumbmp_SetRedrawStatusLayer,
	GNumbmp_GetRedrawStatusLayer,
	GNumbmp_SetLayerID,
	GNumbmp_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GNumbmp_HoldImageData,
	GNumbmp_GetImageData,
	GNumbmp_CleanImageData,
	GNumbmp_Active,
	GNumbmp_OnActive,
	GNumbmp_SetActiveStatus,
	GNumbmp_GetActiveStatus,

	GNumbmp_OnCreate,
	GNumbmp_PreDelete,
	GNumbmp_PreKeyPress,
	GNumbmp_PreKeyRelease,
	GNumbmp_OnUser,
	GNumbmp_PrePress,
	GNumbmp_PreRelease,
	GNumbmp_PrePaint,
	GNumbmp_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GNumbmp_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GNumbmp_OnUpdateDB,	/* GUIデータベース対応 */
	GNumbmp_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GNumbmp_CallBackMessage,
	GNumbmp_SetPrevBlinkControl,
	GNumbmp_GetPrevBlinkControl,
	GNumbmp_SetNextBlinkControl,
	GNumbmp_GetNextBlinkControl,
	GNumbmp_SetBlinkStatus,
	GNumbmp_GetBlinkStatus,
	GNumbmp_SetBlinkEnableStatus,
	GNumbmp_GetBlinkEnableStatus,
	GNumbmp_StartCaptionBlink,
	GNumbmp_StopCaptionBlink,
	GNumbmp_SetBlinkType,
	GNumbmp_GetBlinkType,
	GNumbmp_SetPrevScrollControl,
	GNumbmp_GetPrevScrollControl,
	GNumbmp_SetNextScrollControl,
	GNumbmp_GetNextScrollControl,
	GNumbmp_StartCaptionScroll,
	GNumbmp_StopCaptionScroll,
	GNumbmp_PauseCaptionScroll,
	GNumbmp_RestartCaptionScroll,
	GNumbmp_SetCaptionScrollStatus,
	GNumbmp_GetCaptionScrollStatus,
	GNumbmp_IsCaptionOutOfBounds,
	GNumbmp_SetCaptionScrollDelayTime,
	GNumbmp_GetCaptionScrollDelayTime,
	GNumbmp_SetCaptionScrollRefreshTime,
	GNumbmp_GetCaptionScrollRefreshTime,
	GNumbmp_SetCaptionScrollMovementValue,
	GNumbmp_GetCaptionScrollMovementValue,
	GNumbmp_SetCaptionScrollStartPosition,
	GNumbmp_GetCaptionScrollStartPosition,
	GNumbmp_SetCaptionScrollPosition,
	GNumbmp_GetCaptionScrollPosition,
	GNumbmp_IsCaptionScrollFinish,
	GNumbmp_SetCaptionScrollEnable,
	GNumbmp_GetCaptionScrollEnable,
	GNumbmp_UpdateScroll,
	GNumbmp_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GNumbmp_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GNumbmpメソッド */
	GNumbmp_ChangeCalcMode,
	GNumbmp_SetNumberString,
	GNumbmp_GetNumberString,
	GNumbmp_SetNumBitmapDataID,
	GNumbmp_GetNumBitmapDataID,
	GNumbmp_SetDigit,
	GNumbmp_GetDigit,
};

/*
 *	<summary>		:	GNumbmp用内部関数プロトタイプ宣言
 *
 *	<description>	:	GNumbmp用の内部関数のプロトタイプを宣言である。
 *						
 *						
 */
static short GNumbmp_CalcStringRect( void* pSelf );
static void GNumbmp_ConvertNumBitmapImageID( void* pSelf );
static short GNumbmp_AllocWorkBuffer( void* pSelf );
static void GNumbmp_FreeWorkBuffer( void* pSelf );

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	GNumbmp関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GNumbmpオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GNumbmp_VMT *GWGetGNumbmpVMT( void )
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
 *	<description>	:	GNumbmpオブジェクトのメモリを確保し、初期化を実施する。
 */
GNumbmp* GWNewGNumbmp( void )
{
	unsigned char ucType,ucPlane;
	GNumbmp *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GNumbmp*)GMMemoryAlloc( ucType, ucPlane, sizeof(GNumbmp));
	if( pNewObject == NULL )
		return NULL;

	memset( pNewObject, 0, sizeof(GNumbmp) );

	GWInitGNumbmp( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GNumbmp* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GNumbmpオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGNumbmp( GNumbmp* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GNUMBMP;

	pSelf->usNumBitmapID	= 0;
	pSelf->usDigit			= 0;
	pSelf->pNumberString	= NULL;
	pSelf->pStringRect		= NULL;
	pSelf->pusImageID		= NULL;
	pSelf->ucAutoCalcMode	= TRUE;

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
 *						GNumbmpでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GNumbmp )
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
 *						GNumbmpでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GNumbmp )
GEndClassCBMP()




/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GNumBmpProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGNumbmpオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGNumBmpProperty*にキャストしている。
 *						引数にはGNumBmpProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GNumbmp_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GNumBmpProperty *pProperty;
	short nRet;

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

	pProperty = (GNumBmpProperty*)pImport;

	((GNumbmp*)pSelf)->usNumBitmapID = pProperty->usNumBitmapID;
	((GNumbmp*)pSelf)->usDigit = pProperty->usDigit;

	/* 桁数に応じた作業用領域を確保する */
	nRet = GNumbmp_AllocWorkBuffer( (GNumbmp*)pSelf );

	return nRet;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GNumBmpProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GNumbmpオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGNumBmpProperty*にキャストしている。
 *						引数にはGNumBmpProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GNumbmp_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{
	GNumBmpProperty *pProperty;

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

	pProperty = (GNumBmpProperty*)pExport;

	pProperty->usNumBitmapID = ((GNumbmp*)pSelf)->usNumBitmapID;
	pProperty->usDigit = ((GNumbmp*)pSelf)->usDigit;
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
 *	<description>	:	GNumbmpオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GNumbmp_DrawControl( void * pSelf, GWDC *pDC )
{
	GRect grClient;
	HGDRAW hDraw;
	GRect grClip;			/* クリッピング領域矩形 */
	GRect grClipClient;		/*クリッピング領域とクライアント領域のAND*/
	short i;
	short nStrLen;	/* 現在設定されている文字列長 */
	GRect grDigit;			/* 各桁の表示領域矩形 */
	GRect grInceptRect;		/* 各桁の矩形とクリッピング領域、クライアント領域の重畳矩形 */
	GLine glDigit;			/* [X]表示用 */
	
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
	GWGetVmt( GNumbmp_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* クリッピング領域取得 */
	GDGetClipRect(hDraw, &grClip);

	/*クライアント領域とクリッピング領域のAND*/
	if(GRInceptRect(&grClient, &grClip, &grClipClient) == FALSE ){
		/*クライアント領域とクリッピング領域が重なっていない場合、無処理*/
		return;
	}

	/* 文字数の取得 */
	nStrLen = (short)_gtslen( ((GNumbmp*)pSelf)->pNumberString );

	/* 各桁に対する処理 */
	for(i=0; i < nStrLen; i++) {
		/* 各桁の矩形領域取得 */
		GRDuplicateRect( &(((GNumbmp*)pSelf)->pStringRect[i]), &grDigit );

		/* 1文字分の領域とクリッピング領域が重なるかどうかの判定 */
		if(GRInceptRect(&grDigit, &grClipClient, &grInceptRect) == TRUE) {
			if(((GNumbmp*)pSelf)->pusImageID[i] != 0) {
				/* イメージIDに対応した画像の表示 */
				/*1文字分の領域、クリッピング領域、クライアント領域のAND領域内に描画*/
				GDDrawImageResource( hDraw, ((GNumbmp*)pSelf)->pusImageID[i], 
									(short)(grDigit.nXmin),
									(short)(grDigit.nYmin),
									(short)(grDigit.nXmax - grDigit.nXmin + 1),
									(short)(grDigit.nYmax - grDigit.nYmin + 1)
									);
			} else {
				/* 表示すべきイメージが存在しない(非対応文字)ため、[X]を表示 */

				/*コントロール領域からはみ出す場合は描画を行わない*/
				if( (grDigit.nXmax <= grClipClient.nXmax) && (grDigit.nYmax <= grClipClient.nYmax) ){
						
					/* 描画属性の設定 >> */
					GDSetPenColor( hDraw, 0 );		/* 線色:黒(0)[Lab限定] */
					GDSetPenSize( hDraw, 1, 1 );	/* 線サイズ:1x1 */
					GDSetPenDash( hDraw, 0 );		/* 線パタン:0(実線) */
					GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW, 1 );	
													/* 塗りつぶしパターン：背景塗りつぶし、背景色：白(1)[Lab限定] */
					/* 描画属性の設定 << */

					GDDrawRect( hDraw, &grDigit );	/*背景矩形描画*/

					GLSetLine( &glDigit, grDigit.nXmin, grDigit.nYmin, grDigit.nXmax, grDigit.nYmax );
					GDDrawLine( hDraw, &glDigit );								/*直線描画(1)*/
					
					GLSetLine( &glDigit, grDigit.nXmax, grDigit.nYmin, grDigit.nXmin, grDigit.nYmax );
					GDDrawLine( hDraw, &glDigit );								/*直線描画(2)*/
				}
			}
		}
	}
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	領域自動計算モード変更
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucMode; :自動計算モード
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	表示領域の領域自動計算モードの変更を行う。
 *						ucModeにTRUEを設定した場合、領域自動計算ONとなる。
 *						ucModeにFALSEを設定した場合、領域自動計算OFFとなる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GNumbmp_ChangeCalcMode( void * pSelf, unsigned char ucMode )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( ucMode==TRUE ){
		((GNumbmp*)pSelf)->ucAutoCalcMode = TRUE;
	
		/*文字列描画領域の再計算*/
		GNumbmp_CalcStringRect(pSelf);
		/*コントロール全体を再描画*/
		GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
	}
	else{
		((GNumbmp*)pSelf)->ucAutoCalcMode = FALSE;
	}

	return TRUE;
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示用文字列の設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GTCHAR *pNumString; :表示用文字列
 *						
 *	<return>		:	処理ステータス
 *
 *	<description>	:	指定した文字列を表示用文字列として設定し、必要であれば表示更新処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						pNumStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						表示用文字列に含まれる文字がビットマップテキストリソースの文字コードに含まれない場合：
 *						戻り値FALSE
 */
short GNumbmp_SetNumberString( void * pSelf, GTCHAR *pNumString )
{
	short i;
	short nLen;
	short nIsAllReDraw = FALSE;	/* 前面再描画フラグ */

	short nRet;

	GTCHAR orgString[MAX_DIGIT_NUM+1]; /* 元の文字列を保持 */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNumString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	if( _gtscmp(pNumString, ((GNumbmp*)pSelf)->pNumberString) == 0 ){
		/*表示用文字列が、現在の文字列と同じ場合、無処理*/
		return TRUE;
	}
	
	if( ( _gtslen( ((GNumbmp*)pSelf)->pNumberString ) )
		|| ( ((GNumbmp*)pSelf)->ucAutoCalcMode==FALSE ) ){
		/*元の文字列が空の場合と自動計算なしの場合は、全面再描画をする*/
		nIsAllReDraw = TRUE;
	}else{
		/*再描画範囲を自動計算する場合は、元の文字列が必要*/
		_gtscpy( orgString, ((GNumbmp*)pSelf)->pNumberString );
	}


	/*表示用文字列のコピー*/
	memset( ((GNumbmp*)pSelf)->pNumberString, 0, ( sizeof(GTCHAR) * ( ((GNumbmp*)pSelf)->usDigit + 1 ) ) );
	nLen = (short)min( ((GNumbmp*)pSelf)->usDigit, _gtslen( pNumString ) );
	_gtsncpy( ((GNumbmp*)pSelf)->pNumberString, 
								pNumString , ((GNumbmp*)pSelf)->usDigit );


	/*桁ごとのイメージの設定*/
	GNumbmp_ConvertNumBitmapImageID( (GNumbmp*)pSelf );
	
	
	/*自動領域計算ONの場合*/
	if( nIsAllReDraw == FALSE ){
		GRect grTempRect, grUnionRect;		/*再描画領域結合用矩形*/
		GRect grOldRect[MAX_DIGIT_NUM];				/*変更前の文字描画領域格納用*/
		unsigned char ucChangedWidth = FALSE;		/*幅変更フラグ*/

		/*変更前の文字描画領域を保存*/
		memcpy( grOldRect, ((GNumbmp*)pSelf)->pStringRect, MAX_DIGIT_NUM*sizeof(GRect) );

		/*文字描画領域の再計算*/
		nRet=GNumbmp_CalcStringRect(pSelf);
		if( nRet==FALSE ){
			return FALSE;
		}

		for( i=0; i<((GNumbmp*)pSelf)->usDigit; i++){
			/*直前までに、描画領域の幅が変化している場合、それ以降の桁は全て再描画される*/
			if( ucChangedWidth == TRUE ){
				/*無条件に描画領域に追加*/
				GRUnionRect( &grUnionRect, &(((GNumbmp*)pSelf)->pStringRect[i]), &grUnionRect );
				GRUnionRect( &grUnionRect, &grOldRect[i], &grUnionRect );
			}
			
			/*直前までの描画領域の幅に変化がない場合*/
			else{

					/*描画領域に変化がない場合*/
					if( (GREqualRect( &(((GNumbmp*)pSelf)->pStringRect[i]), &grOldRect[i] ))==TRUE ){
						GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, &(((GNumbmp*)pSelf)->pStringRect[i]), TRUE );
					}
					/*描画領域の幅が変化した場合*/
					else if( (((GNumbmp*)pSelf)->pStringRect[i].nXmin != grOldRect[i].nXmin) ||	(((GNumbmp*)pSelf)->pStringRect[i].nXmax != grOldRect[i].nXmax) ){
							GRUnionRect( &(((GNumbmp*)pSelf)->pStringRect[i]), &grOldRect[i], &grUnionRect );
							ucChangedWidth = TRUE;
					}
					/*描画領域の高さのみ変化した場合*/
					else{
							GRUnionRect( &(((GNumbmp*)pSelf)->pStringRect[i]), &grOldRect[i], &grTempRect );
							GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, &grTempRect, TRUE );
					}
			}
		}
		
		if( ucChangedWidth == TRUE ){
			GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, &grUnionRect, TRUE );
		}
	}

	/*前面再描画の場合*/
	else{
		/*文字描画領域の再計算*/
		nRet=GNumbmp_CalcStringRect(pSelf);
		if( nRet==FALSE ){
			return FALSE;
		}

		GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
	}
	
	return TRUE;
}


/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示用文字列の取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 * 						(o)GTCHAR *pNumString; :文字列格納バッファ
 * 						(i)long lMaxCount; :文字列格納バッファサイズ
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	文字列格納バッファに、現在の表示用文字列の内容をコピーする
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						pNumStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GNumbmp_GetNumberString( void *pSelf, GTCHAR *pNumString, long lMaxCount )
{
	unsigned long ulCount;
	GTCHAR *pNumstr;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNumString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( (pNumString == NULL) || ( lMaxCount <= 0 ) ) {
		/* 文字列バッファサイズが不正な場合 */
		return FALSE;
	}

	/*格納用バッファを初期化*/
	memset( pNumString, 0, ( sizeof(GTCHAR) * ( lMaxCount ) ) );

	/*設定されている数値文字列がNULLの場合、空の文字列を返す*/
	if( ((GNumbmp*)pSelf)->pNumberString == NULL ){
		return TRUE;
	}


	/*文字列をコピー*/
	pNumstr=((GNumbmp*)pSelf)->pNumberString;
	ulCount = min( (unsigned long)lMaxCount, _gtslen( pNumstr ) );
	_gtsncpy( pNumString, pNumstr, ulCount );

	return TRUE;
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	ビットマップテキストリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usID; :ビットマップテキストリソースID
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	ビットマップテキストリソースIDの設定と、コントロールの全画面再描画を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						usIDがビットマップリソースIDの範囲外の場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GNumbmp_SetNumBitmapDataID( void * pSelf, unsigned short usID )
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
	if ( usID<1 ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	((GNumbmp*)pSelf)->usNumBitmapID = usID;
	/*桁ごとのイメージの設定*/
	GNumbmp_ConvertNumBitmapImageID( (GNumbmp*)pSelf );
	
	/*文字列描画領域の再計算*/
	GNumbmp_CalcStringRect(pSelf);
	/*コントロール全体を再描画*/
	GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
	
	return TRUE;
}




/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	ビットマップテキストリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	ビットマップリソースID
 *
 *	<description>	:	ビットマップテキストリソースIDを戻り値として返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
unsigned short GNumbmp_GetNumBitmapDataID( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return ((GNumbmp*)pSelf)->usNumBitmapID;
}



/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示桁数設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usDigit :表示文字列の桁数
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	表示桁数の設定と、コントロールの全画面再描画を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 *						usDigitが範囲外の場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
short GNumbmp_SetDigit( void * pSelf, unsigned short usDigit )
{
	unsigned char ucType,ucPlane;
	GTCHAR gtStringBuf[MAX_DIGIT_NUM+1];
	short nRet;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (usDigit<1 || usDigit>MAX_DIGIT_NUM) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/*数値文字列を取得*/
	_gtscpy( gtStringBuf, ((GNumbmp*)pSelf)->pNumberString );
	
	/* 作業用領域を解放する */
	GNumbmp_FreeWorkBuffer( pSelf );
	
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );

	/*新たに設定した桁数分の作業領域を確保する*/
	nRet = GNumbmp_AllocWorkBuffer( (GNumbmp*)pSelf );
	if( nRet != TRUE ){
		return nRet;
	}

	/*もとの桁数より大きくなった場合、数値文字列を全て設定*/
	if( ((GNumbmp*)pSelf)->usDigit <= usDigit ){
		_gtscpy( ((GNumbmp*)pSelf)->pNumberString, gtStringBuf );
	}
	/*もとの桁数より小さくなった場合、新たに設定した桁数分設定*/
	else{
		_gtsncpy( ((GNumbmp*)pSelf)->pNumberString, gtStringBuf, usDigit );
		((GNumbmp*)pSelf)->pNumberString[usDigit]='\0';
	}
	
	/*桁数の設定*/
	((GNumbmp*)pSelf)->usDigit = usDigit;

	/*桁ごとのイメージの設定*/
	GNumbmp_ConvertNumBitmapImageID( (GNumbmp*)pSelf );
	
	/*文字列描画領域の再計算*/
	GNumbmp_CalcStringRect(pSelf);
	/*コントロール全体を再描画*/
	GWGetVmt( GNumbmp_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/07/27)
 *
 *	<summary>		:	表示桁数取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	表示桁数
 *
 *	<description>	:	表示桁数を戻り値として返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
unsigned short GNumbmp_GetDigit( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return ((GNumbmp*)pSelf)->usDigit;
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
void GNumbmp_Delete( void *pSelf )
{
	unsigned char ucType,ucPlane;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* メモリ解放処理 */
	GWGetVmt( GNumbmp_VMT, pSelf )->GetMemorySpace( pSelf, &ucType, &ucPlane );
	GNumbmp_FreeWorkBuffer( pSelf );

	/* 標準の解放処理実行 */
	GWGetGControlVMT()->Delete( pSelf );
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		（2005/07/16)
 *
 *	<summary>		:	ビットマップ表示用矩形領域計算処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	処理ステータス
 *
 *	<description>	:	各桁に対応したImage情報を基に、表示用矩形領域計算を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
static short GNumbmp_CalcStringRect( void * pSelf )
{
	short i;
	short nStrLen;
	short nXpos = 0;
	short nW;
	short nH;
	unsigned short usImageID;
	GImage* gImage;
	GRect grNoChar = {0,0,0,0};	/* 文字がリソースにないときの矩形 */
	short nDefW, nDefH;			/* [X]マークの幅、高さ */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	nStrLen = (short)_gtslen(((GNumbmp*)pSelf)->pNumberString);
	
	/* [X]表示 */
	/* 幅：(コントロールの高さ/2) */
	/* 高さ：コントロールの高さ */
	nDefH = GWGetVmt(GBaseWindow_VMT, pSelf)->GetHeight(pSelf);
	nDefW = (short)(nDefH / 2);

	/* 先頭から文字列終端まで */
	for(i=0;i<nStrLen;i++){
		/*イメージリソースIDの取得*/
		usImageID=((GNumbmp*)pSelf)->pusImageID[i];

		/* イメージIDの有効／無効判定 */
		if( usImageID != 0) {
			/* イメージリソースの幅と高さの取得 */
			gImage = GRCLoadImage( usImageID );
			nW = gImage->pImage->nWidth;
			nH = gImage->pImage->nHeight;
		} else {
			/* イメージリソース取得に失敗した場合、[X]表示 */
			nH = nDefH;
			nW = nDefW;
		}

		/* 矩形領域の計算 */
		GRSetRect( &((GNumbmp*)pSelf)->pStringRect[i],
				nXpos, 0, (short)(nXpos + nW - 1), (short)(nH - 1) );

		/* 矩形先頭位置をイメージの幅と高さ分移動させる */
		nXpos = (short)( nXpos + nW );
	}

	/* 文字列終端から最大桁数まで */
	for(;i < ((GNumbmp*)pSelf)->usDigit; i++) {
		GRDuplicateRect( &grNoChar, &((GNumbmp*)pSelf)->pStringRect[i] );
	}

	return TRUE;
}


/*
 *	<histroy>		:  1.00    M.Oebesu      関数作成		（2006/01/26)
 *
 *	<summary>		:	設定文字列に対して、ImageIDを割り当てる
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示文字列に対応したイメージIDを取得し、配列に格納する。
 *					:	本関数をコールする前に桁数（Digit)を設定しておく必要がある。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
static void GNumbmp_ConvertNumBitmapImageID( void* pSelf )
{
	short i;
	unsigned short usDigit = ((GNumbmp*)pSelf)->usDigit;
	short nStrLen;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	nStrLen = (short)_gtslen( ((GNumbmp*)pSelf)->pNumberString );

	/* ImageID配列を初期化する */
	memset( ((GNumbmp*)pSelf)->pusImageID, 0, sizeof(unsigned short) * usDigit );

	/*桁ごとのイメージの設定*/
	for( i=0; i < nStrLen; i++){
		/* 表示用文字列に対応したイメージIDを取得し、配列に格納*/
		((GNumbmp*)pSelf)->pusImageID[i] = GRCLoadNumBitmapImageID( ((GNumbmp*)pSelf)->usNumBitmapID, ((GNumbmp*)pSelf)->pNumberString[i] );
	}
}

/*
 *	<histroy>		:  1.00    M.Oebesu      関数作成		（2006/01/26)
 *
 *	<summary>		:	設定した桁数分の作業領域を確保する。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	TURE:正常終了
 *					:	FALSE:メモリ領域の確保に失敗
 *
 *	<description>	:	ビットマップテキストに必要な領域を確保し、初期化する。
 *					:	本関数をコールする前に桁数（Digit)を設定しておく必要がある。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
static short GNumbmp_AllocWorkBuffer( void* pSelf )
{
	unsigned short usDigit = ((GNumbmp*)pSelf)->usDigit;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	((GNumbmp*)pSelf)->pNumberString = 
		(GTCHAR*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GTCHAR) * (usDigit+1) );

	if( ((GNumbmp*)pSelf)->pNumberString == NULL){
		GNumbmp_FreeWorkBuffer( pSelf );
		return FALSE;
	}

	((GNumbmp*)pSelf)->pStringRect = 
		(GRect*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(GRect) * usDigit );

	if( ((GNumbmp*)pSelf)->pStringRect == NULL){
		GNumbmp_FreeWorkBuffer( pSelf );
		return FALSE;
	}
	
	((GNumbmp*)pSelf)->pusImageID = 
		(unsigned short*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, sizeof(unsigned short) * usDigit );
	
	if( ((GNumbmp*)pSelf)->pusImageID == NULL){
		GNumbmp_FreeWorkBuffer( pSelf );
		return FALSE;
	}
	/* 初期化 */
	memset( ((GNumbmp*)pSelf)->pNumberString, 0, sizeof(GTCHAR) * (usDigit+1) );
	memset( ((GNumbmp*)pSelf)->pStringRect, 0, sizeof(GRect) * usDigit );
	memset( ((GNumbmp*)pSelf)->pusImageID, 0, sizeof(unsigned short) * usDigit );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.takahashi      関数作成		（2006/02/17)
 *
 *	<summary>		:	作業領域を解放する。
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	作業領域を解放し、初期化する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値FALSE
 */
static void GNumbmp_FreeWorkBuffer( void* pSelf )
{

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( ((GNumbmp*)pSelf)->pNumberString != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GNumbmp*)pSelf)->pNumberString );
	}

	if( ((GNumbmp*)pSelf)->pStringRect != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GNumbmp*)pSelf)->pStringRect );
	}

	if( ((GNumbmp*)pSelf)->pusImageID != NULL ){
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GNumbmp*)pSelf)->pusImageID );
	}

	/* 初期化 */
	((GNumbmp*)pSelf)->pNumberString = NULL;
	((GNumbmp*)pSelf)->pStringRect = NULL;
	((GNumbmp*)pSelf)->pusImageID = NULL;
}

