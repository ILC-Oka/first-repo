#include <stdlib.h>
#include <string.h>
#include <gcontrol.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GControl用関数テーブル
 *
 *	<description>	:	GControlおよびその親クラスで定義している関数
 *						テーブル構造体である。GControlおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GControl_VMT vmt=
{
	/* GBaseWindow	>> */
	GControl_MessageProcedure,
	GControl_CallBackMessageProcedure,
	GControl_GetType,
	GControl_GetID,
	GControl_GetXPosition,
	GControl_GetYPosition,
	GControl_GetPosition,
	GControl_GetWidth,
	GControl_GetHeight,
	GControl_GetSize,
	GControl_SetBounds,
	GControl_GetBounds,
	GControl_CalcClientRect,
	GControl_GetClientRect,
	GControl_ClientToScreen,
	GControl_GetStyle,
	GControl_SetVisibleStatus,
	GControl_GetVisibleStatus,
	GControl_SetEnableStatus,
	GControl_GetEnableStatus,
	GControl_SetConsumableStatus,
	GControl_GetConsumableStatus,
	GControl_SetCaptionStatus,
	GControl_GetCaptionStatus,
	GControl_SetFocusStatus,
	GControl_GetFocusStatus,
	GControl_SetStyleStatus,
	GControl_GetStyleStatus,
	GControl_SetParent,
	GControl_GetParent,
	GControl_SetFocusInformation,
	GControl_GetFocusInformation,
	GControl_Create,
	GControl_Delete,
	GControl_ImportProperty,
	GControl_ExportProperty,
	GControl_Paint,
	GControl_OnDraw,
	GControl_OnNcDraw,
	GControl_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GControl_MouseMove,
	GControl_OnMouseMove,
	GControl_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GControl_LButtonPress,
	GControl_OnLButtonPress,
	GControl_OnNcLButtonPress,
	GControl_LButtonRelease,
	GControl_OnLButtonRelease,
	GControl_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GControl_RButtonPress,
	GControl_OnRButtonPress,
	GControl_OnNcRButtonPress,
	GControl_RButtonRelease,
	GControl_OnRButtonRelease,
	GControl_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GControl_KeyPress,
	GControl_KeyRelease,
	GControl_SetFocus,
	GControl_KillFocus,
	GControl_Timer,
	GControl_User,
	GControl_Char,
	GControl_Close,
	GControl_DeleteChild,
	GControl_SetMemorySpace,
	GControl_GetMemorySpace,
	GControl_SetDrawForceStatus,
	GControl_GetDrawForceStatus,
	GControl_SetRedrawStatus,
	GControl_GetRedrawStatus,
	GControl_ClearDrawStatus,
	GControl_AddDirtyRect,
	GControl_SetPrevTimerObject,
	GControl_GetPrevTimerObject,
	GControl_SetNextTimerObject,
	GControl_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GControl_AddDirtyRectLayer,
	GControl_SetDrawForceStatusLayer,
	GControl_GetDrawForceStatusLayer,
	GControl_SetRedrawStatusLayer,
	GControl_GetRedrawStatusLayer,
	GControl_SetLayerID,
	GControl_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GControl_HoldImageData,
	GControl_GetImageData,
	GControl_CleanImageData,
	GControl_Active,
	GControl_OnActive,
	GControl_SetActiveStatus,
	GControl_GetActiveStatus,

	GControl_OnCreate,
	GControl_PreDelete,
	GControl_PreKeyPress,
	GControl_PreKeyRelease,
	GControl_OnUser,
	GControl_PrePress,
	GControl_PreRelease,
	GControl_PrePaint,
	GControl_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GControl_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GControl_OnUpdateDB,	/* GUIデータベース対応 */
	GControl_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GControl_CallBackMessage,
	GControl_SetPrevBlinkControl,
	GControl_GetPrevBlinkControl,
	GControl_SetNextBlinkControl,
	GControl_GetNextBlinkControl,
	GControl_SetBlinkStatus,
	GControl_GetBlinkStatus,
	GControl_SetBlinkEnableStatus,
	GControl_GetBlinkEnableStatus,
	GControl_StartCaptionBlink,
	GControl_StopCaptionBlink,
	GControl_SetBlinkType,
	GControl_GetBlinkType,
	GControl_SetPrevScrollControl,
	GControl_GetPrevScrollControl,
	GControl_SetNextScrollControl,
	GControl_GetNextScrollControl,
	GControl_StartCaptionScroll,
	GControl_StopCaptionScroll,
	GControl_PauseCaptionScroll,
	GControl_RestartCaptionScroll,
	GControl_SetCaptionScrollStatus,
	GControl_GetCaptionScrollStatus,
	GControl_IsCaptionOutOfBounds,
	GControl_SetCaptionScrollDelayTime,
	GControl_GetCaptionScrollDelayTime,
	GControl_SetCaptionScrollRefreshTime,
	GControl_GetCaptionScrollRefreshTime,
	GControl_SetCaptionScrollMovementValue,
	GControl_GetCaptionScrollMovementValue,
	GControl_SetCaptionScrollStartPosition,
	GControl_GetCaptionScrollStartPosition,
	GControl_SetCaptionScrollPosition,
	GControl_GetCaptionScrollPosition,
	GControl_IsCaptionScrollFinish,
	GControl_SetCaptionScrollEnable,
	GControl_GetCaptionScrollEnable,
	GControl_UpdateScroll,
	GControl_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GControl_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GControl関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GControlオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GControl_VMT *GWGetGControlVMT( void )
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
 *	<description>	:	GControlオブジェクトのメモリを確保し、初期化を実施する。
 */
GControl* GWNewGControl( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GControl *pNewObject;

/* 	pNewObject = (GControl*)malloc(sizeof(GControl)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GControl*)GMMemoryAlloc( ucType, ucPlane, sizeof(GControl));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GControl) );

	GWInitGControl( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GControl* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GControlオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGControl( GControl* pSelf )
{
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

	((GBaseWindow*)pSelf)->usType = GCONTROL;

#if		(_USE_OUTPUT_SELECT_ != 0)
	pSelf->usOutputSelect = 0x0000;		/* 出力先選択		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	GDMZeroClear( &pSelf->gcbBlink, sizeof(GCaptionBlink) );
	GDMZeroClear( &pSelf->gcsScroll, sizeof(GCaptionScroll) );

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
 *						GControlでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( GClassName, message, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GControl )
GInheritMP( GBaseWindow )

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
 *						GControlでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( GClassName, message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GControl )
GEndClassCBMP()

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
short GControl_Create( void * pSelf, GBaseWindow *pParent )
{
	GPanel *pPanel;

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

	if( GWGetGBaseWindowVMT()->Create( (GBaseWindow*)pSelf, pParent ) == FALSE )
		return FALSE;

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		GWGetVmt( GControl_VMT,pSelf )->StartCaptionScroll( pSelf );
	}

	if( GWGetVmt( GControl_VMT,pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT,pSelf )->GetParent( pSelf );
		GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, (GControl*)pSelf );
	}

	return (short)GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONCREATE, 0, 0);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						GControlのオブジェクト削除処理では、
 *						GM_CB_ONDELETEのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_Delete( void * pSelf )
{
	GPanel *pPanel;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		GWGetVmt( GControl_VMT,pSelf )->StopCaptionScroll( pSelf );
	}

	if( GWGetVmt( GControl_VMT,pSelf )->GetBlinkEnableStatus( pSelf ) == TRUE ){
		pPanel = (GPanel*)GWGetVmt( GControl_VMT,pSelf )->GetParent( pSelf );
		GWGetVmt( GPanel_VMT, pPanel )->RemoveBlinkControl( pPanel, (GControl*)pSelf );
	}

	GWGetGBaseWindowVMT()->Delete( (GBaseWindow*)pSelf );
	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONDELETE, 0, 0);
	/*  停止忘れ回避の為、使用していたタイマを強制的に停止させる */
	GEKillTargetTimer( pSelf );
}

/*
 *	<summary>		:	プロパティ値をインポートする
 *
 *	<parameter>		:	(i)void *pSelf;				:コントロールオブジェクトへのポインタ
 *						(i)GBaseWindowProperty *pProperty;
 *													:プロパティ情報へのポインタ
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - 従来はGControlにはImportPropertyメソッドが実装され
 *							ていなかったが、GControlにメンバ変数が追加されたの
 *							で新規に実装を行う。
 *
 */
short GControl_ImportProperty(void *pSelf, const GBaseWindowProperty *pProperty)
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	const GControlProperty *	pControlProperty;
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* 親クラス(GBaseWindow)のプロパティをインポートする	*/
	if(!GWGetGBaseWindowVMT()->ImportProperty((GBaseWindow *)pSelf, pProperty)) {
		return FALSE;
	}

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* コントロール特有なプロパティをインポートする			*/
	pControlProperty = (const GControlProperty *)pProperty;
	((GControl *)pSelf)->usOutputSelect = pControlProperty->usOutputSelect;
													/* 出力先選択	*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* gcbBlinkとgcsScrollに関しては派生クラス側でインポート	*/
	/* 処理が実装されるのでここでは実装しない					*/

	return TRUE;
}

/*
 *	<summary>		:	プロパティ値をエクスポートする
 *
 *	<parameter>		:	(i)void *pSelf;				:コントロールオブジェクトへのポインタ
 *						(i)GBaseWindowProperty *pProperty;
 *													:プロパティ情報を格納するポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *	<histroy>		:	2005.12.21	Ver.1.62.000	原
 *						  - 従来はGControlにはExportPropertyメソッドが実装され
 *							ていなかったが、GControlにメンバ変数が追加されたの
 *							で新規に実装を行う。
 *
 */
void GControl_ExportProperty(void *pSelf, GBaseWindowProperty *pProperty)
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	GControlProperty *		pControlProperty;
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif/*CHECK_PARAMETER*/

	/* 親クラス(GBaseWindow)のプロパティをエクスポートする	*/
	GWGetGBaseWindowVMT()->ExportProperty((GBaseWindow*)pSelf, pProperty);

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* コントロール特有なプロパティをエクスポートする		*/
	pControlProperty = (GControlProperty *)pProperty;
	pControlProperty->usOutputSelect = ((GControl *)pSelf)->usOutputSelect;
													/* 出力先選択	*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* gcbBlinkとgcsScrollに関しては派生クラス側でエクスポート	*/
	/* 処理が実装されるのでここでは実装しない					*/

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCWDC *pDC:		;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GControlのクライアント領域描画処理では、
 *						GM_CB_ONDRAWのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_OnDraw(  void * pSelf, GWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW		hDraw;
	unsigned short	usOutput;
	GScreen *		pScreen;	/* スクリーンオブジェクト	*/
	short			nOutput;	/* ループカウンタ			*/
	unsigned short	usBit;		/* ビット操作用ワーク		*/
	short			nOutputBak;	/* */
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif/*CHECK_PARAMETER*/

	if( GWGetVmt( GControl_VMT, pSelf )->GetStyleStatus( pSelf, GW_STYLE_USERDRAW ) == FALSE ){
#if		(_USE_OUTPUT_SELECT_ == 0)
		GWGetVmt( GControl_VMT, pSelf )->DrawControl( pSelf, pDC );
#else /*(_USE_OUTPUT_SELECT_ == 0)*/

		pScreen = GWGetScreen();

		/* 描画ハンドルを取得		*/
		hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

		usBit = 0x0001;
		for(nOutput = 0; nOutput< 16; nOutput++) {
			if(pScreen->usUniqueOutput & usBit) {
				/* 描画先フレームバッファを変更する	*/
				nOutputBak = GDGetCurrentFrameBuffer( hDraw );
				GDSelectFrameBuffer(hDraw, nOutput);

				/* 現在選択されているフレームバッファの出力先ビットを取得	*/
				usOutput = (0x0001 << GDGetCurrentFrameBuffer(hDraw));

				/* 出力先選択ビットがONしていれば描画実行	*/
				if(((GControl *)pSelf)->usOutputSelect & usOutput) {
					GWGetVmt(GControl_VMT, pSelf)->DrawControl(pSelf, pDC);
				}

				/* 描画先フレームバッファを元に戻す	*/
				GDSelectFrameBuffer(hDraw, nOutputBak);
			}
			usBit <<= 1;
		}

#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
	}
	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONDRAW, (long)pDC, 0);
}
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。GControlの左マウスボタンリリース処理では、
 *						GM_CB_ONMOUSEMOVEのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GControl_OnMouseMove(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONMOUSEMOVE, ulStatus, *((long*)(&gptPoint)) );
}
#endif /* _ENABLE_MOUSEMOVE_ */
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						GControlの左マウスボタンプレス処理では、
 *						GM_CB_ONPRESSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GControl_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONPRESS, ulStatus, *((long*)(&gptPoint)));
	return TRUE;
}

/*
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						GControlの左マウスボタンリリース処理では、
 *						GM_CB_ONRELEASEのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00          関数作成
 *
 *						2005.03.05	K. Hara
 *						- アニメーション効果時のクライアント矩形取得に対応して
 *						  いなかったので対応
 *
 */
void GControl_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grClient;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONRELEASE, ulStatus, *((long*)(&gptPoint)) );

	/* クライアント領域の矩形座標値を取得 */
	if( GWGetVmt(GControl_VMT, pSelf)->MessageProcedure(pSelf, GM_GETTRANSFORMBOUNDS, (long)&grClient, 0)){
		/* GCFrameAnimationPanel::OnLButtonRelease内でgptPointがクライアント*/
		/* 矩形の左上座標を原点にするようにオフセットされているのでここでは	*/
		/* クライアント領域をオフセットさせて調整する						*/
		grClient.nXmin -= grClient.nXmin;
		grClient.nXmax -= grClient.nXmin;
		grClient.nYmin -= grClient.nYmin;
		grClient.nYmax -= grClient.nYmin;
	}
	else {
		GWGetVmt( GControl_VMT,pSelf )->GetClientRect(pSelf, &grClient);
	}

//	if( GRPointInRect( &gptPoint, &grClient ) == TRUE ){
	if( GWGetVmt( GControl_VMT, pSelf)->IsMousePointInBounds( pSelf, gptPoint ) == TRUE ){
		GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONCLICK, 0, 0 );
	}
}

#ifdef _ENABLE_RBUTTON_	/*  2006.03.20 マウス右ボタン対応>> */
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						GControlの左マウスボタンプレス処理では、
 *						GM_CB_ONPRESSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GControl_OnRButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONPRESS, ulStatus, *((long*)(&gptPoint)));
	return TRUE;
}

/*
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						GControlの左マウスボタンリリース処理では、
 *						GM_CB_ONRELEASEのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00          関数作成
 *
 *						2005.03.05	K. Hara
 *						- アニメーション効果時のクライアント矩形取得に対応して
 *						  いなかったので対応
 *
 */
void GControl_OnRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONRELEASE, ulStatus, *((long*)(&gptPoint)) );
}

#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GControlのキープレス処理では、GM_CB_ONKEYPRESS
 *						のコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GControl_KeyPress(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	long lRet;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( (lRet = GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONKEYPRESS, usKeyCode, ulStatus)) == -1 ){
		return FALSE;
	}
	return lRet;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *						GControlのキープレス処理では、GM_CB_ONKEYRELEASE
 *						のコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_KeyRelease(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONKEYRELEASE, usKeyCode, ulStatus);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						GControlのフォーカス設定処理では、親クラスの
 *						処理を実施後GM_CB_ONSETFOCUSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_SetFocus(  void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGBaseWindowVMT()->SetFocus( (GBaseWindow*)pSelf );
	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONSETFOCUS, 0, 0);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *						GControlのフォーカス消滅処理では、親クラスの
 *						処理を実施後GM_CB_ONKILLFOCUSのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_KillFocus(  void * pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGBaseWindowVMT()->KillFocus( (GBaseWindow*)pSelf );
	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONKILLFOCUS, 0, 0);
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
void GControl_Timer(  void * pSelf, unsigned short usTimerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			GWGetVmt( GControl_VMT,pSelf )->UpdateScroll( pSelf );
			break;
	}

	GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONTIMER, usTimerID, 0);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ユーザ処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GControlのユーザ処理では、親クラスの
 *						処理を実施後GM_CB_ONUSERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GControl_User(  void * pSelf, long lLParam, long lUParam )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GControl_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONUSER, lLParam, lUParam);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usMessage; :コールバックイベント種類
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
 *						戻り値:-1
 */
long GControl_CallBackMessage(  void *pSelf, unsigned short usMessage, long lLParam, long lUParam )
{
	GBaseWindow *pParent;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return -1;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pParent = GWGetVmt( GControl_VMT, pSelf)->GetParent( pSelf );
	if( pParent == NULL ) return -1;
	return GWGetVmt( GBaseWindow_VMT, pParent )->CallBackMessageProcedure( pParent, usMessage, GWGetVmt( GControl_VMT, pSelf)->GetID( pSelf ), lLParam, lUParam );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)GControl *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GControl_SetPrevBlinkControl( void *pSelf, GControl *pvPrev )
{
	((GControl*)pSelf)->gcbBlink.pvPrev = (void*)pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	ブリンク双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GControl* GControl_GetPrevBlinkControl( void *pSelf )
{
	return (GControl*)(((GControl*)pSelf)->gcbBlink.pvPrev);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)GControl *pvNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GControl_SetNextBlinkControl( void *pSelf, GControl *pvNext )
{
	((GControl*)pSelf)->gcbBlink.pvNext = (void*)pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *
 *	<return>		:	ブリンク双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直後のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GControl* GControl_GetNextBlinkControl( void *pSelf )
{
	return (GControl*)(((GControl*)pSelf)->gcbBlink.pvNext);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク状態の設定
 *
 *	<parameter>		:	unsigned char ucBlinkStatus;	:ブリンク状態
 *													GCBLINK_BLINK_OFF:OFF状態
 *													GCBLINK_BLINK_OFF:ON状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク状態を設定する。
 */
void GControl_SetBlinkStatus( void *pSelf, unsigned char ucBlinkStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GControl*)pSelf)->gcbBlink.ucStatus == ucBlinkStatus ){
		return;
	}
#endif

	((GControl*)pSelf)->gcbBlink.ucStatus = ucBlinkStatus;
	GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク状態
 *						GCBLINK_BLINK_OFF:OFF状態
 *						GCBLINK_BLINK_OFF:ON状態
 *
 *	<description>	:	オブジェクトのブリンク状態を設定する。
 */
unsigned char GControl_GetBlinkStatus( void *pSelf )
{
	return ((GControl*)pSelf)->gcbBlink.ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の設定
 *
 *	<parameter>		:	unsigned char ucEnable;	:ブリンク動作の設定
 *										GCBLINK_BLINK_DISABLE:動作しない
 *										GCBLINK_BLINK_ENABLE:動作する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を設定する。
 */
void GControl_SetBlinkEnableStatus( void *pSelf, unsigned char ucEnable ) 
{
	GPanel *pPanel;

	((GControl*)pSelf)->gcbBlink.gcbpProperty.ucBlink = ucEnable;
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	if( ucEnable == FALSE ){
		GWGetVmt( GPanel_VMT, pPanel )->RemoveBlinkControl( pPanel, (GControl*)pSelf );
	}else if( ucEnable == TRUE ){
		GWGetVmt( GPanel_VMT, pPanel )->AddBlinkControl( pPanel, (GControl*)pSelf );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の取得
 *
 *	<parameter>		:	unsigned char ucEnable;	:ブリンク動作の設定
 *													FALSE:動作しない
 *													TRUE:動作する
 *
 *	<return>		:	ブリンク動作の設定
 *						FALSE:動作しない
 *						TRUE:動作する
 *
 *	<description>	:	オブジェクトのブリンク動作を取得する。
 */
unsigned char GControl_GetBlinkEnableStatus( void *pSelf ) 
{
	return ((GControl*)pSelf)->gcbBlink.gcbpProperty.ucBlink;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を開始する。
 */
void GControl_StartCaptionBlink( void *pSelf )
{
	GWGetVmt( GControl_VMT, pSelf )->SetBlinkEnableStatus( pSelf, GCBLINK_BLINK_ENABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を停止する。
 */
void GControl_StopCaptionBlink( void *pSelf )
{
	GWGetVmt( GControl_VMT, pSelf )->SetBlinkEnableStatus( pSelf, GCBLINK_BLINK_DISABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク種類の設定
 *
 *	<parameter>		:	unsigned char ucBlinkType;
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク種類を設定する。
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 */
void GControl_SetBlinkType( void *pSelf, unsigned char ucBlinkType )
{
	((GControl*)pSelf)->gcbBlink.gcbpProperty.ucBlinkType = ucBlinkType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク種類の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク種類:
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 *
 *	<description>	:	オブジェクトのブリンク種類を取得する。
 */
unsigned char GControl_GetBlinkType( void *pSelf )
{
	return ((GControl*)pSelf)->gcbBlink.gcbpProperty.ucBlinkType;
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
void GControl_SetPrevScrollControl( void *pSelf, GControl *pvPrev )
{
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
GControl* GControl_GetPrevScrollControl( void *pSelf )
{
	return (GControl*)(((GControl*)pSelf)->gcsScroll.pvPrev);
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
void GControl_SetNextScrollControl( void *pSelf, GControl *pvNext )
{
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
GControl* GControl_GetNextScrollControl( void *pSelf )
{
	return (GControl*)(((GControl*)pSelf)->gcsScroll.pvNext);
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
 */void GControl_StartCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollStatus( pSelf, GCSCROLL_STATUS_PLAY );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->AddScrollControl( pPanel, (GControl*)pSelf );
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollPosition( pSelf, 0 );
	GEGetSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev );
	GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
void GControl_StopCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollStatus( pSelf, GCSCROLL_STATUS_STOP );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_STOP;
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollPosition( pSelf, 0 );
	GWGetVmt( GPanel_VMT, pPanel )->RemoveScrollControl( pPanel, (GControl*)pSelf );
	GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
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
void GControl_PauseCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollStatus( pSelf,GCSCROLL_STATUS_PAUSE );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->RemoveScrollControl( pPanel, (GControl*)pSelf );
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
void GControl_RestartCaptionScroll( void *pSelf )
{
	GPanel *pPanel;
	if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	GWGetVmt( GControl_VMT, pSelf )->SetCaptionScrollStatus( pSelf,GCSCROLL_STATUS_PLAY );
	pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->AddScrollControl( pPanel, (GControl*)pSelf );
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
void GControl_SetCaptionScrollStatus( void *pSelf, unsigned char ucStatus )
{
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
unsigned char GControl_GetCaptionScrollStatus( void *pSelf )
{
	return ((GControl*)pSelf)->gcsScroll.ucStatus;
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
short GControl_IsCaptionOutOfBounds( void *pSelf )
{
	return FALSE;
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
void GControl_SetCaptionScrollDelayTime( void *pSelf, unsigned long ulTime )
{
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
unsigned long GControl_GetCaptionScrollDelayTime( void *pSelf )
{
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
void GControl_SetCaptionScrollRefreshTime( void *pSelf, unsigned long ulTime )
{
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
unsigned long GControl_GetCaptionScrollRefreshTime( void *pSelf )
{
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
void GControl_SetCaptionScrollMovementValue( void *pSelf, unsigned short usMovementValue )
{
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
unsigned short  GControl_GetCaptionScrollMovementValue( void *pSelf )
{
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
void GControl_SetCaptionScrollStartPosition( void *pSelf, unsigned char ucStartPosition )
{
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
unsigned char GControl_GetCaptionScrollStartPosition( void *pSelf )
{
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
void GControl_SetCaptionScrollPosition( void *pSelf, long lPosition )
{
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
long GControl_GetCaptionScrollPosition( void *pSelf )
{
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
void GControl_UpdateScroll( void *pSelf )
{
	GSystemTime stNow;
	GEGetSystemTime( &stNow );

	if( GCSCROLL_STATUS_PLAY != GWGetVmt( GControl_VMT, pSelf)->GetCaptionScrollStatus( pSelf ) ){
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
					if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
						if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							GWGetVmt( GControl_VMT, pSelf)->StopCaptionScroll( pSelf );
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
					if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
						if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							GWGetVmt( GControl_VMT, pSelf)->StopCaptionScroll( pSelf );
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
				if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
					GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
					if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
						GWGetVmt( GControl_VMT, pSelf)->StopCaptionScroll( pSelf );
					}
					break;
				}
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				((GControl*)pSelf)->gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_SCROLL:
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
					((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_END;
					break;
				}
			}
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval != 0 && ((GControl*)pSelf)->gcsScroll.gcspProperty.ulInterval <= (unsigned)GECompareSystemTime( &((GControl*)pSelf)->gcsScroll.stPrev, &stNow ) )
			{
				((GControl*)pSelf)->gcsScroll.lScrollPosition += ((GControl*)pSelf)->gcsScroll.gcspProperty.usMovementValue;
				((GControl*)pSelf)->gcsScroll.stPrev = stNow;
				GWGetVmt( GControl_VMT, pSelf)->AddRefreshRect(  pSelf, NULL, GW_REFRESH_BGERASE );
				if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionScrollFinish( pSelf) ==TRUE ){
					((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_END;
				}
			}
			break;
		case GCSCROLL_ACTION_END:
			GWGetVmt( GControl_VMT, pSelf)->CallBackMessage(  pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
			if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
				GWGetVmt( GControl_VMT, pSelf)->StopCaptionScroll( pSelf );
			}else{
				if( ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( GWGetVmt( GControl_VMT, pSelf)->IsCaptionOutOfBounds( pSelf ) == FALSE ){
						((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						break;
					}
				}
				GWGetVmt( GControl_VMT, pSelf)->SetCaptionScrollPosition(  pSelf, 0 );
				((GControl*)pSelf)->gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			((GControl*)pSelf)->gcsScroll.stPrev = stNow;
			GWGetVmt( GControl_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
			break;
	}	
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
short GControl_IsCaptionScrollFinish( void *pSelf )
{
	return TRUE;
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
void GControl_SetCaptionScrollEnable( void *pSelf, unsigned char ucEnable )
{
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
unsigned char GControl_GetCaptionScrollEnable( void *pSelf )
{
	return  ((GControl*)pSelf)->gcsScroll.gcspProperty.ucScroll;
}

void GControl_DrawControl( void *pSelf, GWDC *pDC )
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

	return;
}

/*
 *	<histroy>		:  1.60			関数作成
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short nErase;		:背景描画有無((将来拡張用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。nEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GControl_AddRefreshRect( void *pSelf, GRect *pRefresh, short fErase )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGBaseWindowVMT()->AddRefreshRect( pSelf, pRefresh, fErase );
}

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	コントロールの出力先指定を変更する
 *
 *	<parameter>		:	(i)void pSelf;				:自オブジェクトへのポインタ
 *						(i)short nOutpuｔ;			:出力先指定(0～15)
 *						(i)short nEnable;			:出力選択
 *														TRUE :Enable
 *														FALSE:Disable
 *
 *	<return>		:	出力先指定に成功した場合はTRUE、失敗した場合はFALSEが返る。
 *						失敗の原因は以下の通り。
 *						1).	引数pSelfがコントロールオブジェクトでない
 *						2).	出力先指定nOutputが不正な値
 *
 *	<description>	:	pSelfで指定されたコントロールに対して出力先指定を変更
 *						（設定）する。
 *						出力先指定nOutputは、GResource.hに定義される出力先定義
 *						を指定する。
 *						出力選択nEnableは、nOutputで指定される出力先に対して該当
 *						コントロールを出力するか否かを指定する。TRUEの場合は出力
 *						イネーブルで、FALSEの場合はディゼーブルとなる。
 *
 *	<histroy>		:	2005.12.05	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GControl_SetOutputSelect(void *pSelf, short nOutput, short nEnable)
{
	GControl *	pControl;
	unsigned short	usLastValue;

#ifdef	CHECK_PARAMETER
	/* 引数チェック		*/
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
	if(nOutput < 0 || nOutput >= 16) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	pControl = (GControl *)pSelf;
	usLastValue = pControl->usOutputSelect;

	if(nEnable) {
		/* イネーブルの場合		*/
		pControl->usOutputSelect |= (0x0001 << nOutput);			/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		pControl->usOutputSelect &= (0xFFFF^(0x0001 << nOutput));	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば再描画準備	*/
	if(usLastValue != pControl->usOutputSelect) {
		GWGetVmt(GControl_VMT, pControl)->AddRefreshRect(pControl, NULL, GW_REFRESH_BGERASE);
	}

	return TRUE;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
