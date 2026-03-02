#include <stdlib.h>
#include <string.h>
#include "gscrollbarex.h"
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GScrollBarEx用関数テーブル
 *
 *	<description>	:	GScrollBarExおよびその親クラスで定義している関数
 *						テーブル構造体である。GScrollBarExおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GScrollBarEx_VMT vmt=
{
	/* GScrollBar	>> */
	/* GControl	>> */
	/* GBaseWindow	>> */
	GScrollBarEx_MessageProcedure,
	GScrollBarEx_CallBackMessageProcedure,
	GScrollBarEx_GetType,
	GScrollBarEx_GetID,
	GScrollBarEx_GetXPosition,
	GScrollBarEx_GetYPosition,
	GScrollBarEx_GetPosition,
	GScrollBarEx_GetWidth,
	GScrollBarEx_GetHeight,
	GScrollBarEx_GetSize,
	GScrollBarEx_SetBounds,
	GScrollBarEx_GetBounds,
	GScrollBarEx_CalcClientRect,
	GScrollBarEx_GetClientRect,
	GScrollBarEx_ClientToScreen,
	GScrollBarEx_GetStyle,
	GScrollBarEx_SetVisibleStatus,
	GScrollBarEx_GetVisibleStatus,
	GScrollBarEx_SetEnableStatus,
	GScrollBarEx_GetEnableStatus,
	GScrollBarEx_SetConsumableStatus,
	GScrollBarEx_GetConsumableStatus,
	GScrollBarEx_SetCaptionStatus,
	GScrollBarEx_GetCaptionStatus,
	GScrollBarEx_SetFocusStatus,
	GScrollBarEx_GetFocusStatus,
	GScrollBarEx_SetStyleStatus,
	GScrollBarEx_GetStyleStatus,
	GScrollBarEx_SetParent,
	GScrollBarEx_GetParent,
	GScrollBarEx_SetFocusInformation,
	GScrollBarEx_GetFocusInformation,
	GScrollBarEx_Create,
	GScrollBarEx_Delete,
	GScrollBarEx_ImportProperty,
	GScrollBarEx_ExportProperty,
	GScrollBarEx_Paint,
	GScrollBarEx_OnDraw,
	GScrollBarEx_OnNcDraw,
	GScrollBarEx_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GScrollBarEx_MouseMove,
	GScrollBarEx_OnMouseMove,
	GScrollBarEx_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GScrollBarEx_LButtonPress,
	GScrollBarEx_OnLButtonPress,
	GScrollBarEx_OnNcLButtonPress,
	GScrollBarEx_LButtonRelease,
	GScrollBarEx_OnLButtonRelease,
	GScrollBarEx_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GScrollBarEx_RButtonPress,
	GScrollBarEx_OnRButtonPress,
	GScrollBarEx_OnNcRButtonPress,
	GScrollBarEx_RButtonRelease,
	GScrollBarEx_OnRButtonRelease,
	GScrollBarEx_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GScrollBarEx_KeyPress,
	GScrollBarEx_KeyRelease,
	GScrollBarEx_SetFocus,
	GScrollBarEx_KillFocus,
	GScrollBarEx_Timer,
	GScrollBarEx_User,
	GScrollBarEx_Char,
	GScrollBarEx_Close,
	GScrollBarEx_DeleteChild,
	GScrollBarEx_SetMemorySpace,
	GScrollBarEx_GetMemorySpace,
	GScrollBarEx_SetDrawForceStatus,
	GScrollBarEx_GetDrawForceStatus,
	GScrollBarEx_SetRedrawStatus,
	GScrollBarEx_GetRedrawStatus,
	GScrollBarEx_ClearDrawStatus,
	GScrollBarEx_AddDirtyRect,
	GScrollBarEx_SetPrevTimerObject,
	GScrollBarEx_GetPrevTimerObject,
	GScrollBarEx_SetNextTimerObject,
	GScrollBarEx_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GScrollBarEx_AddDirtyRectLayer,
	GScrollBarEx_SetDrawForceStatusLayer,
	GScrollBarEx_GetDrawForceStatusLayer,
	GScrollBarEx_SetRedrawStatusLayer,
	GScrollBarEx_GetRedrawStatusLayer,
	GScrollBarEx_SetLayerID,
	GScrollBarEx_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GScrollBarEx_HoldImageData,
	GScrollBarEx_GetImageData,
	GScrollBarEx_CleanImageData,
	GScrollBarEx_Active,
	GScrollBarEx_OnActive,
	GScrollBarEx_SetActiveStatus,
	GScrollBarEx_GetActiveStatus,

	GScrollBarEx_OnCreate,
	GScrollBarEx_PreDelete,
	GScrollBarEx_PreKeyPress,
	GScrollBarEx_PreKeyRelease,
	GScrollBarEx_OnUser,
	GScrollBarEx_PrePress,
	GScrollBarEx_PreRelease,
	GScrollBarEx_PrePaint,
	GScrollBarEx_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GScrollBarEx_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GScrollBarEx_OnUpdateDB,	/* GUIデータベース対応 */
	GScrollBarEx_IsMousePointInBounds,
	/* GBaseWindow	>> */

	GScrollBarEx_CallBackMessage,
	GScrollBarEx_SetPrevBlinkControl,
	GScrollBarEx_GetPrevBlinkControl,
	GScrollBarEx_SetNextBlinkControl,
	GScrollBarEx_GetNextBlinkControl,
	GScrollBarEx_SetBlinkStatus,
	GScrollBarEx_GetBlinkStatus,
	GScrollBarEx_SetBlinkEnableStatus,
	GScrollBarEx_GetBlinkEnableStatus,
	GScrollBarEx_StartCaptionBlink,
	GScrollBarEx_StopCaptionBlink,
	GScrollBarEx_SetBlinkType,
	GScrollBarEx_GetBlinkType,
	GScrollBarEx_SetPrevScrollControl,
	GScrollBarEx_GetPrevScrollControl,
	GScrollBarEx_SetNextScrollControl,
	GScrollBarEx_GetNextScrollControl,
	GScrollBarEx_StartCaptionScroll,
	GScrollBarEx_StopCaptionScroll,
	GScrollBarEx_PauseCaptionScroll,
	GScrollBarEx_RestartCaptionScroll,
	GScrollBarEx_SetCaptionScrollStatus,
	GScrollBarEx_GetCaptionScrollStatus,
	GScrollBarEx_IsCaptionOutOfBounds,
	GScrollBarEx_SetCaptionScrollDelayTime,
	GScrollBarEx_GetCaptionScrollDelayTime,
	GScrollBarEx_SetCaptionScrollRefreshTime,
	GScrollBarEx_GetCaptionScrollRefreshTime,
	GScrollBarEx_SetCaptionScrollMovementValue,
	GScrollBarEx_GetCaptionScrollMovementValue,
	GScrollBarEx_SetCaptionScrollStartPosition,
	GScrollBarEx_GetCaptionScrollStartPosition,
	GScrollBarEx_SetCaptionScrollPosition,
	GScrollBarEx_GetCaptionScrollPosition,
	GScrollBarEx_IsCaptionScrollFinish,
	GScrollBarEx_SetCaptionScrollEnable,
	GScrollBarEx_GetCaptionScrollEnable,
	GScrollBarEx_UpdateScroll,
	GScrollBarEx_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GScrollBarEx_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GScrollBarメソッド */
	GScrollBarEx_SetScrollPosition,
	GScrollBarEx_GetScrollPosition,
	GScrollBarEx_SetRange,
	GScrollBarEx_GetRange,
	GScrollBarEx_DrawArrowMark,
	GScrollBarEx_GetScrollPartsRect,
	GScrollBarEx_GetPart,
#ifndef __GDELETE_PROP_BORDER__
	GScrollBarEx_SetBorderID,
	GScrollBarEx_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GScrollBarEx_SetScrollButtonColor,
	GScrollBarEx_GetScrollButtonColor,
	GScrollBarEx_SetScrollBarColor,
	GScrollBarEx_GetScrollBarColor,
	/* GScrollBar	<< */

	/* GScrollBarExメソッド */
	GScrollBarEx_SetDirection,
	GScrollBarEx_GetDirection,
#ifndef __GDELETE_PROP_DESIGN__
	GScrollBarEx_SetDisplay,
	GScrollBarEx_GetDisplay,
#endif/* __GDELETE_PROP_DESIGN__ */
	GScrollBarEx_SetPageSize,
	GScrollBarEx_GetPageSize,
	GScrollBarEx_SetBackGroundColor,
	GScrollBarEx_GetBackGroundColor,
	GScrollBarEx_SetScrollArrowColor,
	GScrollBarEx_GetScrollArrowColor,
#ifndef __GDELETE_PROP_DESIGN__
	GScrollBarEx_SetPrevBtnOnImgID,
	GScrollBarEx_SetPrevBtnOffImgID,
	GScrollBarEx_GetPrevBtnOnImgID,
	GScrollBarEx_GetPrevBtnOffImgID,
	GScrollBarEx_SetNextBtnOnImgID,
	GScrollBarEx_SetNextBtnOffImgID,
	GScrollBarEx_GetNextBtnOnImgID,
	GScrollBarEx_GetNextBtnOffImgID,
#endif/* __GDELETE_PROP_DESIGN__ */
	GScrollBarEx_DragMoveScrollBar,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GScrollBarEx関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GScrollBarExオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用します。
 */
const GScrollBarEx_VMT *GWGetGScrollBarExVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GScrollBarExオブジェクトのメモリを確保し、初期化を実施する。
 */
GScrollBarEx* GWNewGScrollBarEx( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GScrollBarEx *pNewObject;

/* 	pNewObject = (GScrollBarEx*)malloc(sizeof(GScrollBarEx)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GScrollBarEx*)GMMemoryAlloc( ucType, ucPlane, sizeof(GScrollBarEx));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GScrollBarEx) );

	GWInitGScrollBarEx( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GScrollBarEx* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GScrollBarExオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:	1.00		T.Sota		関数作成		（2002/07/27)
 *						'05.07.22	K. Hara		メンバ変数gcOutLineColorを NO_DRAW_COLOR で初期化
 *
 */
short GWInitGScrollBarEx( GScrollBarEx* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGScrollBar( (GScrollBar*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GSCROLLBAREX;
	pSelf->ucDirection = GSBAR_VERTICAL;
#ifndef __GDELETE_PROP_DESIGN__
	pSelf->ucDisplay = GSBAR_DISP_NORMAL;

	pSelf->usPrevBtnOnImgID = 0;
	pSelf->usPrevBtnOffImgID = 0;
	pSelf->usNextBtnOnImgID = 0;
	pSelf->usNextBtnOffImgID = 0;
#endif/* __GDELETE_PROP_DESIGN__ */

	pSelf->ulPageSize = 1;

	pSelf->gcBackGroundColor = 0;
	pSelf->gcScrollArrowColor = 0;
	pSelf->gcOutLineColor = NO_DRAW_COLOR;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ。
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
 *						GScrollBarExでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GScrollBarEx )
GInheritMP( GScrollBar )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ。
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
 *						GScrollBarExでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GScrollBarEx )
GEndClassCBMP()

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						プレス位置に応じて親部品に対してコールバック処理を要求する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScrollBarEx_OnLButtonPress(	void *pSelf, unsigned long ulStatus, 
								GPoint gptPoint )
{
	((GScrollBarEx*)pSelf)->gscBase.ucPressParts = GWGetVmt( GScrollBarEx_VMT, pSelf)->GetPart( pSelf, &gptPoint );
	switch( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts ){
		case GSBAR_PART_PREV:	/* ボタン1押下 */
			if( ((GScrollBarEx*)pSelf)->gscBase.lPos > ((GScrollBarEx*)pSelf)->gscBase.lMin ){
				((GScrollBarEx*)pSelf)->gscBase.lPos--;
			}
			GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBarEx*)pSelf)->gscBase.ucPressParts, ((GScrollBarEx*)pSelf)->gscBase.lPos );
			break;
		case GSBAR_PART_NEXT:	/* ボタン2押下 */
			/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 >> */
			if( ((GScrollBarEx*)pSelf)->gscBase.lPos < (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1 ) ){
			/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 << */
				((GScrollBarEx*)pSelf)->gscBase.lPos++;
			}
			GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBarEx*)pSelf)->gscBase.ucPressParts, ((GScrollBarEx*)pSelf)->gscBase.lPos );
			break;
		case GSBAR_PART_P_UP:	/* 1ページUP */
			if( ((GScrollBarEx*)pSelf)->gscBase.lPos > ((GScrollBarEx*)pSelf)->gscBase.lMin ){
				((GScrollBarEx*)pSelf)->gscBase.lPos -= ((GScrollBarEx*)pSelf)->ulPageSize;
				if( ((GScrollBarEx*)pSelf)->gscBase.lPos < ((GScrollBarEx*)pSelf)->gscBase.lMin ){
					((GScrollBarEx*)pSelf)->gscBase.lPos = ((GScrollBarEx*)pSelf)->gscBase.lMin;
				}
			}
			GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBarEx*)pSelf)->gscBase.ucPressParts, ((GScrollBarEx*)pSelf)->gscBase.lPos );
			break;
		case GSBAR_PART_P_DOWN:	/* 1ページDOWN */
			/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 >> */
			if( ((GScrollBarEx*)pSelf)->gscBase.lPos < (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1) ){
			/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 << */
				((GScrollBarEx*)pSelf)->gscBase.lPos += ((GScrollBarEx*)pSelf)->ulPageSize;
				if( ((GScrollBarEx*)pSelf)->gscBase.lPos > (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1) ){
					/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 >> */
					((GScrollBarEx*)pSelf)->gscBase.lPos = (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1);
					/*  2005.02.03 スクロールバーが最後まで行かない不具合対応 << */
				}
			}
			GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBarEx*)pSelf)->gscBase.ucPressParts, ((GScrollBarEx*)pSelf)->gscBase.lPos );
			break;
		case GSBAR_PART_BAR:	/* バー */
			break;
		case GSBAR_PART_NOTHING:
			break;
		default:
			GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, ((GScrollBarEx*)pSelf)->gscBase.ucPressParts, ((GScrollBarEx*)pSelf)->gscBase.lPos );
			break;
	}
	

	if( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts != GSBAR_PART_NOTHING ){
		GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
	}

	GWGetGControlVMT()->OnLButtonPress( pSelf, ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:なし
 */
void GScrollBarEx_OnLButtonRelease(	void *pSelf, unsigned long ulStatus, 
									GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/* バーをドラッグ中か確認 */
	if( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts == GSBAR_PART_BAR ){
		/* ドラッグ中 */

		/* スクロールバーの方向を確認 */
		if( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ){
			/* 水平方向 */
			GWGetVmt( GScrollBarEx_VMT, pSelf)->DragMoveScrollBar( pSelf, gptPoint.nX );
		}else{
			/* 垂直方向（不正な値の場合は垂直として描画） */
			GWGetVmt( GScrollBarEx_VMT, pSelf)->DragMoveScrollBar( pSelf, gptPoint.nY );
		}
	}

	if( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts != GSBAR_PART_NOTHING ){
		GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
	}

	((GScrollBarEx*)pSelf)->gscBase.ucPressParts = GSBAR_PART_NOTHING;

	GWGetGControlVMT()->OnLButtonRelease( pSelf, ulStatus, gptPoint );
}
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.00					関数作成
 *						'05.07.22	K. Hara		スクロールバーの外周線色にgcOutLineColor
 *												を使用するように修正
 *
 */
void GScrollBarEx_DrawControl( void *pSelf, GWDC *pDC )
{
	GRect grClient;				/* 描画ハンドル取出 	*/
	GRect grInside;				/* 立体枠を除いた矩形	*/
	GRect grPrevButton;			/* 前行ボタン			*/
	GRect grNextButton;			/* 次行ボタン			*/
	GRect grBar;				/* バー					*/
#ifndef __GDELETE_PROP_BORDER__
	GBorder gbScroll;			/* 立体枠情報			*/
#endif/* __GDELETE_PROP_BORDER__ */
	short fStatus;				/* 状態					*/
	unsigned short usImageID;	/* イメージリソースID	*/
	unsigned char ucMarkType;	/* 矢印のタイプ			*/
	HGDRAW hDraw;				/* 描画ハンドル			*/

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

	/* 描画ハンドル取出 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GScrollBar_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* スクロールボタン、バーのエリア取得 */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetScrollPartsRect(  pSelf, &grClient, &grPrevButton, &grNextButton, &grBar );

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠作成 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	gbScroll = *GRCLoadBorder( GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
								((GBaseWindow*)pSelf)->usLayerID,
								((GScrollBarEx*)pSelf)->gscBase.usBorderID );
#else /* _DISABLE_GLAYER_ */
	gbScroll = *GRCLoadBorder( 1, 1, ((GScrollBarEx*)pSelf)->gscBase.usBorderID );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
	/*  2004.08.03 mod by ILC GEN2ALL-34 >> */
	/*  立体枠の幅を固定しないよう修正 */
	/*  gbScroll.nSize = 3; */
	/*  2004.08.03 mod by ILC GEN2ALL-34 << */
#endif/* __GDELETE_PROP_BORDER__ */

	/* 背景描画 */
	GDSetPenSize( hDraw, 1, 1 );
	GDSetPenColor( hDraw, ((GScrollBarEx*)pSelf)->gcOutLineColor );
	GDSetPenDash( hDraw, 0 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBarEx*)pSelf)->gcBackGroundColor );
	GDDrawRect( hDraw, &grClient );


	/* スクロールボタン描画 */
	/* 前行ボタン */
	fStatus = (short)(( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts == GSBAR_PART_PREV ) ? (short)TRUE: (short)FALSE);
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grPrevButton, &grInside, &gbScroll, fStatus );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grPrevButton;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBarEx*)pSelf)->gscBase.gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	/* 画像表示 */
	if( ((GScrollBarEx*)pSelf)->ucDisplay == GSBAR_DISP_IMAGE ){
		usImageID = (unsigned short)(( fStatus == (short)TRUE ) ? ((GScrollBarEx*)pSelf)->usPrevBtnOnImgID: ((GScrollBarEx*)pSelf)->usPrevBtnOffImgID);
		
		GDDrawImageResource( hDraw, usImageID, 
								grInside.nXmin, grInside.nYmin, 
								(short)(grInside.nXmax - grInside.nXmin + 1), 
								(short)(grInside.nYmax - grInside.nYmin + 1));
	}else{
#endif/* __GDELETE_PROP_DESIGN__ */
		/* 矢印描画 */
		ucMarkType = (unsigned char)(( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ) ? GSBAR_ARROW_LEFT : GSBAR_ARROW_UP);
		GWGetVmt( GScrollBarEx_VMT, pSelf)->DrawArrowMark( pSelf, pDC, ucMarkType, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	}
#endif/* __GDELETE_PROP_DESIGN__ */


	/* 次行ボタン */
	fStatus = (short)(( ((GScrollBarEx*)pSelf)->gscBase.ucPressParts == GSBAR_PART_NEXT ) ? (short)TRUE: (short)FALSE);
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grNextButton, &grInside, &gbScroll, fStatus );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grNextButton;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBarEx*)pSelf)->gscBase.gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	if( ((GScrollBarEx*)pSelf)->ucDisplay == GSBAR_DISP_IMAGE ){
		/* 画像表示 */
		usImageID = (unsigned short)(( fStatus == (short)TRUE ) ? ((GScrollBarEx*)pSelf)->usNextBtnOnImgID: ((GScrollBarEx*)pSelf)->usNextBtnOffImgID);
		
		GDDrawImageResource( hDraw, usImageID, 
								grInside.nXmin, grInside.nYmin, 
								(short)(grInside.nXmax - grInside.nXmin + 1), 
								(short)(grInside.nYmax - grInside.nYmin + 1));
	}else{
#endif/* __GDELETE_PROP_DESIGN__ */
		/* 矢印描画 */
		ucMarkType = (unsigned char)(( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ) ? GSBAR_ARROW_RIGHT : GSBAR_ARROW_DOWN);
		GWGetVmt( GScrollBarEx_VMT, pSelf)->DrawArrowMark( pSelf, pDC, ucMarkType, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	}
#endif/* __GDELETE_PROP_DESIGN__ */

	/* スクロールバー描画 */
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grBar, &grInside, &gbScroll, FALSE );
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grBar;
#endif/* __GDELETE_PROP_BORDER__ */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBarEx*)pSelf)->gscBase.gcScrollBarColor );
	GDDrawRect( hDraw, &grInside );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetBackGroundColor( void *pSelf, GColor gcColor )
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
	if( ((GScrollBarEx*)pSelf)->gcBackGroundColor == gcColor ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->gcBackGroundColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	色コード
 *
 *	<description>	:	背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScrollBarEx_GetBackGroundColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->gcBackGroundColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール矢印色設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GColor gcColor;	:スクロール矢印色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロール矢印色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetScrollArrowColor( void *pSelf, GColor gcColor )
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
	if( ((GScrollBarEx*)pSelf)->gcScrollArrowColor == gcColor ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->gcScrollArrowColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール矢印色取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	色コード
 *
 *	<description>	:	スクロール矢印色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScrollBarEx_GetScrollArrowColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->gcScrollArrowColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ページサイズ設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulPageSize	:ページサイズ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ページサイズを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetPageSize( void *pSelf, unsigned long ulPageSize )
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
	if( ((GScrollBarEx*)pSelf)->ulPageSize == ulPageSize ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->ulPageSize = ulPageSize;

	GWGetGScrollBarVMT()->SetScrollPosition( pSelf, ((GScrollBarEx*)pSelf)->gscBase.lPos );

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ページサイズ取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	色コード
 *
 *	<description>	:	ページサイズを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned long GScrollBarEx_GetPageSize( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->ulPageSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	指定座標のパート取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GPoint *pPoint;			:座標
 *
 *	<return>		:	GSBAR_PART_PREV		:前ボタン位置
 *						GSBAR_PART_NEXT		:次ボタン位置
 *						GSBAR_PART_BAR		:バー位置
 *						GSBAR_PART_P_UP		:バー前の背景位置
 *						GSBAR_PART_P_DOWN	:バー後の背景位置
 *						GSBAR_PART_NOTHING	:該当なし
 *
 *	<description>	:	指定座標にあるスクロールバーの構成要素を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 *						pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GScrollBarEx_GetPart( void * pSelf, GPoint *pPoint )
{
	GRect grClient;
	GRect grPrevButton;
	GRect grNextButton;
	GRect grBar;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* クライアント領域取得 */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 構成要素の矩形領域取得 */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetScrollPartsRect(  pSelf, &grClient, &grPrevButton, &grNextButton, &grBar );

	/* 前ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grPrevButton ) == TRUE ){
		return GSBAR_PART_PREV;
	}
	/* 次ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grNextButton ) == TRUE ){
		return GSBAR_PART_NEXT;
	}
	/* バー位置か確認 */
	if( GRPointInRect( pPoint, &grBar ) == TRUE ){
		return GSBAR_PART_BAR;
	}
	/* コントロール領域内か確認 */
	if( GRPointInRect( pPoint, &grClient ) == TRUE ){
		/* スクロールバーの方向を確認 */
		if( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ){
			/* 水平方向 */

			/* バーより左の位置か確認 */
			if( pPoint->nX < grBar.nXmin ){
				/* バーより左の位置 */
				return GSBAR_PART_P_UP;
			}else{
				/* バーより右の位置 */
				return GSBAR_PART_P_DOWN;
			}
		}else{
			/* 垂直方向（不正な値の場合は垂直として描画） */

			/* バーより上の位置か確認 */
			if( pPoint->nY < grBar.nYmin ){
				/* バーより上の位置 */
				return GSBAR_PART_P_UP;
			}else{
				/* バーより下の位置 */
				return GSBAR_PART_P_DOWN;
			}
		}
	}

	/* 該当無し */
	return GSBAR_PART_NOTHING;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーのパート矩形取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(o)GRect *pInside;			:矩形領域
 *						(o)GRect *pPrevButton;		:前ボタン領域
 *						(o)GRect *pNextButton;		:次ボタン領域
 *						(o)GRect *pBar;				:バー領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの構成要素の各エリアを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pInsideがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPrevButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pNextButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_GetScrollPartsRect( void * pSelf, GRect *pInside, GRect *pPrevButton, 
											GRect *pNextButton, GRect *pBar )
{
	GRect grClient;
	unsigned short nBtnLen;	/* ボタンの長さ */
	unsigned short nBarLen;	/* バーの長さ */
	unsigned short nScrLen;	/* スクロール領域の長さ */
	unsigned short nPos;	/* スクロール位置 */
	unsigned long ulLength;	/* 範囲の長さ */
	GPoint gpPrev, gpNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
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
#ifdef CHECK_PARAMETER
	if (pPrevButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNextButton == NULL) {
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

	/* クライアント領域取得 */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* クライアント領域を格納 */
	memcpy( pInside, &grClient, sizeof(GRect));

	/* ボタンの高さ算出 */
	/* 
	 * ボタンの高さ(幅)×3がスクロールバーの高さを超える場合は、
	 * スクロールバーの高さを3等分する。
	 */
	/* スクロールバーの方向を確認 */
	if( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		nBtnLen = GWGetVmt( GScrollBarEx_VMT, pSelf)->GetHeight( pSelf );
		if(nBtnLen * 3 > GWGetVmt( GScrollBarEx_VMT, pSelf)->GetWidth( pSelf ) ){ 
			nBtnLen = (unsigned short)(GWGetVmt( GScrollBarEx_VMT, pSelf)->GetWidth( pSelf ) / 3);
		}
		/* 前ボタン末尾位置算出 */
		gpPrev.nX = (short)(grClient.nXmin  + nBtnLen - 1);
		gpPrev.nY = grClient.nYmax;

		/* 次ボタン先頭位置算出 */
		gpNext.nX = (short)(grClient.nXmax - nBtnLen + 1);
		gpNext.nY = grClient.nYmin;

		/*	スクロール領域の長さ */
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
		/*nScrLen = (unsigned short)(( gpNext.nX - 1 ) - ( gpPrev.nX + 1 ) + 1);*/
		nScrLen = (unsigned short)(( gpNext.nX ) - ( gpPrev.nX + 1 ) + 1);
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/

	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		nBtnLen = GWGetVmt( GScrollBarEx_VMT, pSelf)->GetWidth( pSelf );
		if(nBtnLen * 3 > GWGetVmt( GScrollBarEx_VMT, pSelf)->GetHeight( pSelf ) ){
			nBtnLen = (unsigned short)(GWGetVmt( GScrollBarEx_VMT, pSelf)->GetHeight( pSelf ) / 3);
		}

		/* 前ボタン末尾位置算出 */
		gpPrev.nX = grClient.nXmax;
		gpPrev.nY = (short)(grClient.nYmin  + nBtnLen - 1);

		/* 次ボタン先頭位置算出 */
		gpNext.nX = grClient.nXmin;
		gpNext.nY = (short)(grClient.nYmax - nBtnLen + 1);

		/*	スクロール領域の長さ */
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
		/*nScrLen = (unsigned short)(( gpNext.nY - 1 ) - ( gpPrev.nY + 1 ) + 1);*/
		nScrLen = (unsigned short)(( gpNext.nY ) - ( gpPrev.nY + 1 ) + 1);
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/
	}

	/* 前ボタン矩形領域作成 */
	GRSetRect(pPrevButton, 	grClient.nXmin, 
							grClient.nYmin, 
							gpPrev.nX, 
							gpPrev.nY);
	/* 次ボタン矩形領域作成 */
	GRSetRect(pNextButton, 	gpNext.nX, 
							gpNext.nY, 
							grClient.nXmax, 
							grClient.nYmax);

	/* バー矩形領域作成 */
	ulLength = ((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->gscBase.lMin + 1;

	/* バーの高さを取得 */
	nBarLen = (unsigned short)( nScrLen * ((GScrollBarEx*)pSelf)->ulPageSize / ulLength );

	if( nBarLen < 8 ){
		/* バーの高さが8以下 */
		nBarLen = 8;
	}

	if( nBarLen > nScrLen ){
		nBarLen = nScrLen;
	}

	/* バーの現在位置 */
	nPos = (unsigned short)( nScrLen * ( ((GScrollBarEx*)pSelf)->gscBase.lPos - ((GScrollBarEx*)pSelf)->gscBase.lMin ) / ulLength );

	/* 座標計算 */
	/* スクロールバーの方向を確認 */
	if( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		short nXmin,nXmax;

		nXmin = (short)(( gpPrev.nX + 1 ) + nPos);
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
		/*nXmax = (short)(nXmin + nBarLen);*/
		nXmax = (short)( nXmin + nBarLen - 1 );
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/

		if( nXmax >= gpNext.nX ){
			/* 下ボタンより下の位置にバーが来る */
			nXmax = (short)(gpNext.nX - 1);
			/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
			/*nXmin = (short)(nXmax - nBarLen);*/
			nXmin = (short)( nXmax - nBarLen + 1);
			/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/

			if( nXmin <= gpPrev.nX ){
				/* 上ボタンより上の位置にバーが来る */
				nXmin = (short)(gpPrev.nX + 1);
			}
		}

		GRSetRect(pBar, nXmin, grClient.nYmin, 
						nXmax, grClient.nYmax);
	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		short nYmin,nYmax;

		nYmin = (short)(( gpPrev.nY + 1 ) + nPos);
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
		/*nYmax = (short)(nYmin + nBarLen);*/
		nYmax = (short)( nYmin + nBarLen - 1);
		/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/

		if( nYmax >= gpNext.nY ){
			/* 下ボタンより下の位置にバーが来る */
			nYmax = (short)(gpNext.nY - 1);
			/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>*/
			/*nYmin = (short)(nYmax - nBarLen);*/
			nYmin = (short)( nYmax - nBarLen + 1);
			/*	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<*/

			if( nYmin <= gpPrev.nY ){
				/* 上ボタンより上の位置にバーが来る */
				nYmin = (short)(gpPrev.nY + 1);
			}
		}

		GRSetRect(pBar, grClient.nXmin, nYmin, 
						grClient.nXmax, nYmax);
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン内のマーク描画
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GCWDC *pDC;			:描画コンテキスト
 *						(i)unsigned char ucMarkType;
 *											:描画マーク
 *						(i)GRect *pRect;		:描画矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	チェックボックスのボックス内にチェックを描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_DrawArrowMark( void * pSelf, GWDC *pDC, unsigned char ucMarkType, 
															GRect *pRect )
{
	GPoint ptPoints[4];			/* 矢印頂点座標			*/
	GPoly plArrow;				/* 矢印多角形			*/
	short nHeight;				/* 高さ 				*/
	short nWidth;				/* 幅					*/
	unsigned short nBaseLineLen;/* 三角形の底辺の長さ	*/
	unsigned short nDX, nDY;	/* X、Y方向の差分		*/
	HGDRAW hDraw;				/* 描画ハンドル			*/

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
	if (pRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 描画ハンドル取出 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	/* 幅と高さ取得 */
	nWidth = (short)(pRect->nXmax - pRect->nXmin + 1);
	nHeight = (short)(pRect->nYmax - pRect->nYmin + 1);
	/* 三角形の底辺を算出 */
	/* 矢印の方向を確認 */
	if( ucMarkType == GSBAR_ARROW_LEFT 
		|| ucMarkType == GSBAR_ARROW_RIGHT ){
		/* 水平方向 */
		nBaseLineLen = (unsigned short)(nHeight / 2);

		nDX = (unsigned short)(nWidth / 3);
		nDY = (unsigned short)(nHeight / 4);
			
		if( nDX < 2 ){
			nDX = 2;
		}

	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		nBaseLineLen = (unsigned short)(nWidth / 2);

		nDX = (unsigned short)(nWidth / 4);
		nDY = (unsigned short)(nHeight / 3);

		if( nDY < 2 ){
			nDY = 2;
		}
			
	}
	/* 三角形の底辺の長さを奇数にする */
	nBaseLineLen |= 0x01;

	/* 多角形情報設定 */
	plArrow.nNumPoints = 4;
	plArrow.pgptPoints = ptPoints;
	GRDuplicateRect(pRect, &plArrow.grBounds );

	switch(ucMarkType) {
		case GSBAR_ARROW_UP:	/* 前行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nBaseLineLen - 1);
			ptPoints[0].nY = (short)(pRect->nYmin + nDY - 2);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX);
			ptPoints[1].nY = (short)(pRect->nYmax - nDY + 2);
			ptPoints[2].nX = (short)(ptPoints[1].nX + nBaseLineLen - 1);
			ptPoints[2].nY = ptPoints[1].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			break;

		case GSBAR_ARROW_DOWN:	/* 次行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nBaseLineLen - 1);
			ptPoints[0].nY = (short)(pRect->nYmax - nDY + 2);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY - 2);
			ptPoints[2].nX = (short)(ptPoints[1].nX + nBaseLineLen - 1);
			ptPoints[2].nY = ptPoints[1].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			break;

		case GSBAR_ARROW_LEFT:	/* 前行 */
			ptPoints[0].nY = (short)(pRect->nYmin + nBaseLineLen - 1);
			ptPoints[0].nX = (short)(pRect->nXmin + nDX - 2);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY);
			ptPoints[1].nX = (short)(pRect->nXmax - nDX + 2);
			ptPoints[2].nY = (short)(ptPoints[1].nY + nBaseLineLen - 1);
			ptPoints[2].nX = ptPoints[1].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			break;

		case GSBAR_ARROW_RIGHT:	/* 前行 */
			ptPoints[0].nY = (short)(pRect->nYmin + nBaseLineLen - 1);
			ptPoints[0].nX = (short)(pRect->nXmax - nDX + 2);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX - 2);
			ptPoints[2].nY = (short)(ptPoints[1].nY + nBaseLineLen -1);
			ptPoints[2].nX = ptPoints[1].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			break;

		default:
			break;
	}

	/* 描画 */
	GDSetPenColor( hDraw, ((GScrollBarEx*)pSelf)->gcScrollArrowColor );
	GDSetPenSize( hDraw, 1, 1 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ((GScrollBarEx*)pSelf)->gcScrollArrowColor );
	GDDrawPoly( hDraw, &plArrow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み。
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarExProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCScrollBarオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarExProperty*にキャストしている。
 *						引数にはGScrollBarExProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GScrollBarEx_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport )
{
	GScrollBarExProperty *pProperty;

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
	if( GWGetGScrollBarVMT()->ImportProperty( pSelf, pImport ) == FALSE ){
		return FALSE;
	}

	/* GScrollBarExPropertyにキャスト */
	pProperty = (GScrollBarExProperty*)pImport;

	((GScrollBarEx*)pSelf)->ucDirection = pProperty->ucDirection;
#ifndef __GDELETE_PROP_DESIGN__
	((GScrollBarEx*)pSelf)->ucDisplay = pProperty->ucDispType;

	((GScrollBarEx*)pSelf)->usPrevBtnOnImgID = pProperty->usPrevBtnONImgID;
	((GScrollBarEx*)pSelf)->usPrevBtnOffImgID = pProperty->usPrevBtnOFFImgID;
	((GScrollBarEx*)pSelf)->usNextBtnOnImgID = pProperty->usNextBtnONImgID;
	((GScrollBarEx*)pSelf)->usNextBtnOffImgID = pProperty->usNextBtnOFFImgID;
#endif/* __GDELETE_PROP_DESIGN__ */

	GWGetGScrollBarExVMT()->SetPageSize( pSelf, pProperty->ulPageSize );

	((GScrollBarEx*)pSelf)->gcBackGroundColor = pProperty->gcBackColor;
	((GScrollBarEx*)pSelf)->gcOutLineColor = pProperty->gcOutLineColor;
	((GScrollBarEx*)pSelf)->gcScrollArrowColor = pProperty->gcScrollArrowColor;

	GWGetGScrollBarExVMT()->SetScrollPosition( pSelf, ((GScrollBarEx*)pSelf)->gscBase.lPos );

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出。(使用禁止)
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarExProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarExProperty*にキャストしている。
 *						引数にはGScrollBarExProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_ExportProperty( void * pSelf, GBaseWindowProperty *pExport )
{	
	GScrollBarExProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GWGetGScrollBarVMT()->ExportProperty( pSelf, pExport );

	/* GScrollBarExPropertyにキャスト */
	pProperty = (GScrollBarExProperty*)pExport;

	pProperty->ucDirection = ((GScrollBarEx*)pSelf)->ucDirection;
#ifndef __GDELETE_PROP_DESIGN__
	pProperty->ucDispType = ((GScrollBarEx*)pSelf)->ucDisplay;
#endif/* __GDELETE_PROP_DESIGN__ */
	
	pProperty->gcBackColor = ((GScrollBarEx*)pSelf)->gcBackGroundColor;
	pProperty->gcOutLineColor = ((GScrollBarEx*)pSelf)->gcOutLineColor;
	pProperty->gcScrollArrowColor = ((GScrollBarEx*)pSelf)->gcScrollArrowColor;

#ifndef __GDELETE_PROP_DESIGN__
	pProperty->usPrevBtnONImgID = ((GScrollBarEx*)pSelf)->usPrevBtnOnImgID;
	pProperty->usPrevBtnOFFImgID = ((GScrollBarEx*)pSelf)->usPrevBtnOffImgID;
	pProperty->usNextBtnONImgID = ((GScrollBarEx*)pSelf)->usNextBtnOnImgID;
	pProperty->usNextBtnOFFImgID = ((GScrollBarEx*)pSelf)->usNextBtnOffImgID;
#endif/* __GDELETE_PROP_DESIGN__ */
	
	pProperty->ulPageSize = ((GScrollBarEx*)pSelf)->ulPageSize;

}

#ifndef __GDELETE_PROP_DESIGN__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（上）リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:ボタンON時意匠（上）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタン意匠（上）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
void GScrollBarEx_SetPrevBtnOnImgID( void *pSelf, unsigned short usID )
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
	if( ((GScrollBarEx*)pSelf)->usPrevBtnOnImgID == usID ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->usPrevBtnOnImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（上）リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	ボタンON時意匠（上）リソースID
 *
 *	<description>	:	ボタンON時意匠（上）リソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScrollBarEx_GetPrevBtnOnImgID( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->usPrevBtnOnImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（上）リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:ボタンOFF時意匠（上）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンOFF時意匠（上）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
void GScrollBarEx_SetPrevBtnOffImgID( void *pSelf, unsigned short usID )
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
	if( ((GScrollBarEx*)pSelf)->usPrevBtnOffImgID == usID ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->usPrevBtnOffImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（上）リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	ボタンOFF時意匠（上）リソースID
 *
 *	<description>	:	ボタンOFF時意匠（上）リソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScrollBarEx_GetPrevBtnOffImgID( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->usPrevBtnOffImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（下）リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:ボタンON時意匠（下）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンON時意匠（下）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
void GScrollBarEx_SetNextBtnOnImgID( void *pSelf, unsigned short usID )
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
	if( ((GScrollBarEx*)pSelf)->usNextBtnOnImgID == usID ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->usNextBtnOnImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（下）リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	ボタンON時意匠（下）リソースID
 *
 *	<description>	:	ボタンON時意匠（下）リソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScrollBarEx_GetNextBtnOnImgID( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->usNextBtnOnImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（下）リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usID;	:ボタンOFF時意匠（下）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンOFF時意匠（下）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
void GScrollBarEx_SetNextBtnOffImgID( void *pSelf, unsigned short usID )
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
	if( ((GScrollBarEx*)pSelf)->usNextBtnOffImgID == usID ){
		return;
	}
#endif

	((GScrollBarEx*)pSelf)->usNextBtnOffImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（下）リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	ボタンOFF時意匠（下）リソースID
 *
 *	<description>	:	ボタンOFF時意匠（下）リソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScrollBarEx_GetNextBtnOffImgID( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->usNextBtnOffImgID;
}
#endif/* __GDELETE_PROP_DESIGN__ */


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー現在位置設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)long lPosition;	:現在位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの現在位置を設定する。
 *						最大値および最小値の範囲を超える値を設定した場合、
 *						最大値および最小値に設定される。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetScrollPosition( void * pSelf, long lPosition )
{
	GRect	grClient;
	GRect	grPrev, grNext;
	GRect	grOldPos;
	GRect	grNewPos;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	lPosition = min( lPosition, (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1) );

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetGScrollBarVMT()->GetScrollPosition( pSelf ) == lPosition ){
		return;
	}
#endif
	GWGetVmt(GScrollBarEx_VMT, pSelf)->GetClientRect(pSelf, &grClient);
	GWGetVmt(GScrollBarEx_VMT, pSelf)->GetScrollPartsRect(pSelf, &grClient, &grPrev, &grNext, &grOldPos);
	GWGetGScrollBarVMT()->SetScrollPosition( pSelf, lPosition );
	GWGetVmt(GScrollBarEx_VMT, pSelf)->GetScrollPartsRect(pSelf, &grClient, &grPrev, &grNext, &grNewPos);
	grClient.nYmin = min(grOldPos.nYmin, grNewPos.nYmin);
	grClient.nYmax = max(grOldPos.nYmax, grNewPos.nYmax);

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, &grClient, GW_REFRESH_BGNOERASE );

	GWGetVmt( GScrollBarEx_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLL, GSBAR_ABSPOSITION, ((GScrollBarEx*)pSelf)->gscBase.lPos );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーのドラッグ＆ドロップによる移動
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GPoint *pgpReleacePnt;	:ドロップした座標
 *
 *	<return>		:	なし
 *
 *	<description>	:	ドラッグ＆ドロップによって、
 *						スクロールバーの現在位置を設定する。
 *						ドロップした点にスクロールバーの現在位置を移動する。
 *						ドロップした点がスクロール範囲を超える場合は、
 *						最大値あるいは最小値に移動する。
 *						ページサイズがページサイズが最大値と最小値の差分より
 *						大きい場合は無処理となる 
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_DragMoveScrollBar( void * pSelf, short sDrop )
{
	GRect grPrev, grNext, grBar;	/* 各ボタン、バーの矩形 */
	GRect grClient;
	short sMax, sMin;	/* スクロール最大位置、最小位置 */
	unsigned short usBarLen;	/* バーの長さ */
	long lPos;
	unsigned long ulLength;
	ulLength = ((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->gscBase.lMin + 1;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/* ページサイズが最大値と最小値の差分より大きい場合は無処理 */
	if( ((GScrollBarEx*)pSelf)->ulPageSize >= ulLength ) return;

	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	GWGetVmt( GScrollBarEx_VMT, pSelf)->GetScrollPartsRect(  pSelf, &grClient, &grPrev, &grNext, &grBar );

	/* スクロールバーの方向を確認 */
	if( ((GScrollBarEx*)pSelf)->ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		usBarLen = (unsigned short)(grBar.nXmax - grBar.nXmin + 1);

		sMin = (short)(grPrev.nXmax + usBarLen / 2 - 1);

		sMax = (short)(grNext.nXmin - usBarLen / 2 + 1);
	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */

		usBarLen = (unsigned short)(grBar.nYmax - grBar.nYmin + 1);

		sMin = (short)(grPrev.nYmax + usBarLen / 2 - 1);

		sMax = (short)(grNext.nYmin - usBarLen / 2 + 1);
	}

	/* スクロール領域の範囲内か確認 */
	if( sDrop <= sMin ){
		/* スクロール領域より上（左） */
		lPos = ((GScrollBarEx*)pSelf)->gscBase.lMin;
	}else if( sDrop >= sMax ){
		/* スクロール領域より下（右） */
		lPos = ((GScrollBarEx*)pSelf)->gscBase.lMax;
	}else{
		/* スクロール領域範囲内 */
		lPos = ( ((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1 - ((GScrollBarEx*)pSelf)->gscBase.lMin ) * ( sDrop - sMin ) / ( sMax - sMin ) + ((GScrollBarEx*)pSelf)->gscBase.lMin;
	}

	GWGetVmt( GScrollBarEx_VMT, pSelf)->SetScrollPosition( pSelf, lPos );

}

#ifndef __GDELETE_PROP_DESIGN__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示タイプ設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned char ucDisplay;	:表示タイプ
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示タイプを設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GSBAR_DISP_NORMAL:		通常表示
 *							GSBAR_DISP_IMAGE:		画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetDisplay( void * pSelf, unsigned char ucDisplay )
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
	if( ((GScrollBarEx*)pSelf)->ucDisplay == ucDisplay ){
		return;
	}
#endif

	/* 表示設定 */
	((GScrollBarEx*)pSelf)->ucDisplay = ucDisplay;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示タイプ取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	GSBAR_DISP_NORMAL:		通常表示
 *						GSBAR_DISP_IMAGE:		画像表示
 *						上記以外: 不正な表示設定
 *
 *
 *	<description>	:	表示タイプ設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GScrollBarEx_GetDisplay( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->ucDisplay;
}
#endif/* __GDELETE_PROP_DESIGN__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの方向設定
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned char ucDirection;	:スクロールバーの方向
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの方向を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GSBAR_VERTICAL:			垂直方向
 *							GSBAR_HORIZONTAL:		水平方向
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScrollBarEx_SetDirection( void * pSelf, unsigned char ucDirection )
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
	if( ((GScrollBarEx*)pSelf)->ucDirection == ucDirection ){
		return;
	}
#endif

	/* スクロールバーの方向設定 */
	((GScrollBarEx*)pSelf)->ucDirection = ucDirection;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScrollBarEx_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの方向取得
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	GSBAR_VERTICAL:			垂直方向
 *						GSBAR_HORIZONTAL:		水平方向
 *						上記以外: 不正な表示設定
 *
 *
 *	<description>	:	スクロールバーの方向設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GScrollBarEx_GetDirection( void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScrollBarEx*)pSelf)->ucDirection;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usMessage;	:コールバックイベント種類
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
long GScrollBarEx_CallBackMessage( void * pSelf, unsigned short usMessage, long lLParam, long lUParam )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* GM_CB_ONSCROLLでないか確認 */
	if( usMessage == GM_CB_ONSCROLL ){

		/* 先頭、末尾でないか確認 */
		if( ((GScrollBarEx*)pSelf)->gscBase.lPos <= ((GScrollBarEx*)pSelf)->gscBase.lMin ){
			/* 先頭 */
			lLParam = GSBAR_TOP;
		/* 	GENIFA V150-006	末尾にスクロールしたときの引数が不正	04/05/08	y.takahashi	>> */
		/* }else if( ((GScrollBarEx*)pSelf)->gscBase.lPos >= ((GScrollBarEx*)pSelf)->gscBase.lMax ){ */
		}else if( ((GScrollBarEx*)pSelf)->gscBase.lPos >= (long)(((GScrollBarEx*)pSelf)->gscBase.lMax - ((GScrollBarEx*)pSelf)->ulPageSize + 1) ){
		/* 	GENIFA V150-006	末尾にスクロールしたときの引数が不正	04/05/08	y.takahashi	<< */
			/* 末尾 */
			lLParam = GSBAR_BOTTOM;
		}
	}

	return GWGetGScrollBarVMT()->CallBackMessage( pSelf, usMessage, lLParam, lUParam );
}
