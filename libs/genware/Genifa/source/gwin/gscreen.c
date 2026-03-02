#include <stdlib.h>
#include <string.h>
#include <gscreen.h>
#include <gutility.h>

/* #define __EVENT_DEBUG__ */

#ifdef __EVENT_DEBUG__
#define MAX_BUF_SIZE 500
static short nWrite = 0;
GEventMessage asgmsg[MAX_BUF_SIZE];
GEventMessage aegmsg[MAX_BUF_SIZE];
#endif /* __EVENT_DEBUG__ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#define _MULTI_DIRTY_RECT_
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

extern short GRCGetLocaleChangeStatus(void);

/*
 *	<summary>		:	GScreen用関数テーブル
 *
 *	<description>	:	GScreenおよびその親クラスで定義している関数
 *						テーブル構造体である。GScreenおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GScreen_VMT vmt=
{
	/* GBaseWindow	>> */
	GScreen_MessageProcedure,
	GScreen_CallBackMessageProcedure,
	GScreen_GetType,
	GScreen_GetID,
	GScreen_GetXPosition,
	GScreen_GetYPosition,
	GScreen_GetPosition,
	GScreen_GetWidth,
	GScreen_GetHeight,
	GScreen_GetSize,
	GScreen_SetBounds,
	GScreen_GetBounds,
	GScreen_CalcClientRect,
	GScreen_GetClientRect,
	GScreen_ClientToScreen,
	GScreen_GetStyle,
	GScreen_SetVisibleStatus,
	GScreen_GetVisibleStatus,
	GScreen_SetEnableStatus,
	GScreen_GetEnableStatus,
	GScreen_SetConsumableStatus,
	GScreen_GetConsumableStatus,
	GScreen_SetCaptionStatus,
	GScreen_GetCaptionStatus,
	GScreen_SetFocusStatus,
	GScreen_GetFocusStatus,
	GScreen_SetStyleStatus,
	GScreen_GetStyleStatus,
	GScreen_SetParent,
	GScreen_GetParent,
	GScreen_SetFocusInformation,
	GScreen_GetFocusInformation,
	GScreen_Create,
	GScreen_Delete,
	GScreen_ImportProperty,
	GScreen_ExportProperty,
	GScreen_Paint,
	GScreen_OnDraw,
	GScreen_OnNcDraw,
	GScreen_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GScreen_MouseMove,
	GScreen_OnMouseMove,
	GScreen_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GScreen_LButtonPress,
	GScreen_OnLButtonPress,
	GScreen_OnNcLButtonPress,
	GScreen_LButtonRelease,
	GScreen_OnLButtonRelease,
	GScreen_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GScreen_RButtonPress,
	GScreen_OnRButtonPress,
	GScreen_OnNcRButtonPress,
	GScreen_RButtonRelease,
	GScreen_OnRButtonRelease,
	GScreen_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GScreen_KeyPress,
	GScreen_KeyRelease,
	GScreen_SetFocus,
	GScreen_KillFocus,
	GScreen_Timer,
	GScreen_User,
	GScreen_Char,
	GScreen_Close,
	GScreen_DeleteChild,
	GScreen_SetMemorySpace,
	GScreen_GetMemorySpace,
	GScreen_SetDrawForceStatus,
	GScreen_GetDrawForceStatus,
	GScreen_SetRedrawStatus,
	GScreen_GetRedrawStatus,
	GScreen_ClearDrawStatus,
	GScreen_AddDirtyRect,
	GScreen_SetPrevTimerObject,
	GScreen_GetPrevTimerObject,
	GScreen_SetNextTimerObject,
	GScreen_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GScreen_AddDirtyRectLayer,
	GScreen_SetDrawForceStatusLayer,
	GScreen_GetDrawForceStatusLayer,
	GScreen_SetRedrawStatusLayer,
	GScreen_GetRedrawStatusLayer,
	GScreen_SetLayerID,
	GScreen_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GScreen_HoldImageData,
	GScreen_GetImageData,
	GScreen_CleanImageData,
	GScreen_Active,
	GScreen_OnActive,
	GScreen_SetActiveStatus,
	GScreen_GetActiveStatus,

	GScreen_OnCreate,
	GScreen_PreDelete,
	GScreen_PreKeyPress,
	GScreen_PreKeyRelease,
	GScreen_OnUser,
	GScreen_PrePress,
	GScreen_PreRelease,
	GScreen_PrePaint,
	GScreen_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GScreen_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GScreen_OnUpdateDB,	/* GUIデータベース対応 */
	GScreen_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GScreen_CreateInstance,
	GScreen_ShowPanel,
	GScreen_CreateGWindow,
	GScreen_DispatchMessage,
	GScreen_AttachPanel,
	GScreen_GetPanel,
#ifndef _DISABLE_POINTING_DEVICE_
	GScreen_LButtonPressPanel,
#ifdef _ENABLE_RBUTTON_
	GScreen_RButtonPressPanel,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GScreen_DrawPanel,
	GScreen_DrawBackGround,
	GScreen_ChangeFocus,
	GScreen_GetFocus,
	GScreen_DrawFrame,
#ifndef _DISABLE_POINTING_DEVICE_
	GScreen_LButtonPressFrame,
#ifdef _ENABLE_RBUTTON_
	GScreen_RButtonPressFrame,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GScreen_AddWindow,
	GScreen_GetFrame,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GScreen_MouseMoveFrame,
	GScreen_MouseMovePanel,
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	GScreen_SetBackGroundDesign,
	GScreen_GetBackGroundDesign,
	GScreen_SetSystemFontID,
	GScreen_GetSystemFontID,
	GScreen_SetSystemBorderID,
	GScreen_GetSystemBorderID,
	GScreen_SetSystemForeColor,
	GScreen_GetSystemForeColor,
	GScreen_SetSystemBackColor,
	GScreen_GetSystemBackColor,
	GScreen_SetSystemActiveColor,
	GScreen_GetSystemActiveColor,
	GScreen_SetSystemInactiveColor,
	GScreen_GetSystemInactiveColor,
	GScreen_GetWDC,
	GScreen_ModalGWindow,
	GScreen_SetPanelPlane,
	GScreen_GetPanelPlane,
	GScreen_SetWindowPlane,
	GScreen_GetWindowPlane,
	GScreen_SetSystemStatus,
	GScreen_GetSystemStatus,
	GScreen_SetExitStatus,
	GScreen_GetExitStatus,
	GScreen_LoadGWindow,
	GScreen_DoModal,
	GScreen_OnDrawWindow,
	GScreen_SetPaletteStatus,
	GScreen_GetPaletteStatus,
	GScreen_SetSystemPaletteID,
	GScreen_GetSystemPaletteID,
	GScreen_SetPaletteColors,
	GScreen_GetPaletteColors,
	GScreen_SetSystemPalette,
	GScreen_AddTimerObject,
	GScreen_RemoveTimerObject,
	GScreen_SetEventSearchStatus,
	GScreen_GetEventSearchStatus,
#ifndef	_DISABLE_GLAYER_
	GScreen_SetLayerStatus,
	GScreen_GetLayerStatus,
#endif/*_DISABLE_GLAYER_*/
	GScreen_CheckTransparentWindow,
	GScreen_AddBaseTimerControl,
	GScreen_RemoveBaseTimerControl,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GScreen_GetActiveCoordinate,
	GScreen_GetNumCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	GScreen_SetBaseOutput,
	GScreen_SetUniqueOutput,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	GScreen_OnRequestUpdataDB,
	GScreen_GetBaseTimerInterval,
	GScreen_SetReleaseType,
	GScreen_GetReleaseType,
	GScreen_SetLButtonPressObject,
	GScreen_GetLButtonPressObject,
	GScreen_SetPrevLButtonPressObject,
	GScreen_GetPrevLButtonPressObject,
	GScreen_GetKeyPressObject,
	GScreen_ChangeKeyPressObject,
	GScreen_GetDBChgMgr,
	GScreen_SetCursorType,
	GScreen_GetCursorType

};

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	GScreen関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GScreenオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GScreen_VMT *GWGetGScreenVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GScreenオブジェクトのメモリを確保し、初期化を実施する。
 */
GScreen* GWNewGScreen( void )	/*  ILC 引数がない場合の宣言修正 */
{
	GScreen *pNewObject;

/* 	pNewObject = (GScreen*)malloc(sizeof(GScreen)); */
	pNewObject = (GScreen*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GScreen));
	if( pNewObject == NULL )
		return NULL;

	memset( pNewObject, 0, sizeof(GScreen) );
	GWInitGScreen( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GScreen* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GScreenオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *						2006.10.04	Ver.1.64.000	原
 *						  - SetMemorySpaceを使用してGScreenが使用するヒープ
 *							メモリスペースを指定した
 *
 */
short GWInitGScreen( GScreen* pSelf )
{
	/* フレームの初期化 */
	static const GFrameProperty gfFrame=
{
	{
		{
			GFRAME,
			1,
#if		(_USE_MULTI_COORDINATE_ == 0)
			0,
			0,
			0,
			0,
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
			NULL,
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
			7,
			NULL,
#ifndef	_DISABLE_GLAYER_
			0
#endif/*_DISABLE_GLAYER_*/
		},
		{
			{
				NO_DRAW,
				NO_DRAW_COLOR,
				NO_DRAW_COLOR
			},
			0
		}
	}
};

#ifdef	_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	int i;
#endif/*_DISABLE_GLAYER_*/
#endif/*_MULTI_DIRTY_RECT_*/

#ifdef	CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif/*CHECK_PARAMETER*/

	GWInitGBaseWindow( (GBaseWindow*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	((GBaseWindow*)pSelf)->usType = GSCREEN;
	pSelf->pPanel = NULL;
#ifndef _DISABLE_POINTING_DEVICE_
	pSelf->pOnLBPPanel = NULL;
#ifdef _ENABLE_RBUTTON_
	pSelf->pOnRBPPanel = NULL;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	pSelf->fRefresh = FALSE;
	pSelf->pDC = NULL;
	pSelf->pFocus = NULL;
	pSelf->pModal = NULL;
#ifndef	_DISABLE_GLAYER_
	memset( pSelf->fRefreshLayer,0,sizeof(char)*16);
#endif/*_DISABLE_GLAYER_*/

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* コントロール座標動的切換用属性	*/
	pSelf->nNumCoordinate	 = 0;			/* 座標値数							*/
	pSelf->nActiveCoordinate = 0;			/* 現在アクティブな座標値(0～255)	*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* 複数画面用属性					*/
	pSelf->nBaseOutput	  = 0;				/* 独自出力しない場合に基本とする出力先	*/
	pSelf->usUniqueOutput = 0x0001;			/* 出力先毎の独自表示有無				*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	((GScreen*)pSelf)->usSystemFontID		 = 0;
/* 色環境 2007/06/14 >> */
	memset( ((GScreen*)pSelf)->usSystemBorderID, 0, sizeof(unsigned short)*MAX_LAYER_NUM );
	memset( ((GScreen*)pSelf)->gcSystemForeColor, 0, sizeof(GColor)*MAX_LAYER_NUM );
	memset( ((GScreen*)pSelf)->gcSystemBackColor, 0, sizeof(GColor)*MAX_LAYER_NUM );
	memset( ((GScreen*)pSelf)->gcSystemActiveColor, 0, sizeof(GColor)*MAX_LAYER_NUM );
	memset( ((GScreen*)pSelf)->gcSystemInactiveColor, 0, sizeof(GColor)*MAX_LAYER_NUM );
/* 色環境 2007/06/14 << */

	memset( &pSelf->gdBackGroundDesign, 0, sizeof(GDesign) );

	memset( &pSelf->aucPanelPlane, 0, sizeof(unsigned char)*GMEM_SPACE_GWIN_PANEL_PLANE_NUM );
	memset( &pSelf->aucWindowPlane, 0, sizeof(unsigned char)*GMEM_SPACE_GWIN_WINDOW_PLANE_NUM );

	pSelf->ulSystemStatus	 = 0;
	pSelf->usPaletteColors	 = 0;
	pSelf->usSystemPaletteID = 0;

	GWGetVmt( GScreen_VMT, pSelf )->SetEventSearchStatus( pSelf, GSCREEN_EVENT_SEARCH_ACTIVE );

	pSelf->pTimerObject = NULL;

#ifdef	_MULTI_DIRTY_RECT_
	GDRClearDirtyRect( &pSelf->gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for( i = 0;i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &pSelf->gdrRefreshLayer[i] );
	}
#endif/*_DISABLE_GLAYER_*/
#endif/*_MULTI_DIRTY_RECT_*/
	((GScreen*)pSelf)->pKeyPress = NULL;

	/* GScreenで使用するヒープメモリスペースを設定する	*/
	GWGetVmt(GScreen_VMT, pSelf)->SetMemorySpace(pSelf, GMEM_SPACE_GWIN, 0);

	GWInitGFrame( &pSelf->gfFrame );
	GWGetVmt( GFrame_VMT, &pSelf->gfFrame )->ImportProperty( &pSelf->gfFrame, (GBaseWindowProperty*)&gfFrame );
	GWGetVmt( GFrame_VMT, &pSelf->gfFrame )->Create( &pSelf->gfFrame, (GBaseWindow*)pSelf );

	pSelf->nBaseTimerControl = 0;
	((GScreen*)pSelf)->nBaseTimerStatus = FALSE;

	((GScreen*)pSelf)->ucCursorType = GSCREEN_CURSOR_TYPE_V2;

	/* GUIデータベース対応 */
	((GScreen*)pSelf)->pDBChgMgr = NULL;

	((GScreen*)pSelf)->ucReleaseType = GSCREEN_RELEASE_TYPE_NORMAL;
	((GScreen*)pSelf)->pLBPChild = NULL;
	((GScreen*)pSelf)->pPrevLBPChild = NULL;


	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)GScreen* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						スクリーンではGM_SHOWPANELに対応している。
 *						
 */
GClassMP( GScreen )
	GDef_GM_SHOWPANEL( GScreen )
#if		(_USE_MULTI_COORDINATE_ != 0)
		case GM_SETACTIVECOORDINATE:
			GWGetVmt(GScreen_VMT, pSelf)->SetActiveCoordinate(pSelf, (short)lLParam);
			break;
#endif
/* GUIデータベース対応 */
	GDefMsg( GScreen, GM_DB_REQUEST_UPDATE, OnRequestUpdataDB )
	
/* イベントサーチ機能対応 ILC >> */
/* GInheritMP( GBaseWindow ) */
		default:
			{
				int nRet;
				GBaseWindow *pChild;
				GFrame *pFrame;
				GPanel *pPanel;
				GBaseWindowList *pWindowList;
				void *pvItem;

				/*  親オブジェクトの処理を実施 */
				nRet = GWGetGBaseWindowVMT()->MessageProcedure( pSelf, usMessage, lLParam, lUParam );
				if( nRet != -1 ){
					/*  戻り値が-1でない場合は処理を実行済みのためリターン */
					return nRet;
				}


				/*  オブジェクトの取得 */
				pFrame = GWGetVmt( GScreen_VMT, pSelf)->GetFrame( pSelf );
				pPanel = GWGetVmt( GScreen_VMT, pSelf)->GetPanel( pSelf );
				pWindowList = GWGetVmt( GFrame_VMT, pFrame)->GetChildList( pFrame );

				/* ウィンドウリストの検索位置を初期化 */
				if( ( pvItem = FindLastItemGBaseWindowList( pWindowList ) ) == NULL ){
					break;
				}

				/* ウィンドウリストの検索処理(再前面->再背面)*/
				while( (pvItem = FindPrevItemGBaseWindowList( pWindowList, pvItem, &pChild )) != NULL ){
					/* アクティブなオブジェクトにだけイベントを送信するか確認 */
					if( (GWGetVmt( GScreen_VMT, pSelf)->GetEventSearchStatus( pSelf ) == GSCREEN_EVENT_SEARCH_ALL) ||
						((GWGetVmt( GScreen_VMT, pSelf)->GetEventSearchStatus( pSelf ) == GSCREEN_EVENT_SEARCH_ACTIVE) && 
											( GWGetVmt( GBaseWindow_VMT, pChild)->GetFocusStatus( pChild ) == TRUE )) ){
						/* ウィンドウのイベントサーチ */
						nRet = GWGetVmt( GBaseWindow_VMT, pChild)->MessageProcedure( pChild, usMessage, lLParam, lUParam );
						if( nRet != -1 ){
							/*  戻り値が-1でない場合は処理を実行済みのためリターン */
							return nRet;
						}
					}
				}

				/* パネルのイベントサーチ */
				if( pPanel ){
					if( (GWGetVmt( GScreen_VMT, pSelf)->GetEventSearchStatus(pSelf) == GSCREEN_EVENT_SEARCH_ALL) ||
						((GWGetVmt( GScreen_VMT, pSelf)->GetEventSearchStatus(pSelf) == GSCREEN_EVENT_SEARCH_ACTIVE) && 
											( GWGetVmt( GPanel_VMT, pPanel)->GetFocusStatus( pPanel ) == TRUE )) ){
						nRet = GWGetVmt( GPanel_VMT, pPanel)->MessageProcedure( pPanel, usMessage, lLParam, lUParam ); 
						if( nRet != -1 ){
							/*  戻り値が-1でない場合は処理を実行済みのためリターン */
							return nRet;
						}
					}
				}
			}
			break;
	}
	return -1;
}
/* イベントサーチ機能 ILC << */

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)GScreen* pSelf;	オブジェクト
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
 *						スクリーンでは無処理である。
 */
GClassCBMP( GScreen )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	インスタンス生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usType;				:オブジェクトの種類
 *						(i)const GBaseWindowProperty *pImport;	:オブジェクトのプロパティ
 *						(i)GCBaseWindow *pParent;				:親オブジェクト
 *
 *	<return>		:	NULL:生成失敗
 *						NULL以外:生成したオブジェクト
 *
 *	<description>	:	プロジェクト内で登録されているクラスのインスタンス生成
 *						を行う。
 */
GClassCreateInstance( GScreen )
GEndClassCreateInstance()

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	パネル入れ替え処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)long lPage;	:表示する画面番号
 *
 *	<return>		:	FALSE:表示失敗
 *						TRUE:表示成功
 *
 *	<description>	:	スクリーン上に表示するパネルを切り替える。
 */
GClassShowPanel( GScreen )
GEndClassShowPanel()

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	ウィンドウ生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)long lPage;		:表示するウィンドウ番号
 *
 *	<return>		:	FALSE:生成失敗
 *						TRUE:生成成功
 *
 *	<description>	:	スクリーン上に表示するウィンドウを生成する
 */
GClassCreateGWindow( GScreen )
GEndClassCreateGWindow()

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	モーダルウィンドウ生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)long lPage;		:表示するモーダルウィンドウ番号
 *
 *	<return>		:	FALSE:生成失敗
 *						TRUE:生成成功
 *
 *	<description>	:	スクリーン上に表示するウィンドウを生成する
 */
GClassModalGWindow( GScreen )
GEndClassModalGWindow()

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	モーダルウィンドウ生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)long lPage;		:表示するモーダルウィンドウ番号
 *
 *	<return>		:	NULL:生成失敗
 *						NULL以外:オブジェクトへのポインタ
 *
 *	<description>	:	モーダルとしてスクリーン上に表示するウィンドウを生成し、
 *						オブジェクトを取得する
 */
GClassLoadGWindow( GScreen )
GEndClassLoadGWindow()

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGScreenオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GScreen_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport )
{
	GRect grFrame;
	GScreenProperty *pProperty;
/* 色環境 2007/06/14 >> */
	unsigned short i = 0;
/* 色環境 2007/06/14 << */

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

	/* GScreenPropertyにキャスト */
	pProperty = (GScreenProperty*)pImport;

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 座標値数はGBaseWindow_ImportProperty内で必要なので事前に設定する	*/
	/* ことが必須														*/
	((GScreen*)pSelf)->nNumCoordinate	 = pProperty->nNumCoordinate;
										/* 座標値数							*/
	((GScreen*)pSelf)->nActiveCoordinate = 0;
										/* 現在アクティブな座標値(0～255)	*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GWGetGBaseWindowVMT()->ImportProperty( (GBaseWindow*)pSelf, pImport ) == FALSE )
		return FALSE;

	((GScreen*)pSelf)->gdBackGroundDesign = pProperty->gdBackGroundDesign;

	((GScreen*)pSelf)->usSystemFontID = pProperty->usSystemFontID;
/* 色環境 2007/06/14 >> */
	((GScreen*)pSelf)->usSystemBorderID[0] = pProperty->usSystemBorderID;
	((GScreen*)pSelf)->gcSystemForeColor[0] = pProperty->gcSystemForeColor;
	((GScreen*)pSelf)->gcSystemBackColor[0] = pProperty->gcSystemBackColor;
	((GScreen*)pSelf)->gcSystemActiveColor[0] = pProperty->gcSystemActiveColor;
	((GScreen*)pSelf)->gcSystemInactiveColor[0] = pProperty->gcSystemInactiveColor;
/* 色環境 2007/06/14 << */

	((GScreen*)pSelf)->ucCursorType = pProperty->ucCursorType;	

	((GScreen*)pSelf)->usSystemPaletteID = pProperty->usSystemPaletteID;
	((GScreen*)pSelf)->usPaletteColors = pProperty->usPaletteColors;
#ifndef	_DISABLE_GLAYER_
	((GScreen*)pSelf)->usMaxLayer =  pProperty->usMaxLayer;
/* 色環境 2007/06/14 >> */
	for( i = 1; i <= ((GScreen*)pSelf)->usMaxLayer; i++ ){
		GLayer *pLayer = GRCLoadLayer( ((GBaseWindow*)pSelf)->usID, i );
		((GScreen*)pSelf)->usSystemBorderID[i] = pLayer->usSystemBorderID;
		((GScreen*)pSelf)->gcSystemForeColor[i] = pLayer->gcSystemForeColor;
		((GScreen*)pSelf)->gcSystemBackColor[i] = pLayer->gcSystemBackColor;
		((GScreen*)pSelf)->gcSystemActiveColor[i] = pLayer->gcSystemActiveColor;
		((GScreen*)pSelf)->gcSystemInactiveColor[i] = pLayer->gcSystemInactiveColor;
	}
/* 色環境 2007/06/14 << */
#endif /* _DISABLE_GLAYER_ */

	/*  Frameの大きさ設定 */
	GRSetRect( &grFrame, 0, 0, (short)(((GBaseWindow*)pSelf)->nWidth - 1), (short)(((GBaseWindow*)pSelf)->nHeight - 1) );
	GWGetVmt( GFrame_VMT, &((GScreen*)pSelf)->gfFrame)->SetBounds( &((GScreen*)pSelf)->gfFrame, &grFrame );

	((GScreen*)pSelf)->ulBaseTimerInterval = pProperty->ulBaseTimerInterval;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GScreenオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_ExportProperty( void *pSelf, GBaseWindowProperty *pExport )
{
	GScreenProperty *pProperty;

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
	GWGetGBaseWindowVMT()->ExportProperty( (GBaseWindow*)pSelf, pExport );

	pProperty = (GScreenProperty*)pExport;

	pProperty->gdBackGroundDesign = ((GScreen*)pSelf)->gdBackGroundDesign;
	pProperty->usSystemFontID = ((GScreen*)pSelf)->usSystemFontID;

	pProperty->ucCursorType = ((GScreen*)pSelf)->ucCursorType;
	
/* 色環境 2007/06/14 >> */
	pProperty->usSystemBorderID = ((GScreen*)pSelf)->usSystemBorderID[0];
	pProperty->gcSystemForeColor = ((GScreen*)pSelf)->gcSystemForeColor[0];
	pProperty->gcSystemBackColor = ((GScreen*)pSelf)->gcSystemBackColor[0];
	pProperty->gcSystemActiveColor = ((GScreen*)pSelf)->gcSystemActiveColor[0];
	pProperty->gcSystemInactiveColor = ((GScreen*)pSelf)->gcSystemInactiveColor[0];
/* 色環境 2007/06/14 << */

	pProperty->usSystemPaletteID = ((GScreen*)pSelf)->usSystemPaletteID;
	pProperty->usPaletteColors = ((GScreen*)pSelf)->usPaletteColors;
#ifndef	_DISABLE_GLAYER_
	pProperty->usMaxLayer = ((GScreen*)pSelf)->usMaxLayer;
#endif /* _DISABLE_GLAYER_ */

	pProperty->ulBaseTimerInterval = ((GScreen*)pSelf)->ulBaseTimerInterval;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
 *						GScreenオブジェクトの生成処理では、描画ハンドルと
 *						描画コンテキストを生成する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GScreen_Create( void *pSelf, GBaseWindow *pParent )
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

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GWGetGBaseWindowVMT()->Create((GBaseWindow*)pSelf, pParent ) == FALSE )
		return FALSE;

	/* 描画ハンドル生成 */
	((GScreen*)pSelf)->hDraw = GDOpenDrawHandle(GWGetVmt(GScreen_VMT, pSelf)->GetID(pSelf),	/*  スクリーンID */
												0,											/*  VRAMタイプ */
												NULL);										/*  パラメータ */
	if( ((GScreen*)pSelf)->hDraw == NULL ){
		return FALSE;
	}

	/* 描画コンテキスト取得 */
	((GScreen*)pSelf)->pDC = GWNewGWDC( ((GScreen*)pSelf)->hDraw );
	if( ((GScreen*)pSelf)->pDC == NULL ){
		return FALSE;
	}

	GWGetVmt( GScreen_VMT, pSelf )->SetSystemPalette( pSelf );

	if( GWGetVmt( GScreen_VMT, pSelf)->GetPaletteStatus( pSelf ) == TRUE )
	{
		GDSetColorMode( ((GScreen*)pSelf)->hDraw, GCOLOR_INDEX_COLOR_MODE);

	}else{

		GDSetColorMode( ((GScreen*)pSelf)->hDraw, GCOLOR_DIRECT_COLOR_MODE);

	}

#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetMaxLayer( ((GScreen*)pSelf)->pDC, ((GScreen*)pSelf)->usMaxLayer );
		GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->InitLayer( ((GScreen*)pSelf)->pDC );
	}
#endif /* _DISABLE_GLAYER_ */

	/* GUIデータベース対応 >> */
	((GScreen*)pSelf)->pDBChgMgr = GWNewGDBChgMgr();

	/* GUIデータベースChgMgrに登録 */
#ifdef GMULTITASK
	GWGetVmt( GDBChgMgr_VMT, ((GScreen*)pSelf)->pDBChgMgr )->SetObserver( ((GScreen*)pSelf)->pDBChgMgr, (GBaseWindow*)pSelf, GTGetCurrentTaskID() );
#else	/* GMULTITASK */
	GWGetVmt( GDBChgMgr_VMT, ((GScreen*)pSelf)->pDBChgMgr )->SetObserver( ((GScreen*)pSelf)->pDBChgMgr, (GBaseWindow*)pSelf );
#endif	/* GMULTITASK */
	/* GUIデータベース対応 << */

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
void GScreen_Delete( void *pSelf )
{
	GFrame *pFrame;
	GPanel *pPanel;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/*  フレーム削除 */
	pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf );
	GWGetVmt( GFrame_VMT, pFrame )->Delete( pFrame );

	/*  パネル削除 */
	pPanel = GWGetVmt( GScreen_VMT, pSelf )->GetPanel( pSelf );
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel )->GetMemorySpace( pPanel, &ucType, &ucPlane );
		GWGetVmt( GPanel_VMT, pPanel )->Delete( pPanel );
		GMMemoryFree( ucType, ucPlane, pPanel );
	}

	/*  2004.08.05 mod by ILC GEN2ALL-39 >> */
	if( ((GScreen*)pSelf)->pDC != NULL ){
		GMMemoryFree( GMEM_SPACE_GWIN, 0, ((GScreen*)pSelf)->pDC );
		((GScreen*)pSelf)->pDC = NULL;
	}

	if( ((GScreen*)pSelf)->hDraw != NULL ){
		GDCloseDrawHandle( ((GScreen*)pSelf)->hDraw );
		((GScreen*)pSelf)->hDraw = NULL;
	}
	/*  2004.08.05 mod by ILC GEN2ALL-39 << */


	/* GUIデータベース対応 >> */
	if( ((GScreen*)pSelf)->pDBChgMgr != NULL ){
		GWDeleteGDBChgMgr( ((GScreen*)pSelf)->pDBChgMgr );
		((GScreen*)pSelf)->pDBChgMgr = NULL;
	}
	/* GUIデータベース対応 << */

	GWGetGBaseWindowVMT()->Delete( (GBaseWindow*)pSelf );
}


/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	GCPanelの関連付け
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GCPanel *pNewPanel;	:関連付けするGCPanelクラスへの
 *																	ポインタ
 *
 *	<return>		:	関連付けされていたGPanelオブジェクトへのポインタ
 *
 *	<description>	:	スクリーンに表示するGPanelオブジェクトをスクリーンに
 *						関連付けする。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 *						pNewPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPanel *GScreen_AttachPanel( void *pSelf, GPanel *pNewPanel )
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

	/* パネル関連付け変更 */
	pOldPanel = ((GScreen*)pSelf)->pPanel;
	((GScreen*)pSelf)->pPanel = pNewPanel;

#ifndef _DISABLE_POINTING_DEVICE_
	/* 直前まで関連付けされていたパネルが左マウスプレスオブジェクトか確認する */
	if( ((GScreen*)pSelf)->pOnLBPPanel == pOldPanel ){
		((GScreen*)pSelf)->pOnLBPPanel = NULL;
	}
#ifdef _ENABLE_RBUTTON_
	/* 直前まで関連付けされていたパネルが右マウスプレスオブジェクトか確認する */
	if( ((GScreen*)pSelf)->pOnRBPPanel == pOldPanel ){
		((GScreen*)pSelf)->pOnRBPPanel = NULL;
	}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	/* 直前まで関連付けされていたパネルを返す */
	return pOldPanel;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGPanelオブジェクトの取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	関連付けされたGPanelオブジェクトへのポインタ
 *
 *	<description>	:	スクリーンに関連付けされたGCPanelオブジェクトの
 *						取得を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GPanel *GScreen_GetPanel( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->pPanel;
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
long GScreen_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GBaseWindow *pParent = NULL;
	unsigned char ucType = 0;
	GRect grBounds;
	GRect grScreenBounds;
	GPoint gptChild;
	GPoint gptParent;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	/* マウス移動によるコントロールのOnOff処理 */
	if( ((GScreen*)pSelf)->pLBPChild ){
		pParent = GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pLBPChild)->GetParent( ((GScreen*)pSelf)->pLBPChild );
		GWGetVmt( GPanel_VMT, pParent )->GetReleaseType( pParent, &ucType);
		if( ucType == GSCREEN_RELEASE_TYPE_OUTOFROUND ){

			GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pLBPChild)->GetBounds( ((GScreen*)pSelf)->pLBPChild, &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pLBPChild)->ClientToScreen( ((GScreen*)pSelf)->pLBPChild, &grScreenBounds );
			gptChild.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptChild.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			GWGetVmt( GBaseWindow_VMT, pParent)->GetBounds( pParent, &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			GWGetVmt( GBaseWindow_VMT, pParent)->ClientToScreen( pParent, &grScreenBounds );
			gptParent.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptParent.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			if( GWGetVmt(GBaseWindow_VMT, pParent )->IsMousePointInBounds( pParent, gptParent ) == FALSE
				|| GWGetVmt(GBaseWindow_VMT, ((GScreen*)pSelf)->pLBPChild)->IsMousePointInBounds( ((GScreen*)pSelf)->pLBPChild, gptChild ) == FALSE ){
				GWGetVmt( GPanel_VMT, pParent )->OnLButtonRelease( pParent, ulStatus, gptParent );
				((GScreen*)pSelf)->pPrevLBPChild = ((GScreen*)pSelf)->pLBPChild;
				((GScreen*)pSelf)->pLBPChild = NULL;
			}
		}
	}else if( ((GScreen*)pSelf)->pPrevLBPChild ){
		pParent = GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pPrevLBPChild )->GetParent( ((GScreen*)pSelf)->pPrevLBPChild );
		GWGetVmt( GPanel_VMT, pParent )->GetReleaseType( pParent, &ucType);
		if( ucType == GSCREEN_RELEASE_TYPE_OUTOFROUND ){

			GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pPrevLBPChild)->GetBounds( ((GScreen*)pSelf)->pPrevLBPChild, &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pPrevLBPChild)->ClientToScreen( ((GScreen*)pSelf)->pPrevLBPChild, &grScreenBounds );
			gptChild.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptChild.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			GWGetVmt( GBaseWindow_VMT, pParent)->GetBounds( pParent, &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			GWGetVmt( GBaseWindow_VMT, pParent)->ClientToScreen( pParent, &grScreenBounds );
			gptParent.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptParent.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			if( GWGetVmt(GBaseWindow_VMT, pParent )->IsMousePointInBounds( pParent, gptParent ) == TRUE 
				&& GWGetVmt(GBaseWindow_VMT, ((GScreen*)pSelf)->pPrevLBPChild)->IsMousePointInBounds( ((GScreen*)pSelf)->pPrevLBPChild, gptChild ) == TRUE ){
				GWGetVmt( GPanel_VMT, pParent )->OnLButtonPress( pParent, ulStatus, gptParent );
				((GScreen*)pSelf)->pLBPChild = ((GScreen*)pSelf)->pPrevLBPChild;
				((GScreen*)pSelf)->pPrevLBPChild = NULL;
			}
		}
	}

	/* スクリーンのコールバック呼び出し */
	if( GWGetVmt( GScreen_VMT, pSelf)->OnMouseMove( pSelf, ulStatus, gptPoint ) == FALSE){
		return TRUE;
	}

	/* フレームに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->MouseMoveFrame( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->MouseMovePanel( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}
	return TRUE;
}
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_MouseMoveFrame( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GFrame *pFrame;
	GBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	if( ((GScreen*)pSelf)->pModal != NULL ){
		pModal = ((GScreen*)pSelf)->pModal;
		GWGetVmt( GBaseWindow_VMT, pModal )->GetBounds( pModal, &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( GWGetVmt( GBaseWindow_VMT, pModal )->GetEnableStatus( pModal ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetXPosition(pModal), (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetYPosition( pModal ) );

				return GWGetVmt( GBaseWindow_VMT, pModal )->MouseMove( pModal, ulStatus, gptChild );
			}
		}
		return TRUE;
	}

	pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf );
	if( pFrame != NULL ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame, &grFrame );
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( GWGetVmt( GFrame_VMT, pFrame)->GetEnableStatus( pFrame ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

				return GWGetVmt( GFrame_VMT, pFrame)->MouseMove( pFrame, ulStatus, gptChild );
			}
		}
		if( GWGetVmt( GFrame_VMT, pFrame)->GetConsumableStatus( pFrame ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_MouseMovePanel(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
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

	pPanel = ((GScreen*)pSelf)->pPanel;
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel, &grPanel );
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( GWGetVmt( GPanel_VMT, pPanel)->GetEnableStatus( pPanel ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

				return GWGetVmt( GPanel_VMT, pPanel)->MouseMove( pPanel, ulStatus, gptChild );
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
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GScreenオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理
 *						関連付けされたGFrameオブジェクトに対する処理
 *						を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* フレームに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->LButtonPressFrame( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->LButtonPressPanel( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_LButtonPressFrame( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GFrame *pFrame;
	GBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GScreen*)pSelf)->pModal != NULL ){
		pModal = ((GScreen*)pSelf)->pModal;
		GWGetVmt( GBaseWindow_VMT, pModal )->GetBounds( pModal, &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( GWGetVmt( GBaseWindow_VMT, pModal )->GetEnableStatus( pModal ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetXPosition(pModal), (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetYPosition( pModal ) );

				lRet = GWGetVmt( GBaseWindow_VMT, pModal )->LButtonPress( pModal, ulStatus, gptChild );
				if( lRet == TRUE ){
					((GScreen*)pSelf)->pOnLBPPanel = (GPanel*)pModal;
					if( GWGetVmt( GBaseWindow_VMT, pModal )->GetFocusStatus( pModal ) == FALSE ){
						GWGetVmt( GScreen_VMT, pSelf)->ChangeFocus( pSelf,pModal );
					}
				}
			}
		}
		return TRUE;
	}

	pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf );
	if( pFrame != NULL ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame, &grFrame );
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( GWGetVmt( GFrame_VMT, pFrame)->GetEnableStatus( pFrame ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

				lRet = GWGetVmt( GFrame_VMT, pFrame)->LButtonPress( pFrame, ulStatus, gptChild );

				if( lRet == TRUE )
					((GScreen*)pSelf)->pOnLBPPanel = (GPanel*)pFrame;

				return lRet;
			}
		}
		if( GWGetVmt( GFrame_VMT, pFrame)->GetConsumableStatus( pFrame ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_LButtonPressPanel(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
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

	pPanel = ((GScreen*)pSelf)->pPanel;
	if( pPanel != NULL ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel, &grPanel );
		if( GWGetVmt( GPanel_VMT, pPanel)->GetFocusStatus( pPanel ) == 0 ){
			GWGetVmt( GScreen_VMT, GWGetScreen())->ChangeFocus( GWGetScreen(), (GBaseWindow*)( pPanel ) );
		}
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( GWGetVmt( GPanel_VMT, pPanel)->GetEnableStatus( pPanel ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

				if( GWGetVmt( GPanel_VMT, pPanel)->PrePress( pPanel, ulStatus, gptChild, &lReturnValue ) == TRUE ){
					GWGetVmt( GPanel_VMT, pPanel)->LButtonPress( pPanel, ulStatus, gptChild );
				}

				((GScreen*)pSelf)->pOnLBPPanel = pPanel;
				return TRUE;
			}
		}
		if( GWGetVmt( GPanel_VMT, pPanel)->GetConsumableStatus( pPanel ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
 *						ボタンリリース処理を行う。GScreenオブジェクトでは
 *						関連付けされたGPanelおよびGFrameオブジェクトに対する
 *						処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_OnLButtonRelease(	void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GScreen*)pSelf)->pOnLBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnLBPPanel)->GetXPosition(((GScreen*)pSelf)->pOnLBPPanel), (short)-GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnLBPPanel)->GetYPosition(((GScreen*)pSelf)->pOnLBPPanel) );

		if( GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnLBPPanel )->PreRelease( ((GScreen*)pSelf)->pOnLBPPanel, ulStatus, gptPoint ) == TRUE ){
			GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnLBPPanel )->LButtonRelease( ((GScreen*)pSelf)->pOnLBPPanel, ulStatus, gptPoint );
		}

		((GScreen*)pSelf)->pOnLBPPanel = NULL;
	}

	((GScreen*)GWGetScreen())->pLBPChild = NULL;
	((GScreen*)GWGetScreen())->pPrevLBPChild = NULL;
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
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GScreenオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理
 *						関連付けされたGFrameオブジェクトに対する処理
 *						を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_OnRButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	/* フレームに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->RButtonPressFrame( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( GWGetVmt( GScreen_VMT, pSelf)->RButtonPressPanel( pSelf, ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_RButtonPressFrame( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GFrame *pFrame;
	GBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	if( ((GScreen*)pSelf)->pModal != NULL ){
		pModal = ((GScreen*)pSelf)->pModal;
		GWGetVmt( GBaseWindow_VMT, pModal )->GetBounds( pModal, &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( GWGetVmt( GBaseWindow_VMT, pModal )->GetEnableStatus( pModal ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetXPosition(pModal), (short)-GWGetVmt( GBaseWindow_VMT, pModal )->GetYPosition( pModal ) );

				lRet = GWGetVmt( GBaseWindow_VMT, pModal )->RButtonPress( pModal, ulStatus, gptChild );
				if( lRet == TRUE ){
					((GScreen*)pSelf)->pOnRBPPanel = (GPanel*)pModal;
				}
			}
		}
		return TRUE;
	}

	pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf );
	if( pFrame != NULL ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame, &grFrame );
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( GWGetVmt( GFrame_VMT, pFrame)->GetEnableStatus( pFrame ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

				lRet = GWGetVmt( GFrame_VMT, pFrame)->RButtonPress( pFrame, ulStatus, gptChild );

				if( lRet == TRUE )
					((GScreen*)pSelf)->pOnRBPPanel = (GPanel*)pFrame;

				return lRet;
			}
		}
		if( GWGetVmt( GFrame_VMT, pFrame)->GetConsumableStatus( pFrame ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_RButtonPressPanel(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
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

	pPanel = ((GScreen*)pSelf)->pPanel;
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

				((GScreen*)pSelf)->pOnRBPPanel = pPanel;
				return TRUE;
			}
		}
		if( GWGetVmt( GPanel_VMT, pPanel)->GetConsumableStatus( pPanel ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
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
 *						ボタンリリース処理を行う。GScreenオブジェクトでは
 *						関連付けされたGPanelおよびGFrameオブジェクトに対する
 *						処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_OnRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GScreen*)pSelf)->pOnRBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)-GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnRBPPanel)->GetXPosition(((GScreen*)pSelf)->pOnRBPPanel), (short)-GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnRBPPanel)->GetYPosition(((GScreen*)pSelf)->pOnRBPPanel) );

		if( GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnRBPPanel )->PreRelease( ((GScreen*)pSelf)->pOnRBPPanel, ulStatus, gptPoint ) == TRUE ){
			GWGetVmt( GPanel_VMT, ((GScreen*)pSelf)->pOnRBPPanel )->RButtonRelease( ((GScreen*)pSelf)->pOnRBPPanel, ulStatus, gptPoint );
		}

		((GScreen*)pSelf)->pOnRBPPanel = NULL;
	}
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理
 *						を行う。GScreenクラスでは、リフレッシュ領域が
 *						登録されている場合にのみ再描画を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_Paint(  void *pSelf, GWDC *pDC )
{
#ifndef	_DISABLE_GLAYER_
	int i;
#endif /* _DISABLE_GLAYER_ */
	HGDRAW hDraw=NULL;
	unsigned char CursorType=0;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pDC == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */
	if (pDC == NULL) {
		pDC = ((GScreen*)pSelf)->pDC;
	}

	/* 再描画領域があるか確認 */
	if( ((GScreen*)pSelf)->fRefresh == FALSE ){
		return;
	}
	/*カーソル方向を設定*/
	hDraw = GWGetVmt(GWDC_VMT,pDC)->GetHGDRAW( pDC );
	GWGetVmt(GScreen_VMT,pSelf)->GetCursorType(pSelf,&CursorType);
	GDSetCursorType(hDraw, CursorType);	

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		for( i = 1; i <= ((GScreen*)pSelf)->usMaxLayer; i++ ){
			GDRRefreshDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i-1] );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		GDRRefreshDirtyRect( &((GScreen*)pSelf)->gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	/* 描画開始 */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
		GWGetVmt( GWDC_VMT, pDC)->BeginDrawDirtyRectLayer(	pDC, ((GScreen*)pSelf)->fRefreshLayer, ((GScreen*)pSelf)->grRefreshLayer, ((GScreen*)pSelf)->gdrRefreshLayer );
#else
		GWGetVmt( GWDC_VMT, pDC)->BeginDrawLayer(  pDC, ((GScreen*)pSelf)->fRefreshLayer, ((GScreen*)pSelf)->grRefreshLayer );
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	}else{
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
		GWGetVmt( GWDC_VMT, pDC)->BeginDrawDirtyRect(  pDC, &((GScreen*)pSelf)->grRefresh, &((GScreen*)pSelf)->gdrRefresh );
#else
		GWGetVmt( GWDC_VMT, pDC)->BeginDraw(  pDC, &((GScreen*)pSelf)->grRefresh );
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	/* 再描画フラグを落とす */
	((GScreen*)pSelf)->fRefresh = FALSE;
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		for( i = 1; i <= ((GScreen*)pSelf)->usMaxLayer; i++ ){
			((GScreen*)pSelf)->fRefreshLayer[i-1] = FALSE;
		}
	}
#endif /* _DISABLE_GLAYER_ */

	GWGetVmt( GScreen_VMT, pSelf)->OnNcDraw( pSelf, pDC );
	GWGetVmt( GScreen_VMT, pSelf)->OnDraw( pSelf, pDC );

	/* 描画終了 */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
		GWGetVmt( GWDC_VMT, pDC)->EndDrawDirtyRectLayer( pDC );
#else
		GWGetVmt( GWDC_VMT, pDC)->EndDrawLayer( pDC );
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	}else{
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
		GWGetVmt( GWDC_VMT, pDC)->EndDrawDirtyRect( pDC );
#else
		GWGetVmt( GWDC_VMT, pDC)->EndDraw( pDC );
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	if( ((GScreen*)pSelf)->fRefresh == FALSE ){
		GWGetVmt( GScreen_VMT, pSelf)->ClearDrawStatus( pSelf );
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
		if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
			for( i = 1; i <= ((GScreen*)pSelf)->usMaxLayer; i++ ){
				GDRClearDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i-1] );
			}
		}
		else{
#endif /* _DISABLE_GLAYER_ */
			GDRClearDirtyRect( &((GScreen*)pSelf)->gdrRefresh );
#ifndef	_DISABLE_GLAYER_
		}
#endif /* _DISABLE_GLAYER_ */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	}

	if( ((GBaseWindow*)pSelf)->nActive == 0 ){
		((GBaseWindow*)pSelf)->nActive = 1;
	}

	GWGetVmt( GScreen_VMT, pSelf )->Active( pSelf );

}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GScreenオブジェクトでは、関連付けされている
 *						GPanelオブジェクトの描画処理を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_OnDraw(  void *pSelf, GWDC *pDC )
{
/*  高速描画版処理追加 2003/07/15 >> */
	long l;
	long lChild;
	GBaseWindow *pChild;
	GBaseWindow **pWinArray;
	GBaseWindowList *pWindowList;
	GFrame *pFrame;
	GPanel *pPanel;
	void *pvItem;
	long lPos;
	GRect grClip;
/*  高速描画版処理追加 2003/07/15 << */
#ifndef	_DISABLE_GLAYER_
	int i;
#endif /* _DISABLE_GLAYER_ */
	/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	int j;
	short fDrawForce[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM + 1][2];
#endif
	/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	/*  2004.08.31 mod by ILC 透過ウィンドウ >> */
	int fNoDrawWindow = FALSE;
	GRect grNoDrawWindowBounds;
	GRect grInceptRect;
	/*  2004.08.31 mod by ILC 透過ウィンドウ << */
	GRect grWindowBounds;
	GRect grWindowUnion;
	short	fChangeLocale;

#ifdef _MULTI_DIRTY_RECT_
	memset( fDrawForce, 0, sizeof(short)*(GMEM_SPACE_GWIN_WINDOW_PLANE_NUM + 1)*2 );	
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

/*  高速描画版処理追加 2003/07/15 >> */
#if 0
	GWGetVmt( GScreen_VMT, pSelf)->DrawBackGround( pSelf, pDC );	/* 背景		*/
	GWGetVmt( GScreen_VMT, pSelf)->DrawPanel( pSelf, pDC );			/* パネル	*/
	GWGetVmt( GScreen_VMT, pSelf)->DrawFrame( pSelf, pDC );			/* フレーム	*/
#else
	/*  ウィンドウ個数取得 */
	pFrame = GWGetVmt( GScreen_VMT, pSelf)->GetFrame( pSelf );
	pPanel = GWGetVmt( GScreen_VMT, pSelf)->GetPanel( pSelf );
	pWindowList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );
	lChild = CountGBaseWindowList( pWindowList );
	if( pPanel != NULL ){
		lChild++;
	}

	/*  ウィンドウ配列作成 */
	pWinArray = (GBaseWindow**)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GBaseWindow*)*lChild );
	if( pWinArray == NULL ){
		return;
	}

	lPos = 0;

	/* リストの検索位置を初期化 */
	if( (pvItem = FindLastItemGBaseWindowList( pWindowList )) == NULL ){
		return;
	}

	/* GResorceからロケール変更の有り無しを取得する	*/
	fChangeLocale = GRCGetLocaleChangeStatus();

	/* リストの検索処理 */
	while( (pvItem = FindPrevItemGBaseWindowList( pWindowList, pvItem, &pChild )) != NULL ){
		/* 子オブジェクトの削除 */
		pWinArray[lPos] = pChild;
		if(fChangeLocale) {
			/*  GWindowオブジェクトにロケール変更を通知する */
			/*  (アニメーション用キャッシュを破棄するために */
			/* 	GFrameAnimationPanel内で使用する) */
			((GWindow *)pWinArray[lPos])->fChangeLocale = TRUE;
		}
		lPos++;

		if( GWGetVmt( GScreen_VMT, pSelf )->CheckTransparentWindow( pSelf, (GWindow *)pChild ) == TRUE ){
			GWGetVmt( GWindow_VMT, pChild )->GetBounds( pChild, &grWindowBounds );
			if( fNoDrawWindow != TRUE ){
				/* 最初の透過ウィンドウのためそのままコピー */
				grNoDrawWindowBounds = grWindowBounds;
			}else{
				/* 2つめ以降の透過ウィンドウのため結合 */
				GRUnionRect( &grNoDrawWindowBounds, &grWindowBounds, &grWindowUnion );
				grNoDrawWindowBounds = grWindowUnion;
			}
			/* 透過ウィンドウあり */
			fNoDrawWindow = TRUE;
		}
	}
	
	/* パネルをリストに追加 */
	if( pPanel != NULL ){
		pWinArray[lPos] = (GBaseWindow*)pPanel;
		if(fChangeLocale) {
			/*  GPanelオブジェクトにロケール変更を通知する */
			/*  (アニメーション用キャッシュを破棄するために */
			/* 	GFrameAnimationPanel内で使用する) */
			((GPanel *)pWinArray[lPos])->fChangeLocale = TRUE;
		}
	}

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifndef _MULTI_DIRTY_RECT_
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		for( i = 1; i <= ((GScreen*)pSelf)->usMaxLayer; i++ ){
			if( GWGetVmt( GScreen_VMT, pSelf)->GetDrawForceStatusLayer( pSelf, (short)i ) == TRUE ){
				for( l = 0; l < lChild; l++ ){
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)i,TRUE );
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)i, TRUE );
				}
			}
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GWGetVmt( GScreen_VMT, pSelf)->GetDrawForceStatus( pSelf ) == TRUE ){
			for( l = 0; l < lChild; l++ ){
				GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatus( pWinArray[l], TRUE );
				GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatus( pWinArray[l], TRUE );
			}
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */


	/* GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &((GScreen*)pSelf)->grRefresh ); */
	GWGetVmt( GWDC_VMT, pDC )->GetClipRect( pDC, &grClip );
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		for( i = 0; i < ((GScreen*)pSelf)->usMaxLayer; i++ ){
			GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetLayer( ((GScreen*)pSelf)->pDC, (short)(i + 1) );
			/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
#if 0
			for( j = 0; j < GDRGetDirtyRectNum( &((GScreen*)pSelf)->gdrRefreshLayer[i] ); j++ ){
				if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						fDrawForce[l][0] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetRedrawStatusLayer( pWinArray[l], (short)(i+1) );
						fDrawForce[l][1] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetDrawForceStatusLayer( pWinArray[l], (short)(i+1) );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), TRUE );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), TRUE );
					}
				}
				GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetClipRect( pDC, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] );
				GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] );
				if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][0] );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][1] );
					}
				}
			}
#else
			for( j = 0; j < GDRGetDirtyRectNum( &((GScreen*)pSelf)->gdrRefreshLayer[i] ); j++ ){
				/*  2004.08.31 mod by ILC 透過ウィンドウ >> */
				if( fNoDrawWindow == TRUE 
					&& GRInceptRect( &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j], &grNoDrawWindowBounds,	&grInceptRect ) == TRUE ){
						for( l = 0; l < lChild; l++ ){
							fDrawForce[l][0] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetRedrawStatusLayer( pWinArray[l], (short)(i+1) );
							fDrawForce[l][1] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetDrawForceStatusLayer( pWinArray[l], (short)(i+1) );
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), TRUE );
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), TRUE );
						}
					GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetClipRect( pDC, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] );
					GWGetVmt( GScreen_VMT, pSelf)->DrawPanel( pSelf, pDC );			/* パネル	*/
					GWGetVmt( GScreen_VMT, pSelf)->DrawFrame( pSelf, pDC );			/* フレーム	*/
					for( l = 0; l < lChild; l++ ){
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][0] );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][1] );
					}
				}else{
				/*  2004.08.31 mod by ILC 透過ウィンドウ << */
					if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
						for( l = 0; l < lChild; l++ ){
							fDrawForce[l][0] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetRedrawStatusLayer( pWinArray[l], (short)(i+1) );
							fDrawForce[l][1] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetDrawForceStatusLayer( pWinArray[l], (short)(i+1) );
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), TRUE );
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), TRUE );
						}
					}
					GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetClipRect( pDC, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] );
					GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] );
					if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
						for( l = 0; l < lChild; l++ ){
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][0] );
							GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatusLayer( pWinArray[l], (short)(i+1), fDrawForce[l][1] );
						}
					}
				/*  2004.08.31 mod by ILC 透過ウィンドウ >> */
				}
				/*  2004.08.31 mod by ILC 透過ウィンドウ << */
			}
#endif
#else
			GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetClipRect( pDC, &((GScreen*)pSelf)->grRefreshLayer[i] );
			GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &((GScreen*)pSelf)->grRefreshLayer[i] );
#endif
			/*  2004.08.17 mod by ILC GEN2ALL-43 << */
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
		for( j = 0; j < GDRGetDirtyRectNum( &((GScreen*)pSelf)->gdrRefresh ); j++ ){
			GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->SetClipRect( pDC, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefresh )[j] );
			/*  2004.08.31 mod by ILC 透過ウィンドウ >> */
			if( fNoDrawWindow == TRUE 
				&& GRInceptRect( &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefresh )[j], &grNoDrawWindowBounds,	&grInceptRect ) == TRUE ){
				for( l = 0; l < lChild; l++ ){
					fDrawForce[l][0] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetRedrawStatus( pWinArray[l] );
					fDrawForce[l][1] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetDrawForceStatus( pWinArray[l] );
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatus( pWinArray[l], TRUE );
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatus( pWinArray[l], TRUE );
				}
				GWGetVmt( GScreen_VMT, pSelf)->DrawPanel( pSelf, pDC );			/* パネル	*/
				GWGetVmt( GScreen_VMT, pSelf)->DrawFrame( pSelf, pDC );			/* フレーム	*/
				for( l = 0; l < lChild; l++ ){
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatus( pWinArray[l], fDrawForce[l][0] );
					GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatus( pWinArray[l], fDrawForce[l][1] );
				}
			}else{
			/*  2004.08.31 mod by ILC 透過ウィンドウ << */
				if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefresh )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						fDrawForce[l][0] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetRedrawStatus( pWinArray[l] );
						fDrawForce[l][1] = GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->GetDrawForceStatus( pWinArray[l] );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatus( pWinArray[l], TRUE );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatus( pWinArray[l], TRUE );
					}
				}
				GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &((GScreen*)pSelf)->gdrRefresh )[j] );
				if( GDRGetDrawForce(  &((GScreen*)pSelf)->gdrRefresh )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetRedrawStatus( pWinArray[l], fDrawForce[l][0] );
						GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->SetDrawForceStatus( pWinArray[l], fDrawForce[l][1] );
					}
				}
			/*  2004.08.31 mod by ILC 透過ウィンドウ >> */
			}
			/*  2004.08.31 mod by ILC 透過ウィンドウ << */
		}
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
/*  2004.09.13 mod by ILC 透過ウィンドウ >> */
/* 		GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &grClip ); */
		if( fNoDrawWindow == TRUE && GRInceptRect( &grClip, &grNoDrawWindowBounds,	&grInceptRect ) == TRUE){
			GWGetVmt( GScreen_VMT, pSelf)->DrawPanel( pSelf, pDC );			/* パネル	*/
			GWGetVmt( GScreen_VMT, pSelf)->DrawFrame( pSelf, pDC );			/* フレーム	*/
		}else{
			GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, 0, lChild, 0, pWinArray, &grClip );
		}
/*  2004.09.13 mod by ILC 透過ウィンドウ << */
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	for( l = 0; l < lChild; l++ ){
		/*  判定条件追加 >> */
		if( ((GScreen*)pSelf)->fRefresh == FALSE ){
			GWGetVmt( GBaseWindow_VMT, pWinArray[l] )->ClearDrawStatus( pWinArray[l] );
		}
		/*  判定条件追加 << */
	}

	/*  メモリ解放 */
	if( pWinArray ){
		GMMemoryFree( GMEM_SPACE_GWIN, 0, pWinArray );
	}
#endif
/*  高速描画版処理追加 2003/07/15 << */
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	ウィンドウ描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCScreenオブジェクトでは、関連付けされている
 *						GCPanelオブジェクトの描画処理を呼び出している。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_OnDrawWindow( void *pSelf, GWDC *pDC, long lStart, long lEnd, long lNow, GBaseWindow **pWinArray, GRect *pClip )
{
	short nRNum;
	GRect grBounds;
	GRect grOldClip,grWk,grDest[4];

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pWinArray == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( lNow >= lEnd ){
		if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, pClip, &grOldClip ) == FALSE ){
			return;
		}
		GWGetVmt( GScreen_VMT, pSelf)->DrawBackGround( pSelf, pDC );
		GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
		return;
	}

	GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->GetBounds( pWinArray[lNow], &grBounds );
#ifndef	_DISABLE_GLAYER_
	if(	( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == FALSE || 
		( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE && GWGetVmt( GBaseWindow_VMT,pWinArray[lNow] )->GetLayerID( pWinArray[lNow] ) <= GWGetVmt( GWDC_VMT, pDC )->GetLayer( pDC ) ) ) &&
		GWGetVmt( GBaseWindow_VMT,pWinArray[lNow] )->GetVisibleStatus( pWinArray[lNow] ) == TRUE && 
			GRInceptRect( &grBounds, pClip, &grWk ) == TRUE ){
#else /* _DISABLE_GLAYER_ */
	if(	GWGetVmt( GBaseWindow_VMT,pWinArray[lNow] )->GetVisibleStatus( pWinArray[lNow] ) == TRUE && 
			GRInceptRect( &grBounds, pClip, &grWk ) == TRUE ){
#endif /* _DISABLE_GLAYER_ */
/* 		if( GWGetVmt( GBaseWindow_VMT,pWinArray[lNow] )->GetStyleStatus( pWinArray[lNow], GW_STYLE_REDRAW ) == TRUE && lNow >= lStart ){ */
		if( lNow >= lStart ){
			/* オブジェクトの左上を原点とする */
			/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
			/* GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grWk, &grOldClip ); */
			if( GWGetVmt( GWDC_VMT, pDC )->InceptClipRect( pDC, &grWk, &grOldClip ) == TRUE ){
			/*  2004.08.17 mod by ILC GEN2ALL-43 << */
			GWGetVmt( GWDC_VMT, pDC )->OffsetOrigin( pDC, (short)-GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->GetXPosition(pWinArray[lNow]), (short)-GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->GetYPosition(pWinArray[lNow]) );
			if( GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->PrePaint( pWinArray[lNow], pDC ) == TRUE ){
				GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->Paint( pWinArray[lNow], pDC );
			}
			/* オブジェクトの左上を原点とする */
			GWGetVmt( GWDC_VMT, pDC )->OffsetOrigin( pDC, GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->GetXPosition(pWinArray[lNow]), GWGetVmt( GBaseWindow_VMT, pWinArray[lNow] )->GetYPosition(pWinArray[lNow]) );
			GWGetVmt( GWDC_VMT, pDC )->SetClipRect( pDC, &grOldClip );
			/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
			}
			/*  2004.08.17 mod by ILC GEN2ALL-43 << */
		}
		/***  残り ***/
		nRNum = GRRestRect(pClip, &grWk ,grDest );
		if(nRNum == 0){
			return;
		}
		if(nRNum >= 1)	GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[0]);
		if(nRNum >= 2)	GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[1]);
		if(nRNum >= 3)	GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[2]);
		if(nRNum >= 4)	GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[3]);

	}else{
		GWGetVmt( GScreen_VMT, pSelf)->OnDrawWindow( pSelf, pDC, lStart, lEnd, lNow + 1, pWinArray, pClip );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GScreenオブジェクトに関連付けしているGPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_DrawFrame( void *pSelf, GWDC *pDC )
{
	GFrame *pFrame;
	GRect grBounds;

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

	pFrame = GWGetVmt( GScreen_VMT, pSelf)->GetFrame( pSelf );
	if( pFrame != NULL &&  GWGetVmt( GFrame_VMT, pFrame)->GetVisibleStatus( pFrame ) == TRUE ){
		GWGetVmt( GFrame_VMT, pFrame)->GetBounds( pFrame,&grBounds );
		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)-GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), (short)-GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );

		GWGetVmt( GFrame_VMT, pFrame )->Paint( pFrame, pDC );

		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GFrame_VMT, pFrame)->GetXPosition(pFrame), GWGetVmt( GFrame_VMT, pFrame)->GetYPosition(pFrame) );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GScreenオブジェクトに関連付けしているGPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_DrawPanel( void *pSelf, GWDC *pDC )
{
	GPanel *pPanel;
	GRect grBounds;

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

	pPanel = ((GScreen*)pSelf)->pPanel;
	if( pPanel != NULL &&  GWGetVmt( GPanel_VMT, pPanel)->GetVisibleStatus( pPanel ) == TRUE ){
		GWGetVmt( GPanel_VMT, pPanel)->GetBounds( pPanel,&grBounds );
		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, (short)-GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), (short)-GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );

		if( GWGetVmt( GPanel_VMT, pPanel )->PrePaint( pPanel, pDC ) == TRUE ){
			GWGetVmt( GPanel_VMT, pPanel )->Paint( pPanel, pDC );
		}

		/* オブジェクトの左上を原点とする */
		GWGetVmt( GWDC_VMT, pDC)->OffsetOrigin( pDC, GWGetVmt( GPanel_VMT, pPanel)->GetXPosition(pPanel), GWGetVmt( GPanel_VMT, pPanel)->GetYPosition(pPanel) );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	GScreenオブジェクトの背景の描画を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_DrawBackGround( void *pSelf, GWDC *pDC )
{
	GRect grClient;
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

	/* レイヤが異なる場合の処理 */
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		GLayer glParam;

		if( GWGetVmt( GScreen_VMT, pSelf )->GetDrawForceStatusLayer( pSelf, GWGetVmt( GWDC_VMT, pDC)->GetLayer( pDC ) ) == FALSE ){
			return;
		}

		hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

		GDGetLayerParam( hDraw, &glParam );

		/* クライアント領域取得 */
		GWGetVmt( GScreen_VMT, pSelf)->GetClientRect( pSelf, &grClient );

		/* 背景描画	*/
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw,FILL_BACK_COLOR, glParam.gcTransparentColor, glParam.gcTransparentColor );
		GDDrawRect( hDraw, &grClient );

		return;
	}
#endif /* _DISABLE_GLAYER_ */

	if( GWGetVmt( GScreen_VMT, pSelf)->GetDrawForceStatus( pSelf ) == FALSE ){
		return;
	}

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	GWGetVmt( GScreen_VMT, pSelf)->GetClientRect( pSelf, &grClient );

	/* 背景描画	*/
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetBrush( hDraw, &((GScreen*)pSelf)->gdBackGroundDesign.gbBrush );
	GDDrawRect( hDraw, &grClient );

	/* 背景イメージ表示 */
	if( ((GScreen*)pSelf)->gdBackGroundDesign.usImageID > 0 )
		GDDrawImageResource( hDraw, ((GScreen*)pSelf)->gdBackGroundDesign.usImageID, 0, 0, GWGetVmt( GScreen_VMT, pSelf)->GetWidth( pSelf ), GWGetVmt( GScreen_VMT, pSelf)->GetHeight( pSelf ) );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	イベント配送処理
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)GEventMessage *gemMsg;	:イベントメッセージ
 *
 *	<return>		:	対応するイベントの戻り値
 *
 *	<description>	:	イベントに応じて各オブジェクトのメッセージ
 *						プロシージャを呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						gemMsgがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GScreen_DispatchMessage(  void *pSelf, GEventMessage *gemMsg )
{
#ifdef __EVENT_DEBUG__
	long lRet;
#endif /* __EVENT_DEBUG__ */
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gemMsg == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef __EVENT_DEBUG__
	if( gemMsg->pvTarget != NULL )
		/* 配布先あり */
		return GWGetVmt( GBaseWindow_VMT, gemMsg->pvTarget )->MessageProcedure( gemMsg->pvTarget, (unsigned short)gemMsg->ulMessage, gemMsg->lLParam, gemMsg->lUParam );
	else
		/* 配布先なし */
		return GWGetVmt( GScreen_VMT, pSelf )->MessageProcedure( pSelf, (unsigned short)gemMsg->ulMessage, gemMsg->lLParam, gemMsg->lUParam );
#else /* __EVENT_DEBUG__ */
	/* asgmsg[nWrite] = *gemMsg; */
	if( gemMsg->usMessage != GM_TIMER ) asgmsg[nWrite] = *gemMsg;
	if( gemMsg->pvTarget != NULL )
		/* 配布先あり */
		lRet = GWGetVmt( GBaseWindow_VMT, gemMsg->pvTarget )->MessageProcedure( gemMsg->pvTarget, (unsigned short)gemMsg->ulMessage, gemMsg->lLParam, gemMsg->lUParam );
	else
		/* 配布先なし */
		lRet = GWGetVmt( GScreen_VMT, pSelf )->MessageProcedure( pSelf, (unsigned short)gemMsg->ulMessage, gemMsg->lLParam, gemMsg->lUParam );
	
	GEGetSystemTime( (GSystemTime*)&gemMsg->ulLTime );
	/* aegmsg[nWrite] = *gemMsg; */
	/* if( ++nWrite == MAX_BUF_SIZE ) nWrite = 0; */
	if( gemMsg->usMessage != GM_TIMER ){
		aegmsg[nWrite] = *gemMsg;
		if( ++nWrite == MAX_BUF_SIZE ) nWrite = 0;
	}

	return lRet;
#endif /* __EVENT_DEBUG__ */
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無(将来拡張用)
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
 *						pRefreshがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_AddRefreshRect( void *pSelf, GRect *pRefresh, short fErase )
{
#if 0
	GRect grRefresh;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pRefresh == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	if( pRefresh == NULL ){
		((GScreen*)pSelf)->fRefresh = TRUE;
		GWGetVmt( GScreen_VMT, pSelf)->GetBounds( pSelf, &grRefresh );
	}else{
		if( ((GScreen*)pSelf)->fRefresh == FALSE ){
			((GScreen*)pSelf)->fRefresh = TRUE;
			grRefresh = *pRefresh;
		}else{
			GRUnionRect( &((GScreen*)pSelf)->grRefresh, pRefresh, &grRefresh );
		}
	}
	((GScreen*)pSelf)->grRefresh = grRefresh;

	GESetEvent( GECreateEventMessage( GM_PAINT, pSelf, (long)((GScreen*)pSelf)->pDC, 0 ), TRUE );
#else
#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf )->GetLayerStatus( pSelf ) == TRUE ){
		GWGetVmt( GScreen_VMT, pSelf )->AddDirtyRectLayer( pSelf, 0, pRefresh, fErase );
	}else{
#endif /* _DISABLE_GLAYER_ */
		GWGetVmt( GScreen_VMT, pSelf )->AddDirtyRect( pSelf, pRefresh, fErase );
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#endif
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)GDesign* pDesign;	:背景デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景デザインとしてpDesignを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetBackGroundDesign( void *pSelf, GDesign* pDesign )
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
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	/*  引数のアドレスが内部変数のアドレスと一致するか確認 */
	if( &((GScreen*)pSelf)->gdBackGroundDesign != pDesign ){
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
		if( ( ((GScreen*)pSelf)->gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
			( ((GScreen*)pSelf)->gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
			( ((GScreen*)pSelf)->gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
			( ((GScreen*)pSelf)->gdBackGroundDesign.usImageID == pDesign->usImageID) ){
			return;
		}
	/*  2004.08.04 mod by ILC GEN2ALL-37 >> */
	}
	/*  2004.08.04 mod by ILC GEN2ALL-37 << */
#endif

	((GScreen*)pSelf)->gdBackGroundDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *
 *	<return>		:	背景デザインへのポインタ
 *
 *	<description>	:	背景デザインへのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GDesign* GScreen_GetBackGroundDesign( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GScreen*)pSelf)->gdBackGroundDesign;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムフォントリソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムフォントのリソースIDを設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemFontID( void *pSelf, unsigned short usID )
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
	if( ((GScreen*)pSelf)->usSystemFontID == usID ){
		return;
	}
#endif

	((GScreen*)pSelf)->usSystemFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムフォントリソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	システムフォントのリソースIDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScreen_GetSystemFontID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->usSystemFontID;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム立体枠リソースID設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム立体枠のリソースIDを設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemBorderID( void *pSelf, unsigned short usLayerID, unsigned short usID )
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
	if( ((GScreen*)pSelf)->usSystemBorderID[usLayerID] == usID ){
		return;
	}
#endif

	((GScreen*)pSelf)->usSystemBorderID[usLayerID] = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム立体枠リソースID取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	システム立体枠のリソースID設定を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned short GScreen_GetSystemBorderID( void *pSelf, unsigned short usLayerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->usSystemBorderID[usLayerID];
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム前景色設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GColor gcColor;	:前景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム前景色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemForeColor( void *pSelf, unsigned short usLayerID, GColor gcColor )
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
	if( ((GScreen*)pSelf)->gcSystemForeColor[usLayerID] == gcColor ){
		return;
	}
#endif

	((GScreen*)pSelf)->gcSystemForeColor[usLayerID] = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム前景色取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	システム前景色
 *
 *	<description>	:	システム前景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScreen_GetSystemForeColor( void *pSelf, unsigned short usLayerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->gcSystemForeColor[usLayerID];
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム背景色設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GColor gcColor;	:背景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム背景色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemBackColor( void *pSelf, unsigned short usLayerID, GColor gcColor )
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
	if( ((GScreen*)pSelf)->gcSystemBackColor[usLayerID] == gcColor ){
		return;
	}
#endif

	((GScreen*)pSelf)->gcSystemBackColor[usLayerID] = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム背景色取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	システム背景色
 *
 *	<description>	:	システム背景色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScreen_GetSystemBackColor( void *pSelf, unsigned short usLayerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->gcSystemBackColor[usLayerID];
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムアクティブ色設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GColor gcColor;	:アクティブ色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムアクティブ色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemActiveColor( void *pSelf, unsigned short usLayerID, GColor gcColor )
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
	if( ((GScreen*)pSelf)->gcSystemActiveColor[usLayerID] == gcColor ){
		return;
	}
#endif

	((GScreen*)pSelf)->gcSystemActiveColor[usLayerID] = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムアクティブ色取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	システムアクティブ色
 *
 *	<description>	:	システムアクティブ色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScreen_GetSystemActiveColor( void *pSelf, unsigned short usLayerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->gcSystemActiveColor[usLayerID];
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム非アクティブ色設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GColor gcColor;	:非アクティブ色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム非アクティブ色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_SetSystemInactiveColor( void *pSelf, unsigned short usLayerID, GColor gcColor )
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
	if( ((GScreen*)pSelf)->gcSystemInactiveColor[usLayerID] == gcColor ){
		return;
	}
#endif

	((GScreen*)pSelf)->gcSystemInactiveColor[usLayerID] = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システム非アクティブ色取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	システム非アクティブ色
 *
 *	<description>	:	システム非アクティブ色を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
GColor GScreen_GetSystemInactiveColor( void *pSelf, unsigned short usLayerID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->gcSystemInactiveColor[usLayerID];
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス変更
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCBaseWindow *pNewObject;
 *										:フォーカスを取得するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカスを指定のオブジェクトに当てる。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pNewObjectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_ChangeFocus( void *pSelf, GBaseWindow *pNewObject )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pNewObject == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	/* すでにフォーカスがあたっているか? */
	if( ((GScreen*)pSelf)->pFocus == pNewObject ){
		/* あたっているため無処理 */
		return;
	}

	/* 無効状態のオブジェクトにはフォーカス当てない */
	if( pNewObject != NULL && GWGetVmt( GBaseWindow_VMT, pNewObject )->GetEnableStatus( pNewObject ) == FALSE ){
		/* フォーカスを受け取らないオブジェクトのため無処理 */
		return;
	}

	/* フォーカス消滅 */
	if( ((GScreen*)pSelf)->pFocus != NULL ){
		GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pFocus )->KillFocus( ((GScreen*)pSelf)->pFocus );
	}

	((GScreen*)pSelf)->pFocus = pNewObject;
	
	/* フォーカス設定 */
	if( pNewObject != NULL ){ 
		GWGetVmt( GBaseWindow_VMT, pNewObject )->SetFocus( pNewObject );
	}
}

/*
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						管理するフォーカスオブジェクトがキーイベントを消費
 *						しない場合にはFALSEを、消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *						1.60('06.10.11)	K. Hara
 *							- PrekeyPressの実装が仕様通りに行われていなかったので
 *							  ロジックの見直しを実施
 *
 */
long GScreen_KeyPress(	void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	GBaseWindow *pObject;
	GBaseWindow *pEnableObject;
	long lReturnValue = TRUE;
	GBaseWindowList	pChildList;
	void *pvItem;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GScreen*)pSelf)->pKeyPress = NULL;

	pObject = ((GScreen*)pSelf)->pFocus;

	/* 入力不可のオブジェクトが確認する */
	pEnableObject = pObject;
	while( pObject != NULL && pObject != pSelf ){
		if( GWGetVmt( GBaseWindow_VMT,pObject )->GetEnableStatus( pObject) == FALSE ){
			/* オブジェクトがキー処理を拒否したため管理する親オブジェクトに対象変更 */
			pObject = GWGetVmt( GBaseWindow_VMT,pObject )->GetParent( pObject );
			pEnableObject = pObject;
			continue;
		}
		pObject = GWGetVmt( GBaseWindow_VMT,pObject )->GetParent( pObject );
	}
	pObject = pEnableObject;

	/* 現在のオブジェクトから親を辿って以下のオブジェクトのリストを作成	*/
	/*	1.GUSERWINDOW(GPanel/GWindow/GSVFrane)							*/
	/*	2.GCONTROL(GButton/GLabel/etc.)									*/
	InitGBaseWindowList(&pChildList);	/* オブジェクトリスト初期化	*/
	while(pObject != NULL) {
		/* 自オブジェクト(GScreen)ならばループを抜ける	*/
		if(pObject == pSelf) {
			break;
		}

		/* GUSERWINDOWカテゴリおよびGCONTROLカテゴリのオブジェクトのみ	*/
		/* オブジェクトリストに追加する									*/
		if( ((pObject->usType & 0xF000) == GUSERWINDOW_BASE) ||
			((pObject->usType & 0xF000) == GCONTROL_BASE   )) {
			AddGBaseWindowList(&pChildList, pObject);
		}

		/* 親オブジェクトを取得	*/
		pObject = GWGetVmt(GBaseWindow_VMT, pObject)->GetParent(pObject);
	}

	/* オブジェクトリストを末尾(親に近いもの)から検索	*/
	if((pvItem = FindLastItemGBaseWindowList(&pChildList)) == NULL) {
		return FALSE;
	}
	while((pvItem = FindPrevItemGBaseWindowList(&pChildList, pvItem, &pObject)) != NULL) {
		if( NULL == pObject ){
			continue;
		}
		/* PreKeyPressハンドラをコール	*/
		lReturnValue = TRUE;
		if(!GWGetVmt( GBaseWindow_VMT,pObject )->PreKeyPress( pObject, usKeyCode, ulStatus, &lReturnValue )) {
			/* PreKeyPressの戻り値がFALSEならばオブジェクトリストを破棄して	*/
			/* 以降の処理を中断する											*/
			ClearGBaseWindowList(&pChildList);
			return lReturnValue;
		}
	}

	/* オブジェクトリストを先頭(コントロールに近いもの)から検索	*/
	if((pvItem = FindFirstItemGBaseWindowList(&pChildList)) == NULL) {
		return FALSE;
	}
	lReturnValue = FALSE;
	while((pvItem = FindNextItemGBaseWindowList(&pChildList, pvItem, &pObject)) != NULL) {
		/* KeyPressハンドラをコール		*/
		lReturnValue = GWGetVmt(GBaseWindow_VMT, pObject)->KeyPress(pObject, usKeyCode, ulStatus);
		if(lReturnValue) {
			/* KeyPressがキーイベントを消費したのでループを抜ける	*/
			((GScreen*)pSelf)->pKeyPress = pObject;	/* KeyReleaseで使用するためにキーイベント	*/
			break;									/* を消費したオブジェクトを記憶する			*/
		}
		/* KeyPressがキーイベントを処理を拒否したので管理する親オブジェクトに対象変更	*/
		pObject = GWGetVmt(GBaseWindow_VMT, pObject)->GetParent(pObject);
	}

	/* オブジェクトリストの破棄	*/
	ClearGBaseWindowList(&pChildList);

	return lReturnValue;
}

/*
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.00    T.Sota      関数作成		（2002/07/27)
 *
 *						1.60('06.10.11)	K. Hara
 *							- PrekeyReleaseの実装が仕様通りに行われていなかったので
 *							  ロジックの見直しを実施
 */
void GScreen_KeyRelease(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	GBaseWindow *	pObject;
	GBaseWindow *	pEnableObject;
	GBaseWindowList	pChildList;
	void *			pvItem;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pObject = ((GScreen*)pSelf)->pFocus;

	/* 入力不可のオブジェクトが確認する */
	pEnableObject = pObject;
	while( pObject != NULL && pObject != pSelf ){
		if( GWGetVmt( GBaseWindow_VMT,pObject )->GetEnableStatus( pObject) == FALSE ){
			/* オブジェクトがキー処理を拒否したため管理する親オブジェクトに対象変更 */
			pObject = GWGetVmt( GBaseWindow_VMT,pObject )->GetParent( pObject );
			pEnableObject = pObject;
			continue;
		}
		pObject = GWGetVmt( GBaseWindow_VMT,pObject )->GetParent( pObject );
	}
	pObject = pEnableObject;

	/* 現在のオブジェクトから親を辿って以下のオブジェクトのリストを作成	*/
	/*	1.GUSERWINDOW(GPanel/GWindow/GSVFrane)							*/
	/*	2.GCONTROL(GButton/GLabel/etc.)									*/
	InitGBaseWindowList(&pChildList);	/* オブジェクトリスト初期化	*/
	while(pObject != NULL) {
		/* 自オブジェクト(GScreen)ならばループを抜ける	*/
		if(pObject == pSelf) {
			break;
		}

		/* GUSERWINDOWカテゴリおよびGCONTROLカテゴリのオブジェクトのみ	*/
		/* オブジェクトリストに追加する									*/
		if( ((pObject->usType & 0xF000) == GUSERWINDOW_BASE) ||
			((pObject->usType & 0xF000) == GCONTROL_BASE   )) {
			AddGBaseWindowList(&pChildList, pObject);
		}

		/* 親オブジェクトを取得	*/
		pObject = GWGetVmt(GBaseWindow_VMT, pObject)->GetParent(pObject);
	}

	/* オブジェクトリストを末尾(親に近いもの)から検索し、	*/
	/* 順番にPreKeyReleaseをコールする						*/
	if((pvItem = FindLastItemGBaseWindowList(&pChildList)) == NULL) {
		return;
	}
	while((pvItem = FindPrevItemGBaseWindowList(&pChildList, pvItem, &pObject)) != NULL) {
		if( NULL == pObject ){
			continue;
		}
		/* PreKeyReleaseハンドラをコール	*/
		if(!GWGetVmt(GBaseWindow_VMT, pObject)->PreKeyRelease(pObject, usKeyCode, ulStatus)) {
			/* PreKeyReleaseの戻り値がFALSEならばオブジェクトリストを破棄	*/
			/* して以降の処理を中断する										*/
			ClearGBaseWindowList(&pChildList);
			return;
		}
	}
	ClearGBaseWindowList(&pChildList);	/* オブジェクトリストの破棄	*/

	/* KeyPressでイベントを消費したオブジェクトを対象として	*/
	/* KeyReleaeをコールする								*/
	if(((GScreen *)pSelf)->pKeyPress != NULL) {
		/* KeyReleaseハンドラをコール		*/
		GWGetVmt(GBaseWindow_VMT, ((GScreen *)pSelf)->pKeyPress)->KeyRelease(((GScreen *)pSelf)->pKeyPress, usKeyCode, ulStatus);
		((GScreen *)pSelf)->pKeyPress = NULL;
	}

	return;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	NULL:		フォーカスなし
 *						NULL以外:	フォーカスを持っているオブジェクト
 *
 *	<description>	:	フォーカスのあたっているオブジェクトへのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow *GScreen_GetFocus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->pFocus;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usCharCode;	:文字コード
 *						(i)unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						フォーカスを持っているオブジェクトの文字入力処理
 *						を呼び出す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_Char( void *pSelf, unsigned short usCharCode, unsigned long ulStatus )
{
	GBaseWindow *pObject;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pObject = ((GScreen*)pSelf)->pFocus;
	if( pObject != NULL && pObject != pSelf){
		if( GWGetVmt( GBaseWindow_VMT,pObject )->GetEnableStatus( pObject) == TRUE ){
			GWGetVmt( GBaseWindow_VMT,pObject )->Char( pObject, usCharCode, ulStatus );
		}
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	ウィンドウ追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWindow *pWindow;	:追加するウィンドウオブジェクト
 *
 *	<return>		:	FALSE:追加失敗
 *						TRUE:追加成功
 *
 *	<description>	:	スクリーン上のフレームにウィンドウを追加する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GScreen_AddWindow( void *pSelf, GWindow *pWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef	_DISABLE_GLAYER_
	if( GWGetVmt( GScreen_VMT, pSelf)->GetLayerStatus( pSelf ) == TRUE ){
		long lIndex = 0;
		GBaseWindow *pChild = NULL;
		void *pvItem = NULL;
		GFrame *pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame(pSelf);
		GBaseWindowList *pWindowList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

		/* リストの検索位置を初期化 */
		if( (pvItem = FindFirstItemGBaseWindowList( pWindowList )) == NULL ){
			return FALSE;
		}

		/* リストの検索処理 */
		for( lIndex = 0; (pvItem = FindNextItemGBaseWindowList( pWindowList, pvItem, &pChild )) != NULL; lIndex++ ){
			if( GWGetVmt( GBaseWindow_VMT,pChild )->GetLayerID( pChild ) > GWGetVmt( GBaseWindow_VMT,pWindow )->GetLayerID( pWindow ) ){
				break;
			}
		}

		InsertGBaseWindowList( pWindowList, lIndex, (GBaseWindow*)pWindow );
	}
	else{
#endif/*_DISABLE_GLAYER_*/
		GWGetVmt( GFrame_VMT, GWGetVmt( GScreen_VMT, pSelf)->GetFrame( pSelf ) )->AddChild( &((GScreen*)pSelf)->gfFrame, (GBaseWindow*)pWindow );
#ifndef	_DISABLE_GLAYER_
	}
#endif/*_DISABLE_GLAYER_*/
	return TRUE;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	フレーム取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクリーンが管理するフレームへのポインタ
 *
 *	<description>	:	スクリーンが管理しているフレームのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GFrame *GScreen_GetFrame( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return &((GScreen*)pSelf)->gfFrame;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	描画コンテキスト取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	描画コンテキストへのポインタ
 *
 *	<description>	:	スクリーンが管理している描画コンテキストを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GWDC *GScreen_GetWDC( void *pSelf)
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->pDC;
}

void GScreen_SetPanelPlane(  void *pSelf, unsigned char ucIndex, unsigned char ucFlag )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( ucIndex >= GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){
		return;
	}
	((GScreen*)pSelf)->aucPanelPlane[ucIndex] = ucFlag;
}

unsigned char GScreen_GetPanelPlane( void *pSelf, unsigned char ucIndex )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( ucIndex >= GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){
		return 0;
	}
	return ((GScreen*)pSelf)->aucPanelPlane[ucIndex];
}

void GScreen_SetWindowPlane( void *pSelf, unsigned char ucIndex, unsigned char ucFlag )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( ucIndex >= GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){
		return;
	}
	((GScreen*)pSelf)->aucWindowPlane[ucIndex] = ucFlag;
}

unsigned char GScreen_GetWindowPlane( void *pSelf, unsigned char ucIndex )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( ucIndex >= GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){
		return 0;
	}
	return ((GScreen*)pSelf)->aucWindowPlane[ucIndex];
}

void GScreen_SetSystemStatus( void *pSelf, unsigned long ulSystem, short fStatus )
{
	if( fStatus == FALSE )
		((GScreen*)pSelf)->ulSystemStatus &= ~ulSystem;
	else
		((GScreen*)pSelf)->ulSystemStatus |= ulSystem;
}

short GScreen_GetSystemStatus( void *pSelf, unsigned long ulSystem )
{
	if( ( ((GScreen*)pSelf)->ulSystemStatus & ulSystem) == 0 )
		return FALSE;
	return TRUE;
}

void GScreen_SetExitStatus( void *pSelf, short fStatus )
{
	GWGetVmt( GScreen_VMT,GWGetScreen() )->SetSystemStatus( GWGetScreen(), GSCREEN_SYSTEM_EXIT, fStatus );
}

short GScreen_GetExitStatus( void *pSelf )
{
	return GWGetVmt( GScreen_VMT,GWGetScreen() )->GetSystemStatus( GWGetScreen(), GSCREEN_SYSTEM_EXIT );
}

short GScreen_DoModal( void *pSelf, GWindow *pWindow, long lLParam, long lUParam )
{
	short nRetValue=-1;
	GEventMessage msg;
	GBaseWindow *pOldModal=NULL;
	GBaseWindow *pOldFocus=NULL;
	GPanel *pPanel=NULL;

	pPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );

	GWGetVmt( GPanel_VMT, pPanel )->SetVisibleStatus( pPanel, TRUE );
	GWGetVmt( GWindow_VMT, pWindow )->SetVisibleStatus( pWindow, TRUE );

	pOldModal = ((GScreen*)pSelf)->pModal;
	((GScreen*)pSelf)->pModal = (GBaseWindow*)pWindow;

	pOldFocus = GWGetVmt( GScreen_VMT, pSelf )->GetFocus( pSelf );
	GWGetVmt( GScreen_VMT, pSelf )->ChangeFocus( pSelf, (GBaseWindow*)pWindow );

	((GScreen*)pSelf)->pOnLBPPanel = NULL;
#ifdef _ENABLE_RBUTTON_
	((GScreen*)pSelf)->pOnRBPPanel = NULL;
#endif /* _ENABLE_RBUTTON_ */
	GWGetVmt( GWindow_VMT, pWindow )->SetModalStatus( pWindow, TRUE );
	while( GWGetVmt( GScreen_VMT, pSelf )->GetExitStatus( pSelf) == FALSE && 
					GWGetVmt( GWindow_VMT, pWindow )->GetModalStatus( pWindow )){
		if( GEGetEvent( &msg,-1 ) == FALSE ){
			continue;
		}
		if( msg.ulMessage == GM_QUIT ){
			GWGetVmt( GScreen_VMT, pSelf )->SetExitStatus( pSelf,TRUE );
			break;
		}
		GWGetVmt( GScreen_VMT, pSelf )->DispatchMessage( pSelf, &msg );
	}

	nRetValue = GWGetVmt( GWindow_VMT, pWindow )->GetRetValue( pWindow );
	GWGetVmt( GScreen_VMT, pSelf )->ChangeFocus( pSelf, pOldFocus );
	GWGetVmt( GPanel_VMT, pPanel )->SetVisibleStatus( pPanel, FALSE );
	GWGetVmt( GWindow_VMT, pWindow )->SetVisibleStatus( pWindow, FALSE );
	
/* 	while( GWGetVmt( GScreen_VMT, pSelf )->GetExitStatus( pSelf ) == FALSE  */
/* 											&& GEGetEvent( &msg,0 ) == TRUE){ */
/* 		if( msg.usMessage == GM_QUIT ){ */
/* 			GWGetVmt( GScreen_VMT, pSelf )->SetExitStatus( pSelf, TRUE ); */
/* 			break; */
/* 		} */
/* 		GWGetVmt( GScreen_VMT, pSelf )->DispatchMessage( pSelf, &msg ); */
/* 	} */
	if( 	GWGetVmt( GScreen_VMT, GWGetScreen())->PrePaint( GWGetScreen(), ((GScreen*)pSelf)->pDC ) ){
		GWGetVmt( GScreen_VMT, GWGetScreen())->Paint( GWGetScreen(), ((GScreen*)pSelf)->pDC );
	}

	((GScreen*)pSelf)->pModal = pOldModal;
	return nRetValue;
}

void GScreen_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;

	GWGetVmt( GScreen_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_REDRAW, TRUE );
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		((GScreen*)pSelf)->fRefresh = TRUE;
		GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefresh, &grRefresh, fErase );
	}else{
		if( ((GScreen*)pSelf)->fRefresh == FALSE ){
			((GScreen*)pSelf)->fRefresh = TRUE;
			grRefresh = *pRefreshRect;
		}else{
			GRUnionRect( &((GScreen*)pSelf)->grRefresh, pRefreshRect, &grRefresh );
		}
		GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefresh, pRefreshRect, fErase );
	}
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	if( fErase != GW_REFRESH_BGNOERASE ){
		GWGetVmt( GScreen_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		((GScreen*)pSelf)->fRefresh = TRUE;
		GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
	}else{
		if( ((GScreen*)pSelf)->fRefresh == FALSE ){
			((GScreen*)pSelf)->fRefresh = TRUE;
			grRefresh = *pRefreshRect;
		}else{
			GRUnionRect( &((GScreen*)pSelf)->grRefresh, pRefreshRect, &grRefresh );
		}
	}
	((GScreen*)pSelf)->grRefresh = grRefresh;
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

	GESetEvent( GECreateEventMessage( GM_PAINT, pSelf, (long)((GScreen*)pSelf)->pDC, 0 ), TRUE );
}
/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレット使用状態の設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short nStatus;	:パレットの使用状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	パレットの使用状態を設定する。
 *						FALSEを設定した場合は未使用状態。
 *						TRUEを設定した場合は使用状態となる。
 */
void GScreen_SetPaletteStatus( void *pSelf, short nStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GWGetVmt( GScreen_VMT, pSelf)->GetStyleStatus( pSelf, GSCREEN_USE_PALETTE ) == nStatus ){
		return;
	}
#endif
	GWGetVmt( GScreen_VMT, pSelf)->SetStyleStatus( pSelf, GSCREEN_USE_PALETTE, nStatus );
	GWGetVmt( GScreen_VMT, pSelf)->SetSystemPalette( pSelf );

	/*  再描画要求発行 */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレット使用状態の取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						
 *	<return>		:	システムパレットの使用状態
 *						FALSE:未使用
 *						TRUE:使用
 *
 *	<description>	:	パレットの使用状態を取得する。
 */
short GScreen_GetPaletteStatus( void *pSelf )
{
	return GWGetVmt( GScreen_VMT, pSelf)->GetStyleStatus( pSelf, GSCREEN_USE_PALETTE );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレットリソースIDの設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usID;	:パレットリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットで使用するパレットリソースID
 *						を設定する。
 */
void GScreen_SetSystemPaletteID( void *pSelf, unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GScreen*)pSelf)->usSystemPaletteID == usID ){
		return;
	}
#endif
	((GScreen*)pSelf)->usSystemPaletteID = usID;
	GWGetVmt( GScreen_VMT, pSelf)->SetSystemPalette( pSelf );
}

/*
 *	<summary>		:	システムパレットリソースIDの取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						
 *	<return>		:	システムパレットリソースID
 *
 *	<description>	:	システムパレットでリソースパレットのIDを取得する。
 */
unsigned short GScreen_GetSystemPaletteID( void *pSelf )
{
	return ((GScreen*)pSelf)->usSystemPaletteID;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレット色数の設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usPaletteColors;	:システムパレットで使用する色数
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットで使用する色数を設定する。
 */
void GScreen_SetPaletteColors( void *pSelf, unsigned short usPaletteColors )
{
	((GScreen*)pSelf)->usPaletteColors = usPaletteColors;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレット色数の取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	システムパレットで使用する色数
 *
 *	<description>	:	システムパレットで使用する色数を取得する。
 */
unsigned short GScreen_GetPaletteColors( void *pSelf )
{
	return ((GScreen*)pSelf)->usPaletteColors;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	システムパレットの設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットの設定にしたがってシステムに
 *						パレットの設定を行う。パレットを使用しない場
 *						合はパレットの設定を行わずに終了する。色数が
 *						パレットリソースとシステムパレットの設定と異
 *						なる場合には、少ないほうの色数で設定する。
 */
void GScreen_SetSystemPalette( void *pSelf )
{
	unsigned short usColors;
	GPaletteHeader *pPalette;

	/*  パレットを使用するか確認 */
	if( GWGetVmt( GScreen_VMT, pSelf)->GetPaletteStatus( pSelf ) == FALSE )
	{
		/*  使用しないため終了 */
		return;
	}

	/*  パレットの取得とデータの確認 */
	pPalette = GRCLoadPalette( GWGetVmt( GScreen_VMT, pSelf)->GetSystemPaletteID( pSelf ) );
	if( pPalette == NULL ){
		return;
	}
	if( pPalette->pData == NULL ){
		return;
	}

	/*  システム色数とパレットの色数で小さいほうを選択 */
	usColors = (short)min( pPalette->usCnt, GWGetVmt( GScreen_VMT, pSelf)->GetPaletteColors( pSelf ) );

	/*  パレット登録 */
	GDSetPalette(  GWGetVmt( GWDC_VMT, ((GScreen*)pSelf)->pDC)->GetHGDRAW( ((GScreen*)pSelf)->pDC ), 0, usColors, pPalette->pData );

	/*  再描画要求発行 */
	GWGetVmt( GScreen_VMT, pSelf)->AddRefreshRect( pSelf, NULL, GW_REFRESH_BGERASE );
}

void GScreen_AddTimerObject( void *pSelf, GBaseWindow *pObject )
{
	GBaseWindow *pTimerObject;
	GBaseWindow *pNext;

	pTimerObject = ((GScreen*)pSelf)->pTimerObject;
	if( pTimerObject == NULL ){
		((GScreen*)pSelf)->pTimerObject = pObject;
		GWGetVmt( GBaseWindow_VMT, pObject)->SetPrevTimerObject( pObject, NULL );
		GWGetVmt( GBaseWindow_VMT, pObject)->SetNextTimerObject( pObject, NULL );
		return;
	}

	while( pTimerObject != NULL ){
		if( pTimerObject == pObject ){
			return;
		}
		pNext = GWGetVmt( GBaseWindow_VMT, pTimerObject)->GetNextTimerObject(pTimerObject);
		if( pNext == NULL ){
			GWGetVmt( GBaseWindow_VMT, pTimerObject)->SetNextTimerObject( pTimerObject, pObject );
			GWGetVmt( GBaseWindow_VMT, pObject)->SetPrevTimerObject( pObject, pTimerObject );
			GWGetVmt( GBaseWindow_VMT, pObject)->SetNextTimerObject( pObject, NULL );
			return;
		}
		pTimerObject = pNext;
	}
}

void GScreen_RemoveTimerObject( void *pSelf, GBaseWindow *pObject )
{
	GBaseWindow *pTimerObject;
	GBaseWindow *pPrev,*pNext;

	pTimerObject = ((GScreen*)pSelf)->pTimerObject;
	if( pTimerObject == NULL ){
		return;
	}

	if( pTimerObject == pObject ){
		pNext = GWGetVmt( GBaseWindow_VMT, pTimerObject)->GetNextTimerObject( pTimerObject );
		if( pNext ){
			GWGetVmt( GBaseWindow_VMT, pNext)->SetPrevTimerObject( pNext, NULL );
		}
		((GScreen*)pSelf)->pTimerObject = pNext;
		return;
	}

	while( pTimerObject != NULL ){
		pNext = GWGetVmt( GBaseWindow_VMT, pTimerObject)->GetNextTimerObject(pTimerObject);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pObject ){
			/*  引数オブジェクト修正 ILC >> */
			pPrev = GWGetVmt( GBaseWindow_VMT, pObject)->GetPrevTimerObject(pObject);
			pNext = GWGetVmt( GBaseWindow_VMT, pObject)->GetNextTimerObject(pObject);
			/*  引数オブジェクト修正 ILC >> */
			if( pNext )
			{
				GWGetVmt( GBaseWindow_VMT, pNext)->SetPrevTimerObject( pNext, pPrev );
			}
			if( pPrev ){
				GWGetVmt( GBaseWindow_VMT, pPrev)->SetNextTimerObject( pPrev, pNext );
			}
			return;
		}
		pTimerObject = pNext;
	}
}

void GScreen_Timer( void *pSelf, unsigned short nTimerID )
{
	GBaseWindow *pObject;

	switch( nTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			pObject = ((GScreen*)pSelf)->pTimerObject;
			while( pObject != NULL ){
				GWGetVmt( GBaseWindow_VMT, pObject)->Timer( pObject, nTimerID );
				GWGetVmt( GBaseWindow_VMT, pObject)->OnTimer( pObject, nTimerID );
				pObject = GWGetVmt( GBaseWindow_VMT, pObject)->GetNextTimerObject(pObject);
			}
			break;
	}
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	イベント検索処理方法設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i) unsigned char ucEventSearch;	:イベント検索方法
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクリーンオブジェクトがイベントサーチ処理を実施するときに
 *						参照する検索条件を設定する。
 *						検索条件には以下のものを指定できる。
 *						GSCREEN_EVENT_SEARCH_ACTIVE:アクティブなオブジェクトを検索
 *						GSCREEN_EVENT_SEARCH_ALL:全てのオブジェクトを検索
 */
void GScreen_SetEventSearchStatus( void *pSelf, unsigned char ucEventSearch )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GScreen*)pSelf)->ucEventSearch = ucEventSearch;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	イベント検索処理方法取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	イベント検索方法
 *						GSCREEN_EVENT_SEARCH_ACTIVE:アクティブなオブジェクトを検索
 *						GSCREEN_EVENT_SEARCH_ALL:全てのオブジェクトを検索
 *
 *	<description>	:	スクリーンオブジェクトがイベントサーチ処理を実施するときに
 *						参照する検索条件を取得する。
 */
unsigned char GScreen_GetEventSearchStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GScreen*)pSelf)->ucEventSearch;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	レイヤ使用状態の設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)short nStatus;	:レイヤの使用状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	レイヤの使用状態を設定する。
 *						FALSEを設定した場合は未使用状態。
 *						TRUEを設定した場合は使用状態となる。
 */
void GScreen_SetLayerStatus( void *pSelf, short nStatus )
{
	GWGetVmt( GScreen_VMT, pSelf )->SetStyleStatus( pSelf, GSCREEN_USE_LAYER, nStatus );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	レイヤ使用状態の取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	レイヤの使用状態
 *						FALSE:未使用
 *						TRUE:使用
 *
 *	<description>	:	レイヤの使用状態を取得する。
 */
short GScreen_GetLayerStatus( void *pSelf )
{
	return GWGetVmt( GScreen_VMT, pSelf )->GetStyleStatus( pSelf, GSCREEN_USE_LAYER );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_AddDirtyRectLayer(	void *pSelf, unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grRefresh;

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#ifdef _MULTI_DIRTY_RECT_
	if( usLayerID > 0 ){
		GWGetVmt( GScreen_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			GWGetVmt( GScreen_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
		}

		if( pRefreshRect == NULL ){
			((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
			((GScreen*)pSelf)->fRefresh = TRUE;
			GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
			GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
		}else{
			if( ((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] == FALSE ){
				((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
				((GScreen*)pSelf)->fRefresh = TRUE;
				grRefresh = *pRefreshRect;
			}else{
				GRUnionRect( &((GScreen*)pSelf)->grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
			}
			GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
		}
		((GScreen*)pSelf)->grRefreshLayer[usLayerID-1] = grRefresh;
	}else{
		for( usLayerID = 1; usLayerID <= ((GScreen*)pSelf)->usMaxLayer; usLayerID++ ){
			GWGetVmt( GScreen_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
			if( fErase != GW_REFRESH_BGNOERASE ){
				GWGetVmt( GScreen_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
			}

			if( pRefreshRect == NULL ){
				((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
				((GScreen*)pSelf)->fRefresh = TRUE;
				GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
				GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
			}else{
				if( ((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] == FALSE ){
					((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
					((GScreen*)pSelf)->fRefresh = TRUE;
					grRefresh = *pRefreshRect;
				}else{
					GRUnionRect( &((GScreen*)pSelf)->grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
				}
				GDRAddDirtyRect( &((GScreen*)pSelf)->gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
			}
			((GScreen*)pSelf)->grRefreshLayer[usLayerID-1] = grRefresh;
		}
	}
#else
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
	if( usLayerID > 0 ){
		GWGetVmt( GScreen_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			GWGetVmt( GScreen_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
		}

		if( pRefreshRect == NULL ){
			((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
			((GScreen*)pSelf)->fRefresh = TRUE;
			GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
		}else{
			if( ((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] == FALSE ){
				((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
				((GScreen*)pSelf)->fRefresh = TRUE;
				grRefresh = *pRefreshRect;
			}else{
				GRUnionRect( &((GScreen*)pSelf)->grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
			}
		}
		((GScreen*)pSelf)->grRefreshLayer[usLayerID-1] = grRefresh;
	}else{
		for( usLayerID = 1; usLayerID <= ((GScreen*)pSelf)->usMaxLayer; usLayerID++ ){
			GWGetVmt( GScreen_VMT, pSelf )->SetRedrawStatusLayer( pSelf, usLayerID, TRUE );
			if( fErase != GW_REFRESH_BGNOERASE ){
				GWGetVmt( GScreen_VMT, pSelf )->SetDrawForceStatusLayer( pSelf, usLayerID, TRUE );
			}

			if( pRefreshRect == NULL ){
				((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
				((GScreen*)pSelf)->fRefresh = TRUE;
				GWGetVmt( GScreen_VMT, pSelf )->GetBounds( pSelf, &grRefresh );
			}else{
				if( ((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] == FALSE ){
					((GScreen*)pSelf)->fRefreshLayer[usLayerID-1] = TRUE;
					((GScreen*)pSelf)->fRefresh = TRUE;
					grRefresh = *pRefreshRect;
				}else{
					GRUnionRect( &((GScreen*)pSelf)->grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
				}
			}
			((GScreen*)pSelf)->grRefreshLayer[usLayerID-1] = grRefresh;
		}
	}
/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#endif
/*  2004.08.17 mod by ILC GEN2ALL-43 << */


	GESetEvent( GECreateEventMessage( GM_PAINT, pSelf, (long)((GScreen*)pSelf)->pDC, 0 ), TRUE );
}
#endif /* _DISABLE_GLAYER_ */

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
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
void GScreen_SetFocusStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GScreen_VMT, pSelf )->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GScreen_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	透過ウィンドウの確認
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)GWindow* pWindow;	:ウィンドウへのポインタ
 *
 *	<return>		:	FALSE:非透過ウィンドウ
 *						TRUE:透過ウィンドウ
 *
 *	<description>	:	ウィンドウの背景が透過状態か確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GScreen_CheckTransparentWindow( void *pSelf, GWindow *pWindow )
{
	GPanel *pWindowPanel;				/* ウィンドウ内パネル		*/
	GRect grPanelBounds;				/* パネルのサイズ			*/
	GImage *pResImage = NULL;			/* リソース実体へのポインタ */
	GDesign *pDesign;
	short nTransparentWindow = FALSE;	/* 判定結果					*/

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pWindowPanel = GWGetVmt( GWindow_VMT, pWindow )->GetPanel( pWindow );
	if( pWindowPanel ){
		pDesign = GWGetVmt( GPanel_VMT, pWindowPanel )->GetBackGroundDesign( pWindowPanel );

		if ( pDesign ) {
			/* 透過ウィンドウが確認する	*/
			if( pDesign->gbBrush.nFillPattern == NO_DRAW ){
	
				if( pDesign->usImageID > 0 ){

					/* 背景イメージ実体を取得 */
					pResImage = GWGetVmt( GPanel_VMT, pWindowPanel )->GetPictureData( pWindowPanel );
					if( pResImage == NULL ){
						pResImage = GRCLoadImage( pDesign->usImageID );
					}

					if( pResImage ){
						/* イメージサイズとパネルサイズを確認 */
						int	nWidth;
						int	nHeight;
	
						/* ウィンドウ内のパネルサイズを取得 */
						GWGetVmt( GPanel_VMT, pWindowPanel )->GetBounds( pWindowPanel, &grPanelBounds );
						nWidth = grPanelBounds.nXmax - grPanelBounds.nXmin + 1;
						nHeight = grPanelBounds.nYmax - grPanelBounds.nYmin + 1;
	
						/* ウィンドウ背景イメージがパネルサイズより小さいか確認 */
						if( (pResImage->pImage->nWidth < nWidth) ||
							(pResImage->pImage->nHeight < nHeight) ){
							nTransparentWindow = TRUE;
						}
					}
				} else {
					nTransparentWindow = TRUE;
				}
			}
			
			/* 透過ウィンドウを初めて表示する際は上書きにする */
			if( pDesign->gbBrush.nFillPattern == REPLACE_AFTER_NO_DRAW ){
				pDesign->gbBrush.nFillPattern = NO_DRAW;
			}
		}

	}
	if( GWGetVmt( GWindow_VMT, pWindow )->GetStyleStatus( pWindow, GW_STYLE_ADVANCEDANIMATION ) == TRUE ){
		nTransparentWindow = TRUE;
	}

	return nTransparentWindow;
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
void GScreen_Active( void* pSelf )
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

	/* ウィンドウ管理しているフレームのActive呼び出し */
	GWGetVmt( GBaseWindow_VMT, 	GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf ) )->Active( GWGetVmt( GScreen_VMT, pSelf )->GetFrame( pSelf ) );

	/* パネルのActive呼び出し */
	if( ((GScreen*)pSelf)->pPanel ){
		GWGetVmt( GBaseWindow_VMT, ((GScreen*)pSelf)->pPanel )->Active( ((GScreen*)pSelf)->pPanel );
	}
}

void GScreen_AddBaseTimerControl( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GScreen*)pSelf)->nBaseTimerControl++;
	if( ((GScreen*)pSelf)->nBaseTimerStatus == FALSE ){
		GESetTimer( pSelf, GSCREEN_BASE_TIMER_ID, GWGetVmt( GScreen_VMT, pSelf )->GetBaseTimerInterval( pSelf ) );
		((GScreen*)pSelf)->nBaseTimerStatus = TRUE;
	}
}

void GScreen_RemoveBaseTimerControl( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GScreen*)pSelf)->nBaseTimerControl--;
	if( ((GScreen*)pSelf)->nBaseTimerControl == 0
		&& ((GScreen*)pSelf)->nBaseTimerStatus == TRUE ){
		GEKillTimer( pSelf, GSCREEN_BASE_TIMER_ID );
		((GScreen*)pSelf)->nBaseTimerStatus = FALSE;
	}
}

/* GUIデータベース対応 >> */
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新要求時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	
 *
 *	<return>		:	0固定
 *
 *	<description>	:	GUIデータベース更新要求時に呼び出される関数。
 *						GUIデータベース管理オブジェクトの更新処理の呼び出しと
 *						すべてのWindow、Panelへの更新通知処理を行う。
 *						
 */ 
long GScreen_OnRequestUpdataDB( void *pSelf, unsigned short usMessage, long lLParam, long lUParam )
{
	GBaseWindow *pChild;
	GFrame *pFrame;
	GPanel *pPanel;
	GBaseWindowList *pWindowList;
	void *pvItem;

	// オブジェクトの取得
	pFrame = GWGetVmt( GScreen_VMT, pSelf )->GetFrame(pSelf);
	pPanel = GWGetVmt( GScreen_VMT, pSelf )->GetPanel( pSelf );
	pWindowList = GWGetVmt( GFrame_VMT, pFrame )->GetChildList( pFrame );

	/* データベースの更新フラグの更新処理 */
	GWGetVmt( GDBChgMgr_VMT, ((GScreen*)pSelf)->pDBChgMgr )->UpdateProc( ((GScreen*)pSelf)->pDBChgMgr );
	
	/* スクリーンへのディスパッチ */
	GWGetVmt( GScreen_VMT, pSelf )->MessageProcedure( pSelf, GM_DB_NOTIFY_UPDATE, (long)((GScreen*)pSelf)->pDBChgMgr, lUParam );
	
	/* ウィンドウリストの検索位置を初期化 */
	if( ( pvItem = FindLastItemGBaseWindowList( pWindowList ) ) == NULL ){
		return -1;
	}

	/* ウィンドウリストの検索処理(再前面->再背面)*/
	while( (pvItem = FindPrevItemGBaseWindowList( pWindowList, pvItem, &pChild )) != NULL ){
		/* ウィンドウへのディスパッチ */
		GWGetVmt( GBaseWindow_VMT, pChild)->MessageProcedure( pChild, GM_DB_NOTIFY_UPDATE, (long)((GScreen*)pSelf)->pDBChgMgr, lUParam );
	}

	/* パネルへのディスパッチ */
	if( pPanel ){
		GWGetVmt( GPanel_VMT, pPanel)->MessageProcedure( pPanel, GM_DB_NOTIFY_UPDATE, (long)((GScreen*)pSelf)->pDBChgMgr, lUParam );
	}
	
	return 0;
}
/* GUIデータベース対応 << */

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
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
short GScreen_SetActiveCoordinate(void *pSelf, short nActive)
{
	GScreen *			pScreen = (GScreen *)pSelf;
	GFrame *			pFrame;
	GPanel *			pPanel;
	GBaseWindowList *	pWindowList;
	GBaseWindow *		pWindow;
	void *				pvItem;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
	if(nActive < 0 || nActive >= pScreen->nNumCoordinate) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 座標値番号を保持					*/
	pScreen->nActiveCoordinate = nActive;

	/* パネルオブジェクトを取得			*/
	pPanel = GWGetVmt(GScreen_VMT, pScreen)->GetPanel(pScreen);
	/* パネルに対して座標値変更を通知	*/
	GWGetVmt(GPanel_VMT, pPanel)->SetActiveCoordinate(pPanel, nActive);

	/* ウィンドウリストを取得			*/
	pFrame = GWGetVmt(GScreen_VMT, pScreen)->GetFrame(pScreen);
	pWindowList = GWGetVmt(GFrame_VMT, pFrame)->GetChildList(pFrame);
	/* ウィンドウリスト検索				*/
	pvItem = FindLastItemGBaseWindowList(pWindowList);
	if(pvItem != NULL) {
		while((pvItem = FindPrevItemGBaseWindowList(pWindowList, pvItem, &pWindow)) != NULL) {
			/* ウィンドウに対して座標値変更を通知	*/
			GWGetVmt(GWindow_VMT, pWindow)->SetActiveCoordinate(pWindow, nActive);
		}
	}

	/* 再描画要求発行					*/
	GWGetVmt(GScreen_VMT, pScreen)->AddRefreshRect(pScreen, NULL, GW_REFRESH_BGERASE);

	/* 正常終了		*/
	return TRUE;
}

/*
 *	<summary>		:	表示に使用されている座標値の取得
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
 *
 *	<return>		:	現在選択されている座標値の番号
 *						(0～NUM_MULTI_COORDINATE-1)が返る。
 *
 *	<description>	:	現在選択されている座標値の番号をスクリーン
 *						オブジェクトpSelf(pSelfはGScreen構造体に
 *						キャストして使用する)内のnActiveCoordinate
 *						より取得し、戻り値として返す。
 *
 *	<histroy>		:	2005.11.30	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GScreen_GetActiveCoordinate(void *pSelf)
{
	GScreen *	pScreen = (GScreen *)pSelf;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return 0;
	}
#endif/*CHECK_PARAMETER*/

	/* 座標値番号を取得		*/
	return pScreen->nActiveCoordinate;
}

/*
 *	<summary>		:	座標値の数を取得
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
 *
 *	<return>		:	座標値の数が返る
 *						(0～NUM_MULTI_COORDINATE-1)が返る。
 *
 *	<description>	:	当スクリーンで使用できる座標値の数を戻り値として返す。
 *
 *	<histroy>		:	2006.10.04	Ver.1.64.000	原
 *						  - 新規作成
 *
 */
short GScreen_GetNumCoordinate(void *pSelf)
{
	GScreen *	pScreen = (GScreen *)pSelf;

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return 0;
	}
#endif/*CHECK_PARAMETER*/

	/* 座標値数を取得		*/
	return pScreen->nNumCoordinate;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	複数画面出力の際の基本出力を指定する
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
 *						(i)short nBaseOutput;	基本出力先指定(0～15)
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	スクリーンオブジェクトに対して基本となる出力先を指定する。
 *						指定された出力先はオブジェクト内のメンバ変数nBaseOutput
 *						に保持される。
 *
 *						又、GDSetOutputSelect関数を呼出すことで、GDrawおよびGPI
 *						に対して設定値を通知する。
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GScreen_SetBaseOutput(void *pSelf, short nBaseOutput)
{
	GScreen *	pScreen;			/*				*/
	HGDRAW		hDraw;				/* 描画ハンドル	*/
	short		nResult = TRUE;		/* 戻り値		*/

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;	/* 引数不正		*/
	}
	if(nBaseOutput < 0 || nBaseOutput >= 16) {	/* @@@@@ 最大値16はどこかにdefineすべき!! @@@@@ */
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;	/* 引数不正		*/
	}
#endif/*CHECK_PARAMETER*/

	pScreen = (GScreen *)pSelf;
	if(pScreen->nBaseOutput != nBaseOutput) {
		/* パラメータで渡された出力先をユニークにする	*/
		GWGetVmt(GScreen_VMT, pScreen )->SetUniqueOutput(pScreen, nBaseOutput, TRUE );
		/* オブジェクトに設定値を保持		*/
		pScreen->nBaseOutput = nBaseOutput;
		/* 変更を反映						*/
		hDraw = GWGetVmt(GWDC_VMT, pScreen->pDC)->GetHGDRAW(pScreen->pDC);
		nResult = GDSetOutputSelect(hDraw, pScreen->nBaseOutput, pScreen->usUniqueOutput);
		/* 再描画要求発行					*/
		GWGetVmt(GScreen_VMT, pScreen)->AddRefreshRect(pScreen, NULL, GW_REFRESH_BGERASE);
	}

	return nResult;
}

/*
 *	<summary>		:	独自出力指定を変更する
 *
 *	<parameter>		:	(i)void *pSelf;			:自オブジェクトへのポインタ
 *						(i)short nOutput;		:出力先指定(0～15)
 *						(i)short nEnable;		:独自出力選択
 *													TRUE :独自出力する
 *													FALSE:独自出力しない
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	スクリーンオブジェクトに対して指定した出力先が独自出力
 *						するか否かを設定する。
 *						指定された出力先はオブジェクト内のメンバ変数
 *						usOutputSelectに保持される。
 *
 *						又、GDSetOutputSelect関数を呼出すことで、GDrawおよびGPI
 *						に対して設定値を通知する。
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *						  - 新規作成
 *
 */
short GScreen_SetUniqueOutput(void *pSelf, short nOutput, short nEnable)
{
	GScreen *	pScreen;			/*				*/
	HGDRAW		hDraw;				/* 描画ハンドル	*/
	short		nResult = TRUE;		/* 戻り値		*/
	unsigned short	usLastValue;	/* 前回値		*/

#ifdef	CHECK_PARAMETER
	if(pSelf == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;	/* 引数不正		*/
	}
	if(nOutput < 0 || nOutput >= 16) {	/* @@@@@ 最大値16はどこかにdefineすべき!! @@@@@ */
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;	/* 引数不正		*/
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	pScreen = (GScreen *)pSelf;
	usLastValue = pScreen->usUniqueOutput;

	if(nEnable) {
		/* イネーブルの場合		*/
		pScreen->usUniqueOutput |= (0x0001 << nOutput);				/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		pScreen->usUniqueOutput &= (0xFFFF^(0x0001 << nOutput));	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば設定反映＆再描画	*/
	if(usLastValue != pScreen->usUniqueOutput) {
		/* 変更を反映						*/
		hDraw = GWGetVmt(GWDC_VMT, pScreen->pDC)->GetHGDRAW(pScreen->pDC);
		nResult = GDSetOutputSelect(hDraw, pScreen->nBaseOutput, pScreen->usUniqueOutput);
		/* 再描画要求発行					*/
		GWGetVmt(GScreen_VMT, pScreen)->AddRefreshRect(pScreen, NULL, GW_REFRESH_BGERASE);
	}

	return nResult;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

unsigned long GScreen_GetBaseTimerInterval( void *pSelf )
{
	return ((GScreen*)pSelf)->ulBaseTimerInterval;
}

/*
 *	<summary>		:	カーソル効果を設定関数
 *
 *	<parameter>		:	(i)void *pSelf;			:自オブジェクトへのポインタ
 *						   usCursorType 
 *						   GSCREEN_CURSOR_TYPE_V2 0x00 縦2dot 
 *						   GSCREEN_CURSOR_TYPE_V1 0x01 縦1dot 
 *						   GSCREEN_CURSOR_TYPE_H2 0x02 横2dot 
 *						   GSCREEN_CURSOR_TYPE_H1 0x03 横1dot 
 *
 *
 *	<return>		:	
 *						
 *
 *	<description>	:	カーソル効果を設定関数
 *						
 *						
 *						
 *
 *						
 *						
 *
 *	<histroy>		:	2008/04/09 楊勇　新規作成 						
 *
 */
void GScreen_SetCursorType(void *pSelf ,unsigned char ucCursorType)
{
	((GScreen*)pSelf)->ucCursorType = ucCursorType;
}


/*
 *	<summary>		:	カーソル効果を取得関数
 *
 *	<parameter>		:	(i)void *pSelf;			:自オブジェクトへのポインタ
 *						
 *						
 *						
 *						
 *
 *	<return>		:	
 *						   GSCREEN_CURSOR_TYPE_V2 0x00 縦2dot 
 *						   GSCREEN_CURSOR_TYPE_V1 0x01 縦1dot 
 *						   GSCREEN_CURSOR_TYPE_H2 0x02 横2dot 
 *						   GSCREEN_CURSOR_TYPE_H1 0x03 横1dot 
 *	<description>	:	カーソル効果を取得関数
 *						
 *						
 *						
 *
 *						
 *						
 *
 *	<histroy>		:	2008/04/09 楊勇　新規作成 						
 *
 */
void GScreen_GetCursorType(void *pSelf,unsigned char* ucCursorType )
{
	*ucCursorType = ((GScreen*)pSelf)->ucCursorType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別設定処理
 *
 *	<parameter>		:	(o)void *pSelf;				:対象オブジェクト
 *						(i)unsigned char ucType;	:リリース動作種別
 *							GSCREEN_RELEASE_TYPE_NORMAL		通常動作
 *							GSCREEN_RELEASE_TYPE_OUTOFROUND	コントロール範囲外の時、特別処理	
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別のデフォルト設定を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GScreen_SetReleaseType (void *pSelf, unsigned char ucType)
{
	((GScreen*)pSelf)->ucReleaseType = ucType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別取得処理
 *
 *	<parameter>		:	(i)void *pSelf;				:対象オブジェクト
 *						(o)unsigned char* ucType;	:リリース動作種別
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別のデフォルトで設定の取得を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GScreen_GetReleaseType (void *pSelf, unsigned char *ucType )
{
	*ucType = ((GScreen*)pSelf)->ucReleaseType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタン押下受付コントロール設定
 *
 *	<parameter>		:	(i)void *pSelf;				:対象オブジェクト
 *						(i)GBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを設定する。
 */
void GScreen_SetLButtonPressObject(void *pSelf, GBaseWindow *pChild )
{
	((GScreen*)pSelf)->pLBPChild = pChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタン押下受付コントロール取得
 *
 *	<parameter>		:	(i)void *pSelf;				:対象オブジェクト
 *
 *	<return>		:	GBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを取得する。
 */
GBaseWindow* GScreen_GetLButtonPressObject( void *pSelf )
{
	return ((GScreen*)pSelf)->pLBPChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタン押下受付コントロール設定
 *
 *	<parameter>		:	(i)void *pSelf;				:対象オブジェクト
 *						(i)GBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを設定する。
 */
void GScreen_SetPrevLButtonPressObject(void *pSelf, GBaseWindow *pChild )
{
	((GScreen*)pSelf)->pPrevLBPChild = pChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	前回左マウスボタン押下受付コントロール取得
 *
 *	<parameter>		:	(i)void *pSelf;				:対象オブジェクト
 *
 *	<return>		:	GBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<description>	:	前回左マウスボタン押下処理を受け取ったコントロールを取得する。
 */
GBaseWindow* GScreen_GetPrevLButtonPressObject( void *pSelf )
{
	return ((GScreen*)pSelf)->pPrevLBPChild;
}

/*
 *	<histroy>		:  1.00    M.Oebesu	   関数作成		（2007/12/05)
 *
 *	<summary>		:	KeyPress状態オブジェクト変更
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GCBaseWindow *pObject;
 *										:KeyPress状態とするオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	KeyPressとなっているオブジェクを変更する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GScreen_ChangeKeyPressObject( void *pSelf, GBaseWindow *pObject )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
	}
#endif

	/* すでに設定されているか? */
	if( ((GScreen*)pSelf)->pKeyPress == pObject ){
		/* 設定されているので無処理 */
		return;
	}
	((GScreen*)pSelf)->pKeyPress = pObject;
}

/*
 *	<histroy>		:  1.00    M.Oebesu	   関数作成		（2007/12/05)
 *
 *	<summary>		:	KeyPress状態オブジェクト取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	NULL:		KeyPressオブジェクトなしなし
 *						NULL以外:	KeyPress状態のオブジェクト
 *
 *	<description>	:	KeyPress状態となっているオブジェクトへのポインタを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow *GScreen_GetKeyPressObject( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GScreen*)pSelf)->pKeyPress;
}
/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	DBChgMngオブジェクト取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	NULL:		GDBChgMngオブジェクトなし
 *						NULL以外:	GDBChgMngのオブジェクト
 *
 *	<description>	:	GDBChgMngオブジェクトへのポインタを取得する。
 *
 */
GDBChgMgr* GScreen_GetDBChgMgr(void *pSelf )
{
	return ((GScreen*)pSelf)->pDBChgMgr;
}
