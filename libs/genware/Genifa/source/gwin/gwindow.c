#include <stdlib.h>
#include <string.h>
#include <gwindow.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GWindow用関数テーブル
 *
 *	<description>	:	GWindowおよびその親クラスで定義している関数
 *						テーブル構造体である。GWindowおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GWindow_VMT vmt=
{
	/* GBaseWindow	>> */
	GWindow_MessageProcedure,
	GWindow_CallBackMessageProcedure,
	GWindow_GetType,
	GWindow_GetID,
	GWindow_GetXPosition,
	GWindow_GetYPosition,
	GWindow_GetPosition,
	GWindow_GetWidth,
	GWindow_GetHeight,
	GWindow_GetSize,
	GWindow_SetBounds,
	GWindow_GetBounds,
	GWindow_CalcClientRect,
	GWindow_GetClientRect,
	GWindow_ClientToScreen,
	GWindow_GetStyle,
	GWindow_SetVisibleStatus,
	GWindow_GetVisibleStatus,
	GWindow_SetEnableStatus,
	GWindow_GetEnableStatus,
	GWindow_SetConsumableStatus,
	GWindow_GetConsumableStatus,
	GWindow_SetCaptionStatus,
	GWindow_GetCaptionStatus,
	GWindow_SetFocusStatus,
	GWindow_GetFocusStatus,
	GWindow_SetStyleStatus,
	GWindow_GetStyleStatus,
	GWindow_SetParent,
	GWindow_GetParent,
	GWindow_SetFocusInformation,
	GWindow_GetFocusInformation,
	GWindow_Create,
	GWindow_Delete,
	GWindow_ImportProperty,
	GWindow_ExportProperty,
	GWindow_Paint,
	GWindow_OnDraw,
	GWindow_OnNcDraw,
	GWindow_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow_MouseMove,
	GWindow_OnMouseMove,
	GWindow_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow_LButtonPress,
	GWindow_OnLButtonPress,
	GWindow_OnNcLButtonPress,
	GWindow_LButtonRelease,
	GWindow_OnLButtonRelease,
	GWindow_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow_RButtonPress,
	GWindow_OnRButtonPress,
	GWindow_OnNcRButtonPress,
	GWindow_RButtonRelease,
	GWindow_OnRButtonRelease,
	GWindow_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow_KeyPress,
	GWindow_KeyRelease,
	GWindow_SetFocus,
	GWindow_KillFocus,
	GWindow_Timer,
	GWindow_User,
	GWindow_Char,
	GWindow_Close,
	GWindow_DeleteChild,
	GWindow_SetMemorySpace,
	GWindow_GetMemorySpace,
	GWindow_SetDrawForceStatus,
	GWindow_GetDrawForceStatus,
	GWindow_SetRedrawStatus,
	GWindow_GetRedrawStatus,
	GWindow_ClearDrawStatus,
	GWindow_AddDirtyRect,
	GWindow_SetPrevTimerObject,
	GWindow_GetPrevTimerObject,
	GWindow_SetNextTimerObject,
	GWindow_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow_AddDirtyRectLayer,
	GWindow_SetDrawForceStatusLayer,
	GWindow_GetDrawForceStatusLayer,
	GWindow_SetRedrawStatusLayer,
	GWindow_GetRedrawStatusLayer,
	GWindow_SetLayerID,
	GWindow_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GWindow_HoldImageData,
	GWindow_GetImageData,
	GWindow_CleanImageData,
	GWindow_Active,
	GWindow_OnActive,
	GWindow_SetActiveStatus,
	GWindow_GetActiveStatus,

	GWindow_OnCreate,
	GWindow_PreDelete,
	GWindow_PreKeyPress,
	GWindow_PreKeyRelease,
	GWindow_OnUser,
	GWindow_PrePress,
	GWindow_PreRelease,
	GWindow_PrePaint,
	GWindow_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow_OnUpdateDB,	/* GUIデータベース対応 */
	GWindow_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GWindow_AttachPanel,
	GWindow_GetPanel,
#ifndef _DISABLE_POINTING_DEVICE_
	GWindow_LButtonPressPanel,
#ifdef _ENABLE_RBUTTON_
	GWindow_RButtonPressPanel,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow_DrawPanel,
	GWindow_SetTitleBarStatus,
	GWindow_GetTitleBarStatus,
	GWindow_SetCloseButtonStatus,
	GWindow_GetCloseButtonStatus,
	GWindow_SetEdgeStatus,
	GWindow_GetEdgeStatus,
	GWindow_GetPartRect,

	GWindow_SetModalStatus,
	GWindow_GetModalStatus,
	GWindow_BeginModal,
	GWindow_EndModal,
	GWindow_GetRetValue,
};

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	GWindow関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GWindowオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GWindow_VMT *GWGetGWindowVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GWindowオブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow* GWNewGWindow( void )	/*  ILC 引数がない場合の宣言修正 */
{
	unsigned char ucType,ucPlane;
	GWindow *pNewObject;

/* 	pNewObject = (GWindow*)malloc(sizeof(GWindow)); */
	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GWindow) );
	GWInitGWindow( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)void* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GWindowオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGWindow( GWindow* pSelf )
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

	((GBaseWindow*)pSelf)->usType = GWINDOW;
	pSelf->pPanel = NULL;
#ifndef _DISABLE_POINTING_DEVICE_
	pSelf->pOnLBPPanel = NULL;
#ifdef _ENABLE_RBUTTON_
	pSelf->pOnRBPPanel = NULL;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	pSelf->nRetValue = 0;

	pSelf->fChangeLocale = FALSE;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						ウィンドウでは無処理である。
 */
GClassMP( GWindow )
/* イベントサーチ機能対応 ILC >> */
/* GInheritMP( GBaseWindow ) */
		default:
			{
				int nRet;
				GPanel *pPanel;
				/*  親オブジェクトの処理を実施 */
				nRet = GWGetGBaseWindowVMT()->MessageProcedure( pSelf, usMessage, lLParam, lUParam );
				if( nRet != -1 ){
					/*  戻り値が-1でない場合は処理を実行済みのためリターン */
					return nRet;
				}

				pPanel = GWGetVmt( GWindow_VMT, pSelf)->GetPanel( pSelf );
				/* パネルのイベントサーチ */
				if( pPanel ){
					nRet = GWGetVmt( GPanel_VMT, pPanel)->MessageProcedure( pPanel, usMessage, lLParam, lUParam ); 
					if( nRet != -1 ){
						/*  戻り値が-1でない場合は処理を実行済みのためリターン */
						return nRet;
					}
				}
			}
			break;
	}
	return -1;
}
/* イベントサーチ機能 ILC << */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						ウィンドウでは無処理である。
 */
GClassCBMP( GWindow )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GWindowProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGWindowオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGWindowProperty*にキャストしている。
 *						引数にはGWindowProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport )
{
	GWindowProperty *pProperty;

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
	if( GWGetGBaseWindowVMT()->ImportProperty( (GBaseWindow*)pSelf, pImport ) == FALSE )
		return FALSE;

	/* GWindowPropertyにキャスト */
	pProperty = (GWindowProperty*)pImport;

	((GWindow*)pSelf)->usStringID = pProperty->usStringID;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GWindowProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GWindowオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGWindowProperty*にキャストしている。
 *						引数にはGWindowProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_ExportProperty( void *pSelf, GBaseWindowProperty *pExport )
{
	GWindowProperty *pProperty;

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

	GWGetGBaseWindowVMT()->ExportProperty( (GBaseWindow*)pSelf, pExport );

	pProperty = (GWindowProperty*)pExport;
	pProperty->usStringID = ((GWindow*)pSelf)->usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	GPanelの関連付け
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GPanel *pNewPanel;	:関連付けするGPanelクラスへのポインタ
 *
 *	<return>		:	関連付けされていたGPanelオブジェクトへのポインタ。
 *
 *	<description>	:	ウィンドウとして表示するCPanelオブジェクトを
 *						ウィンドウに関連付けする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 *						pNewPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPanel *GWindow_AttachPanel( void *pSelf, GPanel *pNewPanel )
{
	GPanel *pOldPanel;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNewPanel == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* パネル入れ替え */
	pOldPanel = ((GWindow*)pSelf)->pPanel;
	((GWindow*)pSelf)->pPanel = pNewPanel;

#ifndef _DISABLE_POINTING_DEVICE_
	/* 左マウスプレスオブジェクトが削除されるオブジェクトならば、NULLに */
	if( ((GWindow*)pSelf)->pOnLBPPanel == pOldPanel ) ((GWindow*)pSelf)->pOnLBPPanel = NULL;

#ifdef _ENABLE_RBUTTON_
	/* 右マウスプレスオブジェクトが削除されるオブジェクトならば、NULLに */
	if( ((GWindow*)pSelf)->pOnRBPPanel == pOldPanel ) ((GWindow*)pSelf)->pOnRBPPanel = NULL;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	return pOldPanel;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGPanelオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに関連付けされたGPanelオブジェクトの
 *						取得を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPanel *GWindow_GetPanel( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GWindow*)pSelf)->pPanel;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。
 *						GWindowでは、
 *						クライアント領域の描画呼び出し
 *						を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_Paint(  void *pSelf, GWDC *pDC )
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

	GWGetVmt( GWindow_VMT, pSelf)->OnDraw( pSelf, pDC );

	if( ((GBaseWindow*)pSelf)->nActive == 0 ){
		((GBaseWindow*)pSelf)->nActive = 1;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GWindowオブジェクトでは、関連付けされている
 *						GPanelオブジェクトを描画処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_OnDraw(  void *pSelf, GWDC *pDC )
{
	GRect		grEdge;			/* 立体枠領域格納変数へのポインタ		*/
	GRect		grTitleBar;		/* タイトルバー領域格納変数へのポインタ	*/
	GRect		grCloseButton;	/* 終了ボタン領域格納変数へのポインタ	*/
	GRect		grPanel;		/* パネル領域格納変数へのポインタ		*/

#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw;		/* 描画ハンドル				*/
	GScreen *		pScreen;	/* スクリーンオブジェクト	*/
	short			nOutput;	/* ループカウンタ			*/
	unsigned short	usBit;		/* ビット操作用ワーク		*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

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

#if		(_USE_OUTPUT_SELECT_ == 0)
	/* ウィンドウフレーム(矩形枠,タイトルバー,etc.)描画	*/
	GWindow_DrawWindowFrame(pSelf, pDC);
#else /*(_USE_OUTPUT_SELECT_ == 0)*/
	/* スクリーンオブジェクトを取得	*/
	pScreen = GWGetScreen();

	/* 描画ハンドルを取得			*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

	usBit = 0x0001;
	for(nOutput = 0; nOutput < 16; nOutput++) {
		if(pScreen->usUniqueOutput & usBit) {
			/* 描画先フレームバッファを変更する	*/
			GDSelectFrameBuffer(hDraw, nOutput);
			/* ウィンドウフレーム(矩形枠,タイトルバー,etc.)描画	*/
			GWindow_DrawWindowFrame(pSelf, pDC);
		}
		/*									*/
		usBit <<= 1;
	}
#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
	
	/* クライアント領域の矩形座標を取得		*/
	GWGetVmt(GWindow_VMT, pSelf)->GetPartRect(pSelf, &grEdge, &grTitleBar, &grCloseButton, &grPanel);

	/* 管理するパネル描画 */
	GWGetVmt( GWindow_VMT, ((GWindow*)pSelf)->pPanel )->SetBounds( ((GWindow*)pSelf)->pPanel, &grPanel );
	GWGetVmt( GWindow_VMT, pSelf)->DrawPanel( pSelf, pDC );
}

/*
 *	<summary>		:	ウィンドウ枠描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:ウィンドウオブジェクト
 *						(i)GWDC *pDC;		:描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	従来GWindow_OnDraw内で実行していたウィンドウ枠(矩形枠・
 *						タイトルバー)描画処理を本関数に独立させる。
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - ソースコードの整理のため、OnDraw関数より独立させた
 *
 */
void GWindow_DrawWindowFrame(void *pSelf, GWDC *pDC)
{
	HGDRAW		hDraw;			/* 描画ハンドル							*/
	HGFONT		hFont;			/* フォントハンドル						*/
	GRect		grInside;		/*										*/
	GRect		grEdge;			/* 立体枠領域格納変数へのポインタ		*/
	GRect		grTitleBar;		/* タイトルバー領域格納変数へのポインタ	*/
	GRect		grCloseButton;	/* 終了ボタン領域格納変数へのポインタ	*/
	GRect		grPanel;		/* パネル領域格納変数へのポインタ		*/
	GBorder		gbBorder;		/*										*/
	GCaption	gcCaption = {0, GCAPTION_POS_LEFT, GCAPTION_POS_CENTER, 1, 0, 0, 0};
								/*										*/
/*[NSV800]PLCDataTrace 2008.01.31 >>*/
#ifndef	_DISABLE_GLAYER
	GScreen*		gscrP = GWGetScreen();
	GScreen_VMT*	scrVmt = GWGetVmt( GScreen_VMT, gscrP);
	GWindow_VMT*	winVmt = GWGetVmt( GWindow_VMT, pSelf);
#endif/*_DISABLE_GLAYER_*/
/*[NSV800]PLCDataTrace 2008.01.31 <<*/

	/* 描画ハンドル取得	*/
	hDraw = GWGetVmt(GWDC_VMT, pDC)->GetHGDRAW(pDC);

	GWGetVmt(GWindow_VMT, pSelf)->GetPartRect(pSelf, &grEdge, &grTitleBar, &grCloseButton, &grPanel);

#ifndef	_DISABLE_GLAYER_
	if( ( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == FALSE && GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatus( pSelf ) == TRUE ) ||
		( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE  && GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == TRUE ) ){
#else /*_DISABLE_GLAYER_*/
	if( GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatus( pSelf ) == TRUE ){ 
#endif/*_DISABLE_GLAYER_*/

		/* ウィンドウ枠表示 */
		if( GWGetVmt( GWindow_VMT, pSelf)->GetEdgeStatus( pSelf ) == TRUE ){
#ifndef	_DISABLE_GLAYER_
			if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE && GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) != ((GBaseWindow*)pSelf)->usLayerID ){
				GLayer glParam;
				GDGetLayerParam( hDraw, &glParam );
				GDSetPenColor( hDraw, glParam.gcTransparentColor );
				GDSetFillAttribute( hDraw, NO_DRAW, NO_DRAW_COLOR, NO_DRAW_COLOR );
				GDDrawRect( hDraw, &grEdge );
			}else{
#endif/*_DISABLE_GLAYER_*/
/* 色環境 */
#ifndef _DISABLE_GLAYER_
				gbBorder = *GRCLoadBorder( 
					GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
					((GBaseWindow*)pSelf)->usLayerID,
					GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemBorderID( GWGetScreen(), ((GBaseWindow*)pSelf)->usLayerID ) );
#else /* _DISABLE_GLAYER_ */
				gbBorder = *GRCLoadBorder( 
					1, 1,
					GWGetVmt( GScreen_VMT, GWGetScreen() )->GetSystemBorderID( GWGetScreen(), 1 ) );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
				gbBorder.gcLineColor = NO_DRAW_COLOR;
				gbBorder.nSize = 1;
				GDDrawRectBorder( hDraw, &grEdge, NULL, &gbBorder, FALSE );
#ifndef	_DISABLE_GLAYER_
			}
#endif/*_DISABLE_GLAYER_*/
		}

		/* タイトルバー表示 */
		if( GWGetVmt( GWindow_VMT, pSelf)->GetTitleBarStatus( pSelf ) == TRUE ){
#ifndef	_DISABLE_GLAYER_
			if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE && GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) != ((GBaseWindow*)pSelf)->usLayerID ){
				GLayer glParam;
				GDGetLayerParam( hDraw, &glParam );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );
				GDSetFillColor( hDraw, glParam.gcTransparentColor, 
										glParam.gcTransparentColor );
				/* 描画 */
				GDDrawRect( hDraw, &grTitleBar );
			}else{
#endif/*_DISABLE_GLAYER_*/
				GDSetPenSize( hDraw, 1, 1 );
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
/*[NSV800]PLCDataTrace 2008.01.31 >>*/
//				GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemBackColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ) );
//				GDSetFillColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemActiveColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ), GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemInactiveColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ) );
				unsigned short	usLayerID = GWGetVmt(GWindow_VMT, pSelf)->GetLayerID(pSelf);
				GColor			gcBack = scrVmt->GetSystemBackColor(gscrP, usLayerID);
				GColor			gcActive = scrVmt->GetSystemActiveColor(gscrP, usLayerID);
				GColor			gcInactive = scrVmt->GetSystemInactiveColor(gscrP, usLayerID);
				GDSetPenColor(hDraw, gcBack);
				GDSetFillColor(hDraw, gcActive, gcInactive);
/*[NSV800]PLCDataTrace 2008.01.31 <<*/
#else
				GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemBackColor( GWGetScreen(), 0 ) );
				GDSetFillColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemActiveColor( GWGetScreen(), 0 ), GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemInactiveColor( GWGetScreen(), 0 ) );
#endif
/* 色環境 2007/06/14 >> */
				if( GWGetVmt( GWindow_VMT, pSelf)->GetFocusStatus( pSelf ) == TRUE ){
					GDSetFillPattern( hDraw, FILL_FORE_COLOR );
				}else{
					GDSetFillPattern( hDraw, FILL_BACK_COLOR );
				}
				/* 描画 */
				GDDrawRect( hDraw, &grTitleBar );

				/* システム前景色設定 */
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
				GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ) );
#else
				GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), 0 ) );
#endif
/* 色環境 2007/06/14 >> */

				/* タイトル文字列描画 */
				/* システムフォント設定 */
				hFont = GDSetSimpleFontResource( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemFontID( GWGetScreen() ) );
				if(hFont != NULL) {
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
/*[NSV800]PLCDataTrace 2008.01.31 >>*/
//					gcCaption.gcColor = GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) );
					gcCaption.gcColor = scrVmt->GetSystemForeColor(gscrP, usLayerID);
/*[NSV800]PLCDataTrace 2008.01.31 <<*/
#else
					gcCaption.gcColor = GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), 0 );
#endif
/* 色環境 2007/06/14 >> */
					/* 文字列描画 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
					GDDrawCaptionStringResource( hDraw, &grTitleBar, &gcCaption, ((GWindow*)pSelf)->usStringID );
				}

				/* 終了ボタン表示 */
				GDSetPenSize( hDraw, 1, 1 );
				if( GWGetVmt( GWindow_VMT, pSelf)->GetCloseButtonStatus( pSelf ) == TRUE ){
					/* 終了ボタン枠描画 */
					GDDrawRectBorder( hDraw, &grCloseButton, &grInside, &gbBorder, FALSE );
					GDSetPenColor( hDraw, NO_DRAW_COLOR );
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
/*[NSV800]PLCDataTrace 2008.01.31 >>*/
//					GDSetFillAttribute( hDraw, FILL_BACK_COLOR, 
//							GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ), 
//							GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemBackColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ) );
					usLayerID = winVmt->GetLayerID(pSelf);
					gcBack = scrVmt->GetSystemBackColor( gscrP, usLayerID );
					GColor	gcFore = scrVmt->GetSystemForeColor( gscrP, usLayerID );
					GDSetFillAttribute(hDraw, FILL_BACK_COLOR, gcFore, gcBack);
/*[NSV800]PLCDataTrace 2008.01.31 <<*/
#else
					GDSetFillAttribute( hDraw, FILL_BACK_COLOR, 
							GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), 0 ), 
							GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemBackColor( GWGetScreen(), 0 ) );
#endif
/* 色環境 2007/06/14 >> */
					GDDrawRect( hDraw, &grInside );

					/* ×描画 */
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
/*[NSV800]PLCDataTrace 2008.01.31 >>*/
//					GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), GWGetVmt( GWindow_VMT, pSelf)->GetLayerID( pSelf ) ) );
					GDSetPenColor( hDraw, gcFore );
/*[NSV800]PLCDataTrace 2008.01.31 <<*/
#else
					GDSetPenColor( hDraw, GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemForeColor( GWGetScreen(), 0 ) );
#endif
/* 色環境 2007/06/14 >> */
					GDMoveTo( hDraw, (short)(grInside.nXmin + 1),(short)(grInside.nYmin + 1 ));
					GDLineTo( hDraw, (short)(grInside.nXmax - 1),(short)(grInside.nYmax - 1 ));
					GDMoveTo( hDraw, (short)(grInside.nXmin + 1),(short)(grInside.nYmax - 1 ));
					GDLineTo( hDraw, (short)(grInside.nXmax - 1),(short)(grInside.nYmin + 1 ));
				}

				if(hFont != NULL) {
					GFReleaseFont( hFont );								  /* 開放 */
				}
#ifndef	_DISABLE_GLAYER_
			}
#endif/*_DISABLE_GLAYER_*/
		}
	}

	return;
}

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
long GWindow_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GPanel *pPanel;
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	pPanel = ((GWindow*)pSelf)->pPanel;
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel, &grPanel );
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( GWGetVmt( GPanel_VMT, pPanel)->GetEnableStatus( pPanel ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

				GWGetVmt( GPanel_VMT, pPanel)->MouseMove( pPanel, ulStatus, gptChild );
				return TRUE;
			}
		}
		if( GWGetVmt( GPanel_VMT, pPanel)->GetConsumableStatus( pPanel ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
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
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GWindowオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GWindow_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GRect grEdge,grTitleBar,grCloseButton,grPanel;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->GetPartRect( pSelf, &grEdge, &grTitleBar, &grCloseButton, &grPanel );

	if( GWGetVmt( GWindow_VMT, pSelf)->GetTitleBarStatus( pSelf ) == TRUE && 
				GWGetVmt( GWindow_VMT, pSelf)->GetCloseButtonStatus( pSelf ) == TRUE ){
		if( GRPointInRect( &gptPoint, &grCloseButton ) ){
			if( GWGetVmt( GWindow_VMT, pSelf)->GetModalStatus( pSelf ) == FALSE ){
				GWGetVmt( GWindow_VMT, pSelf)->Close( pSelf );
			}else{
				GWGetVmt( GWindow_VMT, pSelf)->EndModal( pSelf, 0 );
			}
			return TRUE;
		}
	}
	if( ((GWindow*)pSelf)->pPanel != NULL ){
		GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pPanel )->SetBounds( ((GWindow*)pSelf)->pPanel, &grPanel );
		GWGetVmt( GWindow_VMT, pSelf)->LButtonPressPanel( pSelf, ulStatus, gptPoint );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GWindowオブジェクト
 *						では関連付けされたGPanelオブジェクトに対する
 *						処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GWindow*)pSelf)->pOnLBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnLBPPanel)->GetXPosition(((GWindow*)pSelf)->pOnLBPPanel), (short)-GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnLBPPanel)->GetYPosition(((GWindow*)pSelf)->pOnLBPPanel) );

		GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnLBPPanel )->LButtonRelease( ((GWindow*)pSelf)->pOnLBPPanel, ulStatus, gptPoint );

		((GWindow*)pSelf)->pOnLBPPanel = NULL;
	}
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGPanelオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	関連付けされたGPanelオブジェクトに対するLButtonPressの
 *						処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GWindow_LButtonPressPanel(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GPanel *pPanel;
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pPanel = ((GWindow*)pSelf)->pPanel;
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel, &grPanel );
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( GWGetVmt( GPanel_VMT, pPanel)->GetEnableStatus( pPanel ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

				if( GWGetVmt( GPanel_VMT, pPanel)->PrePress( pPanel, ulStatus, gptChild, &lReturnValue ) == TRUE ){
					GWGetVmt( GPanel_VMT, pPanel)->LButtonPress( pPanel, ulStatus, gptChild );
				}

				((GWindow*)pSelf)->pOnLBPPanel = pPanel;
				return TRUE;
			}
		}
		if( GWGetVmt( GPanel_VMT, pPanel)->GetConsumableStatus( pPanel ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}
#ifdef _ENABLE_RBUTTON_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GWindowオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GWindow_OnRButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->RButtonPressPanel( pSelf, ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GWindowオブジェクト
 *						では関連付けされたGPanelオブジェクトに対する
 *						処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_OnRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	if( ((GWindow*)pSelf)->pOnRBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnRBPPanel)->GetXPosition(((GWindow*)pSelf)->pOnRBPPanel), (short)-GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnRBPPanel)->GetYPosition(((GWindow*)pSelf)->pOnRBPPanel) );

		GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pOnRBPPanel )->RButtonRelease( ((GWindow*)pSelf)->pOnRBPPanel, ulStatus, gptPoint );

		((GWindow*)pSelf)->pOnRBPPanel = NULL;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGPanelオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	関連付けされたGPanelオブジェクトに対するLButtonPressの
 *						処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GWindow_RButtonPressPanel(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GPanel *pPanel;
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	pPanel = ((GWindow*)pSelf)->pPanel;
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel, &grPanel );
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( GWGetVmt( GPanel_VMT, pPanel)->GetEnableStatus( pPanel ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

				if( GWGetVmt( GPanel_VMT, pPanel)->PrePress( pPanel, ulStatus, gptChild, &lReturnValue ) == TRUE ){
					GWGetVmt( GPanel_VMT, pPanel)->RButtonPress( pPanel, ulStatus, gptChild );
				}

				((GWindow*)pSelf)->pOnRBPPanel = pPanel;
				return TRUE;
			}
		}
		if( GWGetVmt( GPanel_VMT, pPanel)->GetConsumableStatus( pPanel ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けしているGPanelオブジェクト描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	GWindowオブジェクトに関連付けしているGPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_DrawPanel( void *pSelf, GWDC *pDC )
{
	GPanel *pPanel = NULL;
	GRect grBounds;
	GPoint gptPoint;	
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

	pPanel = ((GWindow*)pSelf)->pPanel;
	if( NULL == pPanel ){
		return;
	}
	/* if( GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatus( pSelf ) == TRUE ){ */
	/* 	GWGetVmt( GPanel_VMT, pPanel )->SetDrawForceStatus( pPanel, TRUE ); */
	/* } */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetLayerStatus( GWGetScreen() ) == TRUE ){
		if( GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == TRUE ){
			GWGetVmt( GPanel_VMT, pPanel )->SetDrawForceStatusLayer( pPanel, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ), TRUE );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GWGetVmt( GWindow_VMT, pSelf)->GetDrawForceStatus( pSelf ) == TRUE ){
			GWGetVmt( GPanel_VMT, pPanel )->SetDrawForceStatus( pPanel, TRUE );
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	if( pPanel != NULL &&  GWGetVmt( GPanel_VMT, pPanel)->GetVisibleStatus( pPanel ) == TRUE ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel,&grBounds );
		/* オブジェクトの左上を原点とする */
		GPTSetPoint( &gptPoint, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );
		GDOffsetLocalOrigin( hDraw, &gptPoint );

		GWGetVmt( GPanel_VMT, pPanel )->Paint( pPanel, pDC );

		/* オブジェクトの左上を原点とする */
		GPTSetPoint( &gptPoint, GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );
		GDOffsetLocalOrigin( hDraw, &gptPoint );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						管理するパネルに対しフォーカスを当てる処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetFocus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GWindow*)pSelf)->pPanel != NULL )
		GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), (GBaseWindow*)((GWindow*)pSelf)->pPanel );

	GWGetVmt( GWindow_VMT, pSelf)->SetFocusStatus( pSelf, TRUE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ構成要素位置取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GRect *pEdge;		:立体枠領域格納変数へのポインタ
 *						(o)GRect *pTitleBar;	:タイトルバー領域格納変数へのポインタ
 *						(o)GRect *pCloseButton;:終了ボタン領域格納変数へのポインタ
 *						(o)GRect *pPanel;		:パネル領域格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウを構成する要素の位置を取得する。
 *						ウィンドウ構成要素は、
 *							立体枠(pEdgeに格納)
 *							タイトルバー(pTitleBarに格納)
 *							終了ボタン(pCloseButtonに格納)
 *							パネル(pPanelに格納)
 *						である。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pEdgeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pTitleBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCloseButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_GetPartRect( void *pSelf, GRect *pEdge, GRect *pTitleBar, GRect *pCloseButton, GRect *pPanel )
{
	short nTitleBarHeight;
	GRect grClient;
	GSimpleFont gsfFont;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pEdge == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pTitleBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCloseButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPanel == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	if( GWGetVmt( GWindow_VMT, pSelf)->GetEdgeStatus( pSelf ) == TRUE ){
		*pEdge = grClient;
		GRResizeRect( &grClient, -GWINDOW_EDGE_SIZE, -GWINDOW_EDGE_SIZE );
	}

	if( GWGetVmt( GWindow_VMT, pSelf)->GetTitleBarStatus( pSelf ) == TRUE ){
		*pTitleBar = grClient;
		gsfFont = *GRCLoadFont( GWGetVmt( GScreen_VMT, GWGetScreen())->GetSystemFontID( GWGetScreen() ) );
		nTitleBarHeight = GWINDOW_CLOSEBUTTON_HEIGHT;

		if( gsfFont.ucSize > GWINDOW_CLOSEBUTTON_HEIGHT ){
			nTitleBarHeight = (short)(gsfFont.ucSize + 4);
		}

		pTitleBar->nYmax = (short)min( pTitleBar->nYmin + nTitleBarHeight - 1, grClient.nYmax );
		grClient.nYmin = (short)min( grClient.nYmin + nTitleBarHeight, grClient.nYmax );

		if( GWGetVmt( GWindow_VMT, pSelf)->GetCloseButtonStatus( pSelf ) == TRUE ){
			*pCloseButton = *pTitleBar;
			pCloseButton->nXmax = (short)max( pTitleBar->nXmax - 2, pTitleBar->nXmin );
			pCloseButton->nXmin = (short)max( pCloseButton->nXmax - GWINDOW_CLOSEBUTTON_WIDTH, pTitleBar->nXmin );
			pCloseButton->nYmin = (short)min( pTitleBar->nYmin + (nTitleBarHeight/2 - GWINDOW_CLOSEBUTTON_HEIGHT/2), pTitleBar->nYmax );
			pCloseButton->nYmax =  (short)min( pCloseButton->nYmin + GWINDOW_CLOSEBUTTON_HEIGHT, pTitleBar->nYmax );
		}
	}

	*pPanel = grClient;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	タイトルバー有無の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:タイトルバー有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウのタイトルバー有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetTitleBarStatus( void *pSelf, short fStatus )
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
	if( GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_TITLEBAR) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->SetStyleStatus( pSelf, GWINDOW_STYLE_TITLEBAR, fStatus );
	GWGetVmt( GWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	タイトルバー有無の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	タイトルバーの有無状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_GetTitleBarStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_TITLEBAR );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クローズボタン有無の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:クローズボタン有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウのクローズボタン有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetCloseButtonStatus( void *pSelf, short fStatus )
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
	if( GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_CLOSEBUTTON) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->SetStyleStatus( pSelf, GWINDOW_STYLE_CLOSEBUTTON, fStatus );
	GWGetVmt( GWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クローズボタン有無の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	クローズボタンの有無状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_GetCloseButtonStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_CLOSEBUTTON );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ウィンドウ枠有無の状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:ウィンドウ枠有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウ枠有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetEdgeStatus( void *pSelf, short fStatus )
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
	if( GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_EDGE) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->SetStyleStatus( pSelf, GWINDOW_STYLE_EDGE, fStatus );
	GWGetVmt( GWindow_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	ウィンドウ枠有無の状態取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	ウィンドウ枠の有無状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_GetEdgeStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_EDGE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GCBaseWindow *pDeleteChild:	;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_DeleteChild( void *pSelf, GBaseWindow *pDeleteChild )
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
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GWindow*)pSelf)->pPanel != NULL && ((GWindow*)pSelf)->pPanel == (GPanel*)pDeleteChild ){
		GWGetVmt( GWindow_VMT, pSelf)->Close( pSelf );
	}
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
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* フォーカスを持っていた場合、フォーカスを消滅させる */
	if( ((GWindow*)pSelf)->pPanel != NULL ){
		GWGetVmt( GPanel_VMT, ((GWindow*)pSelf)->pPanel )->Delete( ((GWindow*)pSelf)->pPanel );
/* 		free(((GWindow*)pSelf)->pPanel); */
		GMMemoryFree( ((GBaseWindow*)((GWindow*)pSelf)->pPanel)->ucMemorySpaceType, ((GBaseWindow*)((GWindow*)pSelf)->pPanel)->ucMemorySpacePlane, ((GWindow*)pSelf)->pPanel );
		((GWindow*)pSelf)->pPanel = NULL;
	}

	GWGetGBaseWindowVMT()->Delete( (GBaseWindow*)pSelf );

	GWGetVmt( GScreen_VMT, GWGetScreen() )->SetWindowPlane( GWGetScreen(), ((GBaseWindow*)pSelf)->ucMemorySpacePlane, 0 );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルの状態設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short fStatus;	:ウィンドウのモーダル状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	モーダルウィンドウの状態を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetModalStatus( void *pSelf, short fStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf)->SetStyleStatus( pSelf, GWINDOW_STYLE_MODAL, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの状態取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	モーダルウィンドウの状態を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_GetModalStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GWGetVmt( GWindow_VMT, pSelf)->GetStyleStatus( pSelf, GWINDOW_STYLE_MODAL);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの開始処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに対しモーダル開始を通知する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_BeginModal(  void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf )->SetModalStatus( pSelf, TRUE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの終了処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short nRetValue;	:モーダルウィンドウ終了時の戻り値
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに対しモーダル終了を通知する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_EndModal(  void *pSelf, short nRetValue )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GWindow*)pSelf)->nRetValue = nRetValue;
	GWGetVmt( GWindow_VMT, pSelf )->SetModalStatus( pSelf, FALSE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの戻り値取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	モーダルウィンドウの戻り値
 *
 *	<description>	:	モーダルウィンドウ終了時に返す戻り値を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWindow_GetRetValue( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GWindow*)pSelf)->nRetValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画状態クリア
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの描画状態をクリアする。
 */
void GWindow_ClearDrawStatus( void *pSelf )
{
	GPanel *pPanel;

	GWGetGBaseWindowVMT()->ClearDrawStatus( pSelf );
	if( (pPanel = GWGetVmt( GWindow_VMT, pSelf )->GetPanel( pSelf )) != NULL ){
		GWGetVmt( GWindow_VMT, pPanel )->ClearDrawStatus( pPanel );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)short fStatus;		:フォーカスあり/なしの状態
 *													FALSE:	フォーカスなし
 *													TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWindow_SetFocusStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GBaseWindow_VMT, pSelf )->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GWindow_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );

	if( GWGetVmt( GWindow_VMT, pSelf )->GetTitleBarStatus( pSelf ) == TRUE ){
		GRect grEdge, grTitleBar, grCloseButton, grPanel;
		GWGetVmt( GWindow_VMT, pSelf )->GetPartRect( pSelf, &grEdge, &grTitleBar, &grCloseButton, &grPanel );
		/* 再描画領域登録(背景再描画あり) */
		GWGetVmt( GWindow_VMT, pSelf )->AddRefreshRect( pSelf, &grTitleBar, GW_REFRESH_BGERASE );
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト表示後処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示処理後に呼び出される関数。
 *						初回表示後の呼び出しか確認し、初回表示時には
 *						OnActiveを呼出す。
 */
void GWindow_Active( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWGetGBaseWindowVMT()->Active( pSelf );

	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->Active( ((GWindow*)pSelf)->pPanel );
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 */
void GWindow_PreDelete( void *pSelf )
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PreDelete( ((GWindow*)pSelf)->pPanel );
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPreKeyPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *						(o)long * pReturnValue;		:KeyPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GWindow_PreKeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue)
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PreKeyPress( ((GWindow*)pSelf)->pPanel, usKeyCode, ulStatus, pReturnValue );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPreKeyRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェク
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GWindow_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PreKeyRelease( ((GWindow*)pSelf)->pPanel, usKeyCode, ulStatus );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GWindow_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PrePress( ((GWindow*)pSelf)->pPanel, ulStatus, gptPoint, pReturnValue );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GWindow_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint)
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PreRelease( ((GWindow*)pSelf)->pPanel, ulStatus, gptPoint );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPaint処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェク
 *						(i)GWDC *pDC;				:描画デバイスコンテキスト
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのPaint処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GWindow_PrePaint( void *pSelf, GWDC *pDC )
{
	if( ((GWindow*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GWindow*)pSelf)->pPanel )->PrePaint( ((GWindow*)pSelf)->pPanel, pDC );
	}
	return TRUE;
}

/* GUIデータベース対応 >> */
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルの更新通知のコールバックを呼び出す
 */
void GWindow_OnUpdateDB( void* pSelf, void* pParam )
{
	void* pPanel = GWGetVmt( GWindow_VMT, pSelf )->GetPanel( pSelf );
	GWGetVmt( GPanel_VMT, pPanel )->OnUpdateDB( pPanel, pParam );
}
/* GUIデータベース対応 << */

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)void *pSelf;			:ウィンドウオブジェクトへのポインタ
 *						(i)short nActive;		:使用する座標値番号(0～255)
 *
 *	<return>		:	TRUE :正常終了
 *						FALSE:異常終了(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	2005.11.30	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GWindow_SetActiveCoordinate(void *pSelf, short nActive)
{
	GWindow *		pWindow = (GWindow *)pSelf;
	GPanel *		pPanel;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
	if(nActive < 0 || nActive > MAX_NUM_COORDINATE) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* ウィンドウの座標値を変更する		*/
	GWGetGBaseWindowVMT()->SetActiveCoordinate((GBaseWindow *)pWindow, nActive);

	/* パネルの座標値を変更する			*/
	pPanel = pWindow->pPanel;
	GWGetVmt(GPanel_VMT, pPanel)->SetActiveCoordinate(pPanel, nActive);

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
