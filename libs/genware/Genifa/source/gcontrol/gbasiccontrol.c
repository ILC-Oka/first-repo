#include <stdlib.h>
#include <string.h>
#include <gbasiccontrol.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GBasicControl用関数テーブル
 *
 *	<description>	:	GBasicControlおよびその親クラスで定義している関数
 *						テーブル構造体である。GBasicControlおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GBasicControl_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GBasicControl_MessageProcedure,
	GBasicControl_CallBackMessageProcedure,
	GBasicControl_GetType,
	GBasicControl_GetID,
	GBasicControl_GetXPosition,
	GBasicControl_GetYPosition,
	GBasicControl_GetPosition,
	GBasicControl_GetWidth,
	GBasicControl_GetHeight,
	GBasicControl_GetSize,
	GBasicControl_SetBounds,
	GBasicControl_GetBounds,
	GBasicControl_CalcClientRect,
	GBasicControl_GetClientRect,
	GBasicControl_ClientToScreen,
	GBasicControl_GetStyle,
	GBasicControl_SetVisibleStatus,
	GBasicControl_GetVisibleStatus,
	GBasicControl_SetEnableStatus,
	GBasicControl_GetEnableStatus,
	GBasicControl_SetConsumableStatus,
	GBasicControl_GetConsumableStatus,
	GBasicControl_SetCaptionStatus,
	GBasicControl_GetCaptionStatus,
	GBasicControl_SetFocusStatus,
	GBasicControl_GetFocusStatus,
	GBasicControl_SetStyleStatus,
	GBasicControl_GetStyleStatus,
	GBasicControl_SetParent,
	GBasicControl_GetParent,
	GBasicControl_SetFocusInformation,
	GBasicControl_GetFocusInformation,
	GBasicControl_Create,
	GBasicControl_Delete,
	GBasicControl_ImportProperty,
	GBasicControl_ExportProperty,
	GBasicControl_Paint,
	GBasicControl_OnDraw,
	GBasicControl_OnNcDraw,
	GBasicControl_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GBasicControl_MouseMove,
	GBasicControl_OnMouseMove,
	GBasicControl_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GBasicControl_LButtonPress,
	GBasicControl_OnLButtonPress,
	GBasicControl_OnNcLButtonPress,
	GBasicControl_LButtonRelease,
	GBasicControl_OnLButtonRelease,
	GBasicControl_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GBasicControl_RButtonPress,
	GBasicControl_OnRButtonPress,
	GBasicControl_OnNcRButtonPress,
	GBasicControl_RButtonRelease,
	GBasicControl_OnRButtonRelease,
	GBasicControl_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GBasicControl_KeyPress,
	GBasicControl_KeyRelease,
	GBasicControl_SetFocus,
	GBasicControl_KillFocus,
	GBasicControl_Timer,
	GBasicControl_User,
	GBasicControl_Char,
	GBasicControl_Close,
	GBasicControl_DeleteChild,
	GBasicControl_SetMemorySpace,
	GBasicControl_GetMemorySpace,
	GBasicControl_SetDrawForceStatus,
	GBasicControl_GetDrawForceStatus,
	GBasicControl_SetRedrawStatus,
	GBasicControl_GetRedrawStatus,
	GBasicControl_ClearDrawStatus,
	GBasicControl_AddDirtyRect,
	GBasicControl_SetPrevTimerObject,
	GBasicControl_GetPrevTimerObject,
	GBasicControl_SetNextTimerObject,
	GBasicControl_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GBasicControl_AddDirtyRectLayer,
	GBasicControl_SetDrawForceStatusLayer,
	GBasicControl_GetDrawForceStatusLayer,
	GBasicControl_SetRedrawStatusLayer,
	GBasicControl_GetRedrawStatusLayer,
	GBasicControl_SetLayerID,
	GBasicControl_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GBasicControl_HoldImageData,
	GBasicControl_GetImageData,
	GBasicControl_CleanImageData,
	GBasicControl_Active,
	GBasicControl_OnActive,
	GBasicControl_SetActiveStatus,
	GBasicControl_GetActiveStatus,

	GBasicControl_OnCreate,
	GBasicControl_PreDelete,
	GBasicControl_PreKeyPress,
	GBasicControl_PreKeyRelease,
	GBasicControl_OnUser,
	GBasicControl_PrePress,
	GBasicControl_PreRelease,
	GBasicControl_PrePaint,
	GBasicControl_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GBasicControl_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GBasicControl_OnUpdateDB,	/* GUIデータベース対応 */
	GBasicControl_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GBasicControl_CallBackMessage,
	GBasicControl_SetPrevBlinkControl,
	GBasicControl_GetPrevBlinkControl,
	GBasicControl_SetNextBlinkControl,
	GBasicControl_GetNextBlinkControl,
	GBasicControl_SetBlinkStatus,
	GBasicControl_GetBlinkStatus,
	GBasicControl_SetBlinkEnableStatus,
	GBasicControl_GetBlinkEnableStatus,
	GBasicControl_StartCaptionBlink,
	GBasicControl_StopCaptionBlink,
	GBasicControl_SetBlinkType,
	GBasicControl_GetBlinkType,
	GBasicControl_SetPrevScrollControl,
	GBasicControl_GetPrevScrollControl,
	GBasicControl_SetNextScrollControl,
	GBasicControl_GetNextScrollControl,
	GBasicControl_StartCaptionScroll,
	GBasicControl_StopCaptionScroll,
	GBasicControl_PauseCaptionScroll,
	GBasicControl_RestartCaptionScroll,
	GBasicControl_SetCaptionScrollStatus,
	GBasicControl_GetCaptionScrollStatus,
	GBasicControl_IsCaptionOutOfBounds,
	GBasicControl_SetCaptionScrollDelayTime,
	GBasicControl_GetCaptionScrollDelayTime,
	GBasicControl_SetCaptionScrollRefreshTime,
	GBasicControl_GetCaptionScrollRefreshTime,
	GBasicControl_SetCaptionScrollMovementValue,
	GBasicControl_GetCaptionScrollMovementValue,
	GBasicControl_SetCaptionScrollStartPosition,
	GBasicControl_GetCaptionScrollStartPosition,
	GBasicControl_SetCaptionScrollPosition,
	GBasicControl_GetCaptionScrollPosition,
	GBasicControl_IsCaptionScrollFinish,
	GBasicControl_SetCaptionScrollEnable,
	GBasicControl_GetCaptionScrollEnable,
	GBasicControl_UpdateScroll,
	GBasicControl_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GBasicControl_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GBasicControl関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GBasicControlオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GBasicControl_VMT *GWGetGBasicControlVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GBasicControlオブジェクトのメモリを確保し、初期化を実施する。
 */
GBasicControl* GWNewGBasicControl( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GBasicControl *pNewObject;

/* 	pNewObject = (GBasicControl*)malloc(sizeof(GBasicControl)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GBasicControl*)GMMemoryAlloc( ucType, ucPlane, sizeof(GBasicControl));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GBasicControl) );
	GWInitGBasicControl( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GBasicControl* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GBasicControlオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGBasicControl( GBasicControl* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GBASICCONTROL;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GBasicControlのオブジェクト生成処理では、親クラス
 *						の処理としてGM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GBasicControl_Create( void *pSelf, GBaseWindow *pParent )
{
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

	return GWGetGControlVMT()->Create( pSelf, pParent );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						GBasicControlのオブジェクト削除処理では、
 *						親クラスの処理としてGM_CB_ONDELETEのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->Delete( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GBasicControlのクライアント領域描画処理では、
 *						親クラスの処理としてGM_CB_ONDRAWのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_OnDraw( void *pSelf, GWDC *pDC )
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

	GWGetGControlVMT()->OnDraw( pSelf, pDC );
}

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。GBasicControlのポインティングデバイス移動処
 *						理では、親クラスの処理としてGM_CB_ONMOUSEMOVEの
 *						コールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GBasicControl_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetGControlVMT()->OnMouseMove( pSelf, ulStatus, gptPoint );
}
#endif /* _ENABLE_MOUSEMOVE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						GBasicControlの左マウスボタンプレス処理では、
 *						親クラスの処理としてGM_CB_ONPRESSのコールバック
 *						処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBasicControl_OnLButtonPress( void *pSelf, unsigned long ulStatus, 
								GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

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
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						GBasicControlの左マウスボタンリリース処理では、
 *						親クラスの処理としてGM_CB_ONRELEASEのコールバック
 *						処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_OnLButtonRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->OnLButtonRelease( pSelf, ulStatus, gptPoint );
}
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GBasicControlのキープレス処理では、親クラスの処理
 *						としてGM_CB_ONKEYPRESSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GBasicControl_KeyPress( void *pSelf, unsigned short usKeyCode,	
							unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetGControlVMT()->KeyPress( pSelf, usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *						GBasicControlのキーリリース処理では、親クラスの
 *						処理としてGM_CB_ONKEYRELEASEのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_KeyRelease( 	void* pSelf, unsigned short usKeyCode,	
								unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->KeyRelease( pSelf, usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						GBasicControlのフォーカス設定処理では、親クラスの
 *						処理としてGM_CB_ONSETFOCUSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_SetFocus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->SetFocus( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *						GBasicControlのフォーカス消滅処理では、親クラスの
 *						処理としてGM_CB_ONKILLFOCUSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_KillFocus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->KillFocus( pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *						GBasicControlのタイマ処理では、親クラスの
 *						処理としてGM_CB_ONTIMERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GBasicControl_Timer( void *pSelf, unsigned short usTimerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGControlVMT()->Timer( pSelf,usTimerID );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ユーザ処理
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
long GBasicControl_User( void *pSelf, long lLParam, long lUParam )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetGControlVMT()->User( pSelf, lLParam, lUParam );
}


