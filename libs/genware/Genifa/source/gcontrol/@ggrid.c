#include <stdlib.h>
#include <string.h>
#include <ggrid.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GGrid用関数テーブル
 *
 *	<description>	:	GGridおよびその親クラスで定義している関数テーブル
 *						構造体である。GGridおよびその親クラスに関数を追加
 *						した場合、本テーブル構造体に追加する必要がある。
 */
static const GGrid_VMT vmt=
{
	/* GControl	>> */
	/* GBaseWindow	>> */
	GGrid_MessageProcedure,
	GGrid_CallBackMessageProcedure,
	GGrid_GetType,
	GGrid_GetID,
	GGrid_GetXPosition,
	GGrid_GetYPosition,
	GGrid_GetPosition,
	GGrid_GetWidth,
	GGrid_GetHeight,
	GGrid_GetSize,
	GGrid_SetBounds,
	GGrid_GetBounds,
	GGrid_CalcClientRect,
	GGrid_GetClientRect,
	GGrid_ClientToScreen,
	GGrid_GetStyle,
	GGrid_SetVisibleStatus,
	GGrid_GetVisibleStatus,
	GGrid_SetEnableStatus,
	GGrid_GetEnableStatus,
	GGrid_SetConsumableStatus,
	GGrid_GetConsumableStatus,
	GGrid_SetCaptionStatus,
	GGrid_GetCaptionStatus,
	GGrid_SetFocusStatus,
	GGrid_GetFocusStatus,
	GGrid_SetStyleStatus,
	GGrid_GetStyleStatus,
	GGrid_SetParent,
	GGrid_GetParent,
	GGrid_SetFocusInformation,
	GGrid_GetFocusInformation,
	GGrid_Create,
	GGrid_Delete,
	GGrid_ImportProperty,
	GGrid_ExportProperty,
	GGrid_Paint,
	GGrid_OnDraw,
	GGrid_OnNcDraw,
	GGrid_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GGrid_MouseMove,
	GGrid_OnMouseMove,
	GGrid_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GGrid_LButtonPress,
	GGrid_OnLButtonPress,
	GGrid_OnNcLButtonPress,
	GGrid_LButtonRelease,
	GGrid_OnLButtonRelease,
	GGrid_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GGrid_RButtonPress,
	GGrid_OnRButtonPress,
	GGrid_OnNcRButtonPress,
	GGrid_RButtonRelease,
	GGrid_OnRButtonRelease,
	GGrid_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GGrid_KeyPress,
	GGrid_KeyRelease,
	GGrid_SetFocus,
	GGrid_KillFocus,
	GGrid_Timer,
	GGrid_User,
	GGrid_Char,
	GGrid_Close,
	GGrid_DeleteChild,
	GGrid_SetMemorySpace,
	GGrid_GetMemorySpace,
	GGrid_SetDrawForceStatus,
	GGrid_GetDrawForceStatus,
	GGrid_SetRedrawStatus,
	GGrid_GetRedrawStatus,
	GGrid_ClearDrawStatus,
	GGrid_AddDirtyRect,
	GGrid_SetPrevTimerObject,
	GGrid_GetPrevTimerObject,
	GGrid_SetNextTimerObject,
	GGrid_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GGrid_AddDirtyRectLayer,
	GGrid_SetDrawForceStatusLayer,
	GGrid_GetDrawForceStatusLayer,
	GGrid_SetRedrawStatusLayer,
	GGrid_GetRedrawStatusLayer,
	GGrid_SetLayerID,
	GGrid_GetLayerID,
#endif /* _DISABLE_GLAYER_ */
	GGrid_HoldImageData,
	GGrid_GetImageData,
	GGrid_CleanImageData,
	GGrid_Active,
	GGrid_OnActive,
	GGrid_SetActiveStatus,
	GGrid_GetActiveStatus,

	GGrid_OnCreate,
	GGrid_PreDelete,
	GGrid_PreKeyPress,
	GGrid_PreKeyRelease,
	GGrid_OnUser,
	GGrid_PrePress,
	GGrid_PreRelease,
	GGrid_PrePaint,
	GGrid_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GGrid_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GGrid_OnUpdateDB,	/* GUIデータベース対応 */
	GGrid_IsMousePointInBounds,
	/* GBaseWindow	<< */

	GGrid_CallBackMessage,
	GGrid_SetPrevBlinkControl,
	GGrid_GetPrevBlinkControl,
	GGrid_SetNextBlinkControl,
	GGrid_GetNextBlinkControl,
	GGrid_SetBlinkStatus,
	GGrid_GetBlinkStatus,
	GGrid_SetBlinkEnableStatus,
	GGrid_GetBlinkEnableStatus,
	GGrid_StartCaptionBlink,
	GGrid_StopCaptionBlink,
	GGrid_SetBlinkType,
	GGrid_GetBlinkType,
	GGrid_SetPrevScrollControl,
	GGrid_GetPrevScrollControl,
	GGrid_SetNextScrollControl,
	GGrid_GetNextScrollControl,
	GGrid_StartCaptionScroll,
	GGrid_StopCaptionScroll,
	GGrid_PauseCaptionScroll,
	GGrid_RestartCaptionScroll,
	GGrid_SetCaptionScrollStatus,
	GGrid_GetCaptionScrollStatus,
	GGrid_IsCaptionOutOfBounds,
	GGrid_SetCaptionScrollDelayTime,
	GGrid_GetCaptionScrollDelayTime,
	GGrid_SetCaptionScrollRefreshTime,
	GGrid_GetCaptionScrollRefreshTime,
	GGrid_SetCaptionScrollMovementValue,
	GGrid_GetCaptionScrollMovementValue,
	GGrid_SetCaptionScrollStartPosition,
	GGrid_GetCaptionScrollStartPosition,
	GGrid_SetCaptionScrollPosition,
	GGrid_GetCaptionScrollPosition,
	GGrid_IsCaptionScrollFinish,
	GGrid_SetCaptionScrollEnable,
	GGrid_GetCaptionScrollEnable,
	GGrid_UpdateScroll,
	GGrid_DrawControl,
#if		(_USE_OUTPUT_SELECT_ != 0)
	GGrid_SetOutputSelect,
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

#ifndef __GDELETE_PROP_BORDER__
	GGrid_SetBorderID,
	GGrid_GetBorderID,
#endif/* __GDELETE_PROP_BORDER__ */
	GGrid_SetFontID,
	GGrid_GetFontID,
	GGrid_SetFocusEffect,
	GGrid_GetFocusEffect,
	GGrid_SetFocusBrush,
	GGrid_GetFocusBrush,
	GGrid_SetFocusTextColor,
	GGrid_GetFocusTextColor,
	GGrid_SetBrush,
	GGrid_GetBrush,
	GGrid_SetCaption,
	GGrid_GetCaption,
	GGrid_SetTextColor,
	GGrid_GetTextColor,
	GGrid_SetPenColor,
	GGrid_GetPenColor,
	GGrid_SetPenSize,
	GGrid_GetPenSize,
	GGrid_SetPenDash,
	GGrid_GetPenDash,
	GGrid_AddRow,
	GGrid_AddColumn,
	GGrid_InsertRow,
	GGrid_InsertColumn,
	GGrid_RemoveRow,
	GGrid_RemoveColumn,
	GGrid_GetRowNum,
	GGrid_GetColumnNum,
	GGrid_SetRowHeight,
	GGrid_GetRowHeight,
	GGrid_SetColumnWidth,
	GGrid_GetColumnWidth,
	GGrid_SetCellString,
	GGrid_GetCellString,
	GGrid_SetActiveCell,
	GGrid_GetActiveCell,
	GGrid_SetViewPosition,
	GGrid_GetViewPosition,
	GGrid_GetCellRect,
	GGrid_DrawCell,

	GGrid_AddRefreshRectCell,
	GGrid_CopyRows,
	GGrid_CopyColumns,
	GGrid_IsValidCell,
	GGrid_IsDrawCell,
	GGrid_RemoveAllCell,
	GGrid_CheckBGEraseStatus,
	GGrid_CheckBGEraseStatusCell,
	GGrid_PointToCellIndex,
	GGrid_CopyRow,
	GGrid_CopyColumn,
	GGrid_FreeEndRow,
	GGrid_FreeEndColumn
};

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成
 *
 *	<summary>		:	GGrid関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GGridオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GGrid_VMT *GWGetGGridVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GGridオブジェクトのメモリを確保し、初期化を実施する。
 */
GGrid* GWNewGGrid( void )
{
	unsigned char ucType,ucPlane;
	GGrid *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GGrid*)GMMemoryAlloc( ucType, ucPlane, sizeof(GGrid));
#ifdef CHECK_MEM
	if( pNewObject == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDMZeroClear( pNewObject, sizeof(GGrid) );

	GWInitGGrid( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GGrid* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GGridオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGGrid( GGrid*  pSelf )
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

	((GBaseWindow*)pSelf)->usType = GGRID;

	/* アクティブセル構造体を初期化 */
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevRow=-1;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevColumn=-1;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow=0;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn=0;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextRow=-1;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextColumn=-1;
	((GGrid*)pSelf)->m_nViewX = 0;
	((GGrid*)pSelf)->m_nViewY = 0;
	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCGridでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GClassMP( GGrid )
GInheritMP( GControl )

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						GGridではGM_CB_ONCHANGEACTIVECELLとGM_CB_ONDRAWCELLに
 *						対応している。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GClassCBMP( GGrid )
GEndClassCBMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
#ifndef __GDELETE_PROP_BORDER__
void GGrid_SetBorderID( void *pSelf, unsigned short usID )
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
	if( ((GGrid*)pSelf)->m_usBorderID == usID ){
		return;
	}
#endif

	((GGrid*)pSelf)->m_usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	GWGetVmt( GGrid_VMT, pSelf)->AddRefreshRect( pSelf, NULL, TRUE );
}
#endif/* __GDELETE_PROP_BORDER__ */
	
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
#ifndef __GDELETE_PROP_BORDER__
unsigned short GGrid_GetBorderID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GGrid*)pSelf)->m_usBorderID;
}
#endif/* __GDELETE_PROP_BORDER__ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GGrid_SetFontID( void *pSelf, unsigned short usID )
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
	if( ((GGrid*)pSelf)->m_usFontID == usID ){
		return;
	}
#endif
	((GGrid*)pSelf)->m_usFontID = usID;
	
	/* 再描画領域登録 */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 */
unsigned short GGrid_GetFontID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GGrid*)pSelf)->m_usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *						(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GGrid_SetCaption( void *pSelf, GCaption *gcCaption )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (gcCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GGrid*)pSelf)->m_gcCaption = *gcCaption;

	if(GWGetVmt( GGrid_VMT, pSelf )->GetCaptionStatus(pSelf) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	(i)void* pSelf;		オブジェクト
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 */
GCaption *GGrid_GetCaption( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return &((GGrid*)pSelf)->m_gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GridProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCGridオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGGridProperty*にキャストしている。
 *						引数にはGGridProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GGrid_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport )
{
	GGridProperty *pProperty;
	int i,j;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GWGetGControlVMT()->ImportProperty( (GControl*)pSelf, pImport ) == FALSE ) {
		return FALSE;
	}

	/* GGridPropertyにキャスト */
	pProperty = (GGridProperty*)pImport;

	((GGrid*)pSelf)->m_usRow = (unsigned short)pProperty->nRow;
	((GGrid*)pSelf)->m_usColumn = (unsigned short)pProperty->nColumn;

	((GGrid*)pSelf)->m_nRowHeight = (short*)GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_usRow * sizeof(short) );
#ifdef CHECK_MEM
	if(((GGrid*)pSelf)->m_nRowHeight==NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GGrid*)pSelf)->m_nColumnWidth = (short*)GMMemoryAlloc(((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_usColumn * sizeof(short) );
#ifdef CHECK_MEM
	if(((GGrid*)pSelf)->m_nColumnWidth==NULL)
	{
		int nCondition = 1;
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( i=0 ; i < ((GGrid*)pSelf)->m_usRow ; i++ )
	{
		((GGrid*)pSelf)->m_nRowHeight[i] = pProperty->nRowHeight;
	}
	for( i=0 ; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		((GGrid*)pSelf)->m_nColumnWidth[i] = pProperty->nColumnWidth;
	}

	((GGrid*)pSelf)->m_pszCellString = (GTCHAR***)GMMemoryAlloc(  ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_usColumn * sizeof(GTCHAR**) );
#ifdef CHECK_MEM
	if(((GGrid*)pSelf)->m_pszCellString==NULL)
	{
		int nCondition = 1;
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nColumnWidth );
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( i=0 ; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		((GGrid*)pSelf)->m_pszCellString[i] = (GTCHAR**)GMMemoryAlloc(  ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_usRow * sizeof(GTCHAR*) );
#ifdef CHECK_MEM
		if(((GGrid*)pSelf)->m_pszCellString[i]==NULL)
		{
			int nCondition = 1;
			int j;
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nColumnWidth );
			for(j = 0 ; j < i ; j++)
			{
				GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString[j] );
			}
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString );
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
/* 			return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
		}
#endif
	}
	
	for( i=0 ; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		for( j=0 ; j < ((GGrid*)pSelf)->m_usRow ; j++ )
		{
			((GGrid*)pSelf)->m_pszCellString[i][j] = NULL;
		}
	}

	memcpy( &((GGrid*)pSelf)->m_gbBrush, &pProperty->gbBrush, sizeof(GBrush) );
	memcpy( &((GGrid*)pSelf)->m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
	memcpy( &((GGrid*)pSelf)->m_gbFocus, &pProperty->gbFocus, sizeof(GBrush) );
	((GGrid*)pSelf)->m_gcFocusTextColor = pProperty->gcFocusTextColor;
	((GGrid*)pSelf)->m_ucFocusEffect = pProperty->ucFocusEffect;
	((GGrid*)pSelf)->m_gcPenColor = pProperty->gcPenColor;
	((GGrid*)pSelf)->m_usPenSize = pProperty->usPenSize;
	((GGrid*)pSelf)->m_usPenDash = pProperty->usPenDash;
	((GGrid*)pSelf)->m_usFontID = pProperty->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	((GGrid*)pSelf)->m_usBorderID = pProperty->usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)unsigned char ucFocusEffect;	
 *													:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_NON:			効果なし
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_TEXT_COLOR:	文字色を変える
 *							GFOCUS_EFFECT_BOTH_CHG_COLOR:	文字色、背景の両方を変える
 *						設定後、コントロールにフォーカスがある場合は
 *						アクティブなセルを再描画領域として登録する。
 */
void GGrid_SetFocusEffect( void *pSelf, unsigned char ucFocusEffect )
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
	if( ((GGrid*)pSelf)->m_ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif
	switch(ucFocusEffect)
	{
	case GFOCUS_EFFECT_CHG_COLOR:
	case GFOCUS_EFFECT_NON:
	case GFOCUS_EFFECT_TEXT_COLOR:
	case GFOCUS_EFFECT_BOTH_CHG_COLOR:
		((GGrid*)pSelf)->m_ucFocusEffect = ucFocusEffect;
		break;
	default:
		((GGrid*)pSelf)->m_ucFocusEffect = GFOCUS_EFFECT_NON;

	}

	if(GWGetVmt( GGrid_VMT, pSelf )->GetFocusStatus(pSelf) == TRUE)
	{
		if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn );
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GFOCUS_EFFECT_NON:			効果なし
 *						GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_TEXT_COLOR:	文字色を変える
 *						GFOCUS_EFFECT_BOTH_CHG_COLOR:	文字色、背景の両方を変える
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する
 */
unsigned char GGrid_GetFocusEffect( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_ucFocusEffect;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時ブラシの設定
 *
 *	<parameter>		:	(i)GBrush* pFocusBrush;
 *										:フォーカス時ブラシ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時ブラシの設定を変更する
 */
void GGrid_SetFocusBrush( void *pSelf, GBrush* pFocusBrush )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pFocusBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(memcmp(&((GGrid*)pSelf)->m_gbFocus, pFocusBrush, sizeof(GBrush)) == 0)
	{
		return;
	}
#endif

	memcpy( &((GGrid*)pSelf)->m_gbFocus, pFocusBrush, sizeof(GBrush) );

	if((((GGrid*)pSelf)->m_ucFocusEffect == GFOCUS_EFFECT_CHG_COLOR) ||
	   (((GGrid*)pSelf)->m_ucFocusEffect == GFOCUS_EFFECT_BOTH_CHG_COLOR))
	{
		if(GWGetVmt( GGrid_VMT, pSelf )->GetFocusStatus(pSelf) == TRUE)
		{
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
			{
				/* 再描画領域登録 */
				GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn );
			}
		}
	}

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時ブラシの取得
 *
 *	<parameter>		:	(o)GBrush* pFocusBrush;
 *										:フォーカス時ブラシ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時ブラシの設定を取得する
 */
short GGrid_GetFocusBrush( void *pSelf, GBrush* pFocusBrush )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pFocusBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pFocusBrush, &((GGrid*)pSelf)->m_gbFocus, sizeof(GBrush) );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時文字色の設定
 *
 *	<parameter>		:	(i)GColor gcTextColor;
 *										:フォーカス時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時文字色の設定を変更する
 */
void GGrid_SetFocusTextColor( void *pSelf, GColor gcTextColor )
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
	if(((GGrid*)pSelf)->m_gcFocusTextColor == gcTextColor)
	{
		return;
	}
#endif

	((GGrid*)pSelf)->m_gcFocusTextColor = gcTextColor;

	if((((GGrid*)pSelf)->m_ucFocusEffect == GFOCUS_EFFECT_TEXT_COLOR) ||
	   (((GGrid*)pSelf)->m_ucFocusEffect == GFOCUS_EFFECT_BOTH_CHG_COLOR))
	{
		if((GWGetVmt( GGrid_VMT, pSelf )->GetFocusStatus(pSelf)   == TRUE) &&
		   (GWGetVmt( GGrid_VMT, pSelf )->GetCaptionStatus(pSelf) == TRUE))
		{
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
			{
				/* 再描画領域登録 */
				GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn );
			}
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時文字色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス時文字色(GColor)
 *
 *	<description>	:	フォーカス時文字色の設定を取得する
 */
GColor GGrid_GetFocusTextColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_gcFocusTextColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時ブラシの設定
 *
 *	<parameter>		:	(i)GBrush* pBrush;
 *										:非フォーカス時ブラシ
 *
 *	<return>		:	なし
 *
 *	<description>	:	非フォーカス時ブラシの設定を変更する
 */
void GGrid_SetBrush( void *pSelf, GBrush* pBrush )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(memcmp(&((GGrid*)pSelf)->m_gbBrush, pBrush, sizeof(GBrush)) == 0)
	{
		return;
	}
#endif

	memcpy( &((GGrid*)pSelf)->m_gbBrush, pBrush, sizeof(GBrush) );
	/* 再描画領域登録 */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時ブラシの取得
 *
 *	<parameter>		:	(o)GBrush* pBrush;
 *										:非フォーカス時ブラシ
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	取得失敗
 *
 *	<description>	:	非フォーカス時ブラシの設定を取得する
 */
short GGrid_GetBrush( void *pSelf, GBrush *pBrush )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pBrush, &((GGrid*)pSelf)->m_gbBrush, sizeof(GBrush) );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時文字色の設定
 *
 *	<parameter>		:	(i)GColor gcTextColor;
 *										:非フォーカス時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	非フォーカス時文字色の設定を変更する
 */
void GGrid_SetTextColor( void *pSelf, GColor gcTextColor )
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
	if(((GGrid*)pSelf)->m_gcCaption.gcColor == gcTextColor)
	{
		return;
	}
#endif

	((GGrid*)pSelf)->m_gcCaption.gcColor = gcTextColor;

	if(GWGetVmt( GGrid_VMT, pSelf )->GetCaptionStatus(pSelf) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時文字色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	非フォーカス時文字色(GColor)
 *
 *	<description>	:	非フォーカス時文字色の設定を取得する
 */
GColor GGrid_GetTextColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_gcCaption.gcColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線色の設定
 *
 *	<parameter>		:	(i)GColor gcPenColor;
 *										:グリッド枠線色
 *										 NO_DRAWでグリッド枠線無し
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド枠線色の設定を変更する
 */
void GGrid_SetPenColor( void *pSelf, GColor gcPenColor )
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
	if(((GGrid*)pSelf)->m_gcPenColor == gcPenColor)
	{
		return;
	}
#endif

	((GGrid*)pSelf)->m_gcPenColor = gcPenColor;

	/* 再描画領域登録 */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線色(GColor)
 *
 *	<description>	:	グリッド枠線色の設定を取得する
 */
GColor GGrid_GetPenColor( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_gcPenColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線幅の設定
 *
 *	<parameter>		:	(i)unsigned short usPenSize;
 *										:グリッド枠線幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド枠線幅の設定を変更する
 */
void GGrid_SetPenSize( void *pSelf, unsigned short usPenSize )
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
	if(((GGrid*)pSelf)->m_usPenSize == usPenSize)
	{
		return;
	}
#endif

	((GGrid*)pSelf)->m_usPenSize = usPenSize;
	
	/* 再描画領域登録 */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線幅の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線幅
 *
 *	<description>	:	グリッド枠線幅の設定を取得する
 */
unsigned short GGrid_GetPenSize( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_usPenSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線パターンの設定
 *
 *	<parameter>		:	(i)unsigned short usPenDash;
 *										:グリッド枠線パターン
 *
 *	<return>		:	TRUE	:	設定成功
 *						FALSE	:	設定失敗
 *
 *	<description>	:	グリッド枠線パターンの設定を変更する
 */
short GGrid_SetPenDash( void *pSelf, unsigned short usPenDash )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if ( (usPenDash < 0) || (usPenDash > NUM_DASH_PATS)	)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ((GGrid*)pSelf)->m_usPenDash == usPenDash ){
		return FALSE;
	}
#endif
	((GGrid*)pSelf)->m_usPenDash = usPenDash;

	/* 再描画領域登録 */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);

	return TRUE;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線パターンの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線パターン
 *
 *	<description>	:	グリッド枠線パターンの設定を取得する
 */
unsigned short GGrid_GetPenDash( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_usPenDash;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの最終行に行を追加
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE	:	追加成功
 *						FALSE	:	追加失敗
 *
 *	<description>	:	グリッドの最終に行を追加する
 *
 */
short GGrid_AddRow( void *pSelf )
{
	int i;
	void* pWork;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 最大行数を超えると追加できない */
	if( ( ((GGrid*)pSelf)->m_usRow + 1 ) > GGRID_MAX_ROW_NUM ) {
		return FALSE;
	}

	/* pszCellString拡張 */
	for( i = 0; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
								 ( ((GGrid*)pSelf)->m_usRow + 1 ) * sizeof(GTCHAR*) );
#ifdef CHECK_MEM
		if( pWork == NULL ) {
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
/* 			return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
		}
#endif
		memcpy( pWork, ((GGrid*)pSelf)->m_pszCellString[i], ( ((GGrid*)pSelf)->m_usRow + 1 ) * sizeof(GTCHAR*) );
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString[i] );
		((GGrid*)pSelf)->m_pszCellString[i] = pWork;
	}
	for( i = 0; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		((GGrid*)pSelf)->m_pszCellString[i][((GGrid*)pSelf)->m_usRow] = NULL;
	}

	/* m_nRowHeight */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
								 ( ((GGrid*)pSelf)->m_usRow + 1 ) * sizeof(short) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	memcpy( pWork, ((GGrid*)pSelf)->m_nRowHeight,
		 ( ((GGrid*)pSelf)->m_usRow + 1 ) * sizeof(short) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
	((GGrid*)pSelf)->m_nRowHeight = pWork;
	((GGrid*)pSelf)->m_nRowHeight[((GGrid*)pSelf)->m_usRow] = ((GGrid*)pSelf)->m_nRowHeight[((GGrid*)pSelf)->m_usRow - 1];
	/* 新規作成した行の高さは一つ前のセル幅と同じになる */

	((GGrid*)pSelf)->m_nRowHeight[((GGrid*)pSelf)->m_usRow] = ((GGrid*)pSelf)->m_nRowHeight[((GGrid*)pSelf)->m_usRow - 1];

	((GGrid*)pSelf)->m_usRow++;
	
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, (short)(((GGrid*)pSelf)->m_usRow - 1), -1) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの最終列に列を追加
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE	:	追加成功
 *						FALSE	:	追加失敗
 *
 *	<description>	:	グリッドの最終に列を追加する
 *
 */
short GGrid_AddColumn( void *pSelf )
{
	int i;
	void* pWork;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 最大列数を超えると追加できない */
	if( ( ((GGrid*)pSelf)->m_usColumn + 1 ) > GGRID_MAX_COLUMN_NUM ) {
		return FALSE;
	}

	/* pszCellString拡張 */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							 ( ((GGrid*)pSelf)->m_usColumn + 1 ) * sizeof(GTCHAR**) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pWork, ((GGrid*)pSelf)->m_pszCellString, ( ((GGrid*)pSelf)->m_usColumn + 1 ) * sizeof(GTCHAR**) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
					((GGrid*)pSelf)->m_pszCellString );
	((GGrid*)pSelf)->m_pszCellString = pWork;

	pWork = NULL;

	/* 拡張した列に行を追加 */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
						 ( ((GGrid*)pSelf)->m_usRow + 1 ) * sizeof(GTCHAR*) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GGrid*)pSelf)->m_pszCellString[ ((GGrid*)pSelf)->m_usColumn ] = pWork;

	for( i = 0; i < ( ((GGrid*)pSelf)->m_usRow + 1 ) ; i++ )
	{
		((GGrid*)pSelf)->m_pszCellString[((GGrid*)pSelf)->m_usColumn][i] = NULL;
	}

	/* m_nColumnWidth拡張 */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							( ((GGrid*)pSelf)->m_usColumn + 1 ) * sizeof(short) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pWork, ((GGrid*)pSelf)->m_nColumnWidth,
		 ( ((GGrid*)pSelf)->m_usColumn ) * sizeof(short) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							((GGrid*)pSelf)->m_nColumnWidth );
	((GGrid*)pSelf)->m_nColumnWidth = pWork;

	/* 新規作成した列の幅は一つ前のセル幅と同じになる */
	((GGrid*)pSelf)->m_nColumnWidth[((GGrid*)pSelf)->m_usColumn] = ((GGrid*)pSelf)->m_nColumnWidth[((GGrid*)pSelf)->m_usColumn - 1];
	
	((GGrid*)pSelf)->m_usColumn++;

	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, (short)(((GGrid*)pSelf)->m_usColumn - 1)) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus(pSelf) );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意行に行を挿入
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *
 *	<return>		:	TRUE	:	挿入成功
 *						FALSE	:	挿入失敗
 *
 *	<description>	:	グリッドの任意行に行を挿入する
 *
 */
short GGrid_InsertRow( void *pSelf, unsigned short usRow )
{
	unsigned short usRange;
	short i;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	usRow = (unsigned short)((usRow < ((GGrid*)pSelf)->m_usRow) ? usRow : ((GGrid*)pSelf)->m_usRow);

	if( GWGetVmt( GGrid_VMT, pSelf )->AddRow( pSelf ) == FALSE ) {
		return FALSE;
	}
	
	usRange = (unsigned short)( ((GGrid*)pSelf)->m_usRow - usRow - 1 );
	if( GWGetVmt( GGrid_VMT, pSelf )->CopyRows( pSelf, usRow, (unsigned short)(usRow + 1), usRange ) == FALSE ) {
		return FALSE;
	}
	
	for( i = 0 ; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		((GGrid*)pSelf)->m_pszCellString[i][usRow] = NULL;
	} 
	
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, usRow, -1) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意列に列を挿入
 *
 *	<parameter>		:	(i)unsigned short usColumn		列番号
 *
 *	<return>		:	TRUE	:	挿入成功
 *						FALSE	:	挿入失敗
 *
 *	<description>	:	グリッドの任意列に列を挿入する
 *
 */
short GGrid_InsertColumn( void *pSelf, unsigned short usColumn )
{
	unsigned short usRange;
	short i;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	usColumn = (unsigned short)((usColumn < ((GGrid*)pSelf)->m_usColumn) ? usColumn : ((GGrid*)pSelf)->m_usColumn);

	if( GWGetVmt( GGrid_VMT, pSelf )->AddColumn( pSelf ) == FALSE ) {
		return FALSE;
	}
	usRange = (unsigned short)( ((GGrid*)pSelf)->m_usColumn - usColumn - 1 );
	if( GWGetVmt( GGrid_VMT, pSelf )->CopyColumns( pSelf, usColumn, (unsigned short)(usColumn + 1), usRange ) == FALSE ) {
		return FALSE;
	}

	for( i = 0 ; i < ((GGrid*)pSelf)->m_usRow ; i++ )
	{
		((GGrid*)pSelf)->m_pszCellString[usColumn][i] = NULL;
	} 

	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, usColumn) == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	行コピー
 *
 *	<parameter>		:	(i)unsigned short usRowCopyFrom	コピー元の行
 *						(i)unsigned short usRowCopyTo	コピー先の行
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	行のコピーを行う
 *
 */
short GGrid_CopyRow( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo )
{
	int i;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/* コピー前後の行が範囲外ならFALSEを返す */
	if( (GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRowCopyFrom, 0 ) == FALSE) ||
		(GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRowCopyTo,   0 ) == FALSE) )
		return FALSE;
	if( usRowCopyFrom == usRowCopyTo ) {
		return TRUE;
	}
	for( i = 0; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		/* 文字列コピー */
		((GGrid*)pSelf)->m_pszCellString[i][usRowCopyTo] = ((GGrid*)pSelf)->m_pszCellString[i][usRowCopyFrom];
	}
	/* 高さ情報コピー */
	((GGrid*)pSelf)->m_nRowHeight[usRowCopyTo] = ((GGrid*)pSelf)->m_nRowHeight[usRowCopyFrom];

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	列コピー
 *
 *	<parameter>		:	(i)unsigned short usColumnCopyFrom	コピー元の列
 *						(i)unsigned short usColumnCopyTo	コピー先の列
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	列のコピーを行う
 *
 */
short GGrid_CopyColumn( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( (GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, 0, usColumnCopyFrom ) == FALSE) ||
		(GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, 0, usColumnCopyTo   ) == FALSE) )
		return FALSE;
	if( usColumnCopyFrom == usColumnCopyTo ) {
		return TRUE;
	}
/* 	memcpy( ((GGrid*)pSelf)->m_pszCellString[usColumnCopyTo], ((GGrid*)pSelf)->m_pszCellString[usColumnCopyFrom], */
/* 			((GGrid*)pSelf)->m_usColumn * sizeof(GTCHAR**) ); */
	memcpy( ((GGrid*)pSelf)->m_pszCellString[usColumnCopyTo], ((GGrid*)pSelf)->m_pszCellString[usColumnCopyFrom],
			((GGrid*)pSelf)->m_usRow * sizeof(GTCHAR**) );
	/* 幅情報コピー */
	((GGrid*)pSelf)->m_nColumnWidth[usColumnCopyTo] = ((GGrid*)pSelf)->m_nColumnWidth[usColumnCopyFrom];
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	複数行コピー
 *
 *	<parameter>		:	(i)unsigned short usRowCopyFrom	コピー元の行
 *						(i)unsigned short usRowCopyTo	コピー先の行
 *						(i)unsigned short usRange		コピーする行数
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	複数行のコピーを行う
 *
 */
short GGrid_CopyRows( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo, unsigned short usRange )
{
	int i;
	short nRedrawFlag = FALSE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( (((GGrid*)pSelf)->m_usRow < ( usRowCopyFrom + usRange )) ||
		(((GGrid*)pSelf)->m_usRow < ( usRowCopyTo   + usRange ))) {
		return FALSE;
	}
	if( usRowCopyFrom == usRowCopyTo ) {
		return TRUE;
	}
	if( usRowCopyFrom > usRowCopyTo )
	{
		for( i = 0 ; i < usRange ; i++ )
		{
			GWGetVmt( GGrid_VMT, pSelf )->CopyRow( pSelf, (short)( usRowCopyFrom + i ), (short)( usRowCopyTo + i ) );
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, (short)(usRowCopyTo + i), -1) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}
	else
	{
		for( i = usRange - 1 ; i >= 0 ; i-- )
		{
			GWGetVmt( GGrid_VMT, pSelf )->CopyRow( pSelf, (short)( usRowCopyFrom + i ), (short)( usRowCopyTo + i ) );
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, (short)(usRowCopyTo + i), -1) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}

	if(nRedrawFlag == TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	複数列コピー
 *
 *	<parameter>		:	(i)unsigned short usColumnCopyFrom	コピー元の列
 *						(i)unsigned short usColumnCopyTo	コピー先の列
 *						(i)unsigned short usRange			コピーする列数
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	複数列のコピーを行う
 *
 */
short GGrid_CopyColumns( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo, unsigned short usRange )
{
	int i;
	short nRedrawFlag = FALSE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( (((GGrid*)pSelf)->m_usColumn < ( usColumnCopyFrom + usRange )) ||
		(((GGrid*)pSelf)->m_usColumn < ( usColumnCopyTo   + usRange ))) {
		return FALSE;
	}
	if( usColumnCopyFrom == usColumnCopyTo ) {
		return TRUE;
	}
	if( usColumnCopyFrom > usColumnCopyTo )
	{
		for( i = 0 ; i < usRange ; i++ )
		{
			GWGetVmt( GGrid_VMT, pSelf )->CopyColumn( pSelf, (short)( usColumnCopyFrom + i ), (short)( usColumnCopyTo + i ) );
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, (short)(usColumnCopyTo + i)) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}
	else
	{
		for( i = usRange - 1 ; i >= 0 ; i-- )
		{
			GWGetVmt( GGrid_VMT, pSelf )->CopyColumn( pSelf, (short)( usColumnCopyFrom + i ), (short)( usColumnCopyTo + i ) );
			if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, (short)(usColumnCopyTo + i)) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}

	if(nRedrawFlag == TRUE)	
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド行数の縮小
 *
 *	<parameter>		:	(i)unsigned short usRange			削除する行数
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッド行数を指定された分だけ減少させる
 *						usRange分削除すると行数が0になってしまう場合は削除せずFALSEを返す
 *
 */
    
short GGrid_FreeEndRow( void *pSelf, unsigned short usRange )
{
	int i;
	void* pWork;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(usRange >= ((GGrid*)pSelf)->m_usRow)	{
		return FALSE;
	}

	/* pszCellStringリサイズ */
	for( i = 0; i < ((GGrid*)pSelf)->m_usColumn ; i++ )
	{
		pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
								 ( ((GGrid*)pSelf)->m_usRow - usRange ) * sizeof(GTCHAR*) );
#ifdef CHECK_MEM
		if( pWork == NULL ) {
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
/* 			return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
		}
#endif
		memcpy( pWork, ((GGrid*)pSelf)->m_pszCellString[i], ( ((GGrid*)pSelf)->m_usRow - usRange ) * sizeof(GTCHAR*) );
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString[i] );
		((GGrid*)pSelf)->m_pszCellString[i] = pWork;
	}

	/* m_nRowHeightリサイズ */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							 ( ((GGrid*)pSelf)->m_usRow - usRange ) * sizeof(short) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pWork, ((GGrid*)pSelf)->m_nRowHeight,
		( ((GGrid*)pSelf)->m_usRow - usRange ) * sizeof(short) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
	((GGrid*)pSelf)->m_nRowHeight = pWork;

	((GGrid*)pSelf)->m_usRow = (unsigned short)( ((GGrid*)pSelf)->m_usRow - usRange );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド列数の縮小
 *
 *	<parameter>		:	(i)unsigned short usRange			削除する列数
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッド列数を指定された分だけ減少させる
  *						usRange分削除すると列数が0になってしまう場合は削除せずFALSEを返す
*
 */
short GGrid_FreeEndColumn( void *pSelf, unsigned short usRange )
{
	void* pWork;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(usRange >= ((GGrid*)pSelf)->m_usColumn) {
		return FALSE;
	}
	
	/* pszCellStringリサイズ */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							 ( ((GGrid*)pSelf)->m_usColumn - usRange ) * sizeof(GTCHAR**) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pWork, ((GGrid*)pSelf)->m_pszCellString, ( ((GGrid*)pSelf)->m_usColumn - usRange ) * sizeof(GTCHAR**) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
					((GGrid*)pSelf)->m_pszCellString );
	((GGrid*)pSelf)->m_pszCellString = pWork;

	/* m_nColumnWidthリサイズ */
	pWork = GMMemoryAlloc( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane,
							 ( ((GGrid*)pSelf)->m_usColumn - usRange ) * sizeof(short) );
#ifdef CHECK_MEM
	if( pWork == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	memcpy( pWork, ((GGrid*)pSelf)->m_nColumnWidth,
		( ((GGrid*)pSelf)->m_usColumn - usRange ) * sizeof(short) );
	GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nColumnWidth );
	((GGrid*)pSelf)->m_nColumnWidth = pWork;

	((GGrid*)pSelf)->m_usColumn = (unsigned short)( ((GGrid*)pSelf)->m_usColumn - usRange );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意行の行を削除
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッドの任意行の行を削除する
 *
 */
short GGrid_RemoveRow( void *pSelf, unsigned short usRow )
{
	unsigned short usRange;
	short nRefreshFlg;
	short nEndRow;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, 0 ) == FALSE) {
		return FALSE;
	}

	nEndRow = (short)(GWGetVmt( GGrid_VMT, pSelf )->GetRowNum( pSelf) - 1 );
	nRefreshFlg = GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, nEndRow, -1 );

	usRange = (unsigned short)( ((GGrid*)pSelf)->m_usRow - usRow - 1 );
	if( GWGetVmt( GGrid_VMT, pSelf )->CopyRows( pSelf, (unsigned short)(usRow + 1), usRow, usRange ) == FALSE ) {
		return FALSE;
	}
	if( GWGetVmt( GGrid_VMT, pSelf )->FreeEndRow( pSelf, 1 ) == FALSE ) {
		return FALSE;
	}
	if(nRefreshFlg==TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意列の列を削除
 *
 *	<parameter>		:	(i)unsigned short usColumn	列番号
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッドの任意列の列を削除する
 *
 */
short GGrid_RemoveColumn( void *pSelf, unsigned short usColumn )
{
	unsigned short usRange;
	short nRefreshFlg;
	short nEndColumn;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, 0, usColumn ) == FALSE) {
		return FALSE;
	}

	nEndColumn = (short)(GWGetVmt( GGrid_VMT, pSelf )->GetColumnNum( pSelf) - 1 );
	nRefreshFlg = GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, nEndColumn );

	usRange = (unsigned short)( ((GGrid*)pSelf)->m_usColumn - usColumn - 1 );
	if( GWGetVmt( GGrid_VMT, pSelf )->CopyColumns( pSelf, (unsigned short)(usColumn + 1), usColumn, usRange ) == FALSE ) {
		return FALSE;
	}
	if( GWGetVmt( GGrid_VMT, pSelf )->FreeEndColumn( pSelf, 1 ) == FALSE ) {
		return FALSE;
	}
	if(nRefreshFlg==TRUE)
	{
		/* 再描画領域登録 */
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの行数を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	行数
 *
 *	<description>	:	グリッドの行数を取得する
 *
 */
unsigned short GGrid_GetRowNum( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_usRow;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの列数を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	列数
 *
 *	<description>	:	グリッドの列数を取得する
 *
 */
unsigned short GGrid_GetColumnNum( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GGrid*)pSelf)->m_usColumn;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意行の高さを設定
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short nRowHeight	行の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド任意行の高さを設定する
 *
 */
short GGrid_SetRowHeight( void *pSelf, unsigned short usRow, short nRowHeight )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(((GGrid*)pSelf)->m_nRowHeight[usRow] == nRowHeight)
	{
		return FALSE;
	}
#endif

	if( nRowHeight > GGRID_MAX_ROW_HEIGHT ) {
		return FALSE;
	}
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, 0 ) == FALSE) {
		return FALSE;
	}

	((GGrid*)pSelf)->m_nRowHeight[usRow] = nRowHeight;
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, usRow, -1) == TRUE)
	{
		/* セルの高さを縮小(背面から強制描画) */
		if(nRowHeight < ((GGrid*)pSelf)->m_nRowHeight[usRow])
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
		}
		/* セルの高さを拡大(背面から描画するか判定する) */
		else
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意行の高さを取得
 *
 *	<parameter>		:	(i)unsigned short usRow		列番号
 *
 *	<return>		:	行の高さ
 *
 *	<description>	:	グリッド任意行の高さを取得する
 *
 */
short GGrid_GetRowHeight( void *pSelf, unsigned short usRow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, 0 ) == FALSE) {
		return 0;
	}
	return ((GGrid*)pSelf)->m_nRowHeight[usRow];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意列の幅を設定
 *
 *	<parameter>		:	(i)unsigned short usColumn		列番号
 *						(i)unsigned short nColumnWidth	列の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド任意列の幅を設定する
 *
 */
short GGrid_SetColumnWidth( void *pSelf, unsigned short usColumn, short nColumnWidth )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(((GGrid*)pSelf)->m_nColumnWidth[usColumn] == nColumnWidth)
	{
		return FALSE;
	}
#endif

	if( nColumnWidth > GGRID_MAX_COLUMN_WIDTH ) {
		return FALSE;
	}
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, 0, usColumn ) == FALSE) {
		return FALSE;
	}

	((GGrid*)pSelf)->m_nColumnWidth[usColumn] = nColumnWidth;
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, -1, usColumn) == TRUE)
	{
		/* セルの幅を縮小(背面から強制描画) */
		if(nColumnWidth < ((GGrid*)pSelf)->m_nColumnWidth[usColumn])
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
		}
		/* セルの幅を拡大(背面から描画するか判定する) */
		else
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意列の幅を取得
 *
 *	<parameter>		:	列番号
 *
 *	<return>		:	列の幅
 *
 *	<description>	:	グリッド任意列の幅を取得する
 *						取得失敗時はFALSEまたは0を返す。
 *
 */
short GGrid_GetColumnWidth( void *pSelf, unsigned short usColumn )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, 0, usColumn ) == FALSE) {
		return 0;
	}
	return ((GGrid*)pSelf)->m_nColumnWidth[usColumn];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの文字列バッファ設定
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *						(i)GTCHAR* pszString		文字列バッファへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	セルの文字列バッファを設定する
 *
 */
short GGrid_SetCellString( void *pSelf, unsigned short usRow, unsigned short usColumn, GTCHAR* pszString )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return FALSE;
	}
	((GGrid*)pSelf)->m_pszCellString[usColumn][usRow] = pszString;

	
	if(GWGetVmt( GGrid_VMT, pSelf )->GetCaptionStatus(pSelf) == TRUE)
	{
		if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, usRow, usColumn) == TRUE)
		{
			/* 再描画領域登録 */
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, usRow, usColumn );
		}
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの文字列バッファ取得
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *
 *	<return>		:	文字列バッファへのポインタ(GTCHAR*)
 *
 *	<description>	:	セルの文字列バッファを取得する
 *
 */
GTCHAR* GGrid_GetCellString( void *pSelf, unsigned short usRow, unsigned short usColumn )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return NULL;
	}
	return ((GGrid*)pSelf)->m_pszCellString[usColumn][usRow];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブセル設定
 *
 *	<parameter>		:	(i)unsigned short usColumn		行番号
 *						(i)unsigned short nColumnWidth	行の高さ
 *
 *	<return>		:	TRUE:移動(またはコールバック関数によるキャンセル)
 *					:	FALSE:移動失敗
 *
 *	<description>	:	アクティブセル設定を変更する
 *						OnChangeActiveCellコールバックが発生し、
 *						戻り値がTRUEでない時はセル移動をキャンセルする
 *
 */
short GGrid_SetActiveCell( void *pSelf, unsigned short usRow, unsigned short usColumn )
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

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if((((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextRow    == usRow   ) &&
	   (((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextColumn == usColumn))
	{
		return FALSE;
	}
#endif

	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return FALSE;
	}

	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextRow = usRow;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextColumn = usColumn;

	lRet = GWGetVmt( GGrid_VMT, pSelf )->CallBackMessage( pSelf, GM_CB_ONCHANGEACTIVECELL, (long)( &((GGrid*)pSelf)->m_gaciAvtiveCellInfo ), (long) GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() ) );
	if(lRet == FALSE) {
		return TRUE;
	}
	
	/* アクティブセル構造体を更新 */
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevRow = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevColumn = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextRow;
	((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nNextColumn;

	if(GWGetVmt( GGrid_VMT, pSelf )->GetFocusStatus(pSelf) == TRUE)
	{
		/* 移動前セルを再描画領域に登録 */
		if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevColumn) == TRUE)
		{
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nPrevColumn );
		}
		/* 移動後セルを再描画領域に登録 */
		if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
		{
			GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow, ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブセル取得
 *
 *	<parameter>		:	(o)unsigned short *usColumn		行番号
 *						(o)unsigned short *nColumnWidth	行の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	アクティブセル設定を取得する
 *
 */
void GGrid_GetActiveCell( void *pSelf, unsigned short* usRow, unsigned short* usColumn )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (usRow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (usColumn == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	*usRow = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow;
	*usColumn = ((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置設定
 *
 *	<parameter>		:	(i)GPoint *pPosition;	:表示原点位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッドコントロールの表示原点位置を設定する。
 */
void GGrid_SetViewPosition( void *pSelf, GPoint* pPosition )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if((((GGrid*)pSelf)->m_nViewX == pPosition->nX) && (((GGrid*)pSelf)->m_nViewY == pPosition->nY))
	{
		return;
	}
#endif

	/*  X座標の設定 */
	((GGrid*)pSelf)->m_nViewX = pPosition->nX;

	/*  Y座標の設定 */
	((GGrid*)pSelf)->m_nViewY = pPosition->nY;

	/* 再描画領域登録 */
	/* GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatus( pSelf ) ); */
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置取得
 *
 *	<parameter>		:	(o)GPoint *pPosition;	:表示原点位置を格納する変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッドコントロールの表示原点位置を取得する。
 */
void GGrid_GetViewPosition( void *pSelf, GPoint* pPosition )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pPosition->nX = ((GGrid*)pSelf)->m_nViewX;
	pPosition->nY = ((GGrid*)pSelf)->m_nViewY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コントロール左上を原点とするセル矩形領域を取得する
 *
 *	<parameter>		:	(o)GRect* pCellRect;	:セル矩形領域へのポインタ
 *						(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	取得失敗
 *
 *	<description>	:	グリッドコントロールの表示原点位置を取得する。
 */
short GGrid_GetCellRect( void *pSelf, GRect* pCellRect, unsigned short usRow, unsigned short usColumn )
{
	short i;
	short nSum;
	short nPenSize;
	short nBorderSize;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pCellRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return FALSE;
	}

	nSum = 0;
	for(i = 0; i < usColumn ; i++)
	{
		nSum = (short)( nSum + GWGetVmt( GGrid_VMT, pSelf )->GetColumnWidth( pSelf, i ) );
	}
	pCellRect->nXmin = (short)( nSum - ((GGrid*)pSelf)->m_nViewX );

	nSum = 0;
	for(i = 0; i < usRow ; i++)
	{
		nSum = (short)( nSum + GWGetVmt( GGrid_VMT, pSelf )->GetRowHeight( pSelf, i ) );
	}
	pCellRect->nYmin = (short)( nSum - ((GGrid*)pSelf)->m_nViewY );
	
	/* ペンサイズ依存のY座標オフセット算出 */
	if(GWGetVmt( GGrid_VMT, pSelf )->GetPenColor( pSelf ) == NO_DRAW_COLOR)
	{
		nPenSize = 0;
	}
	else
	{
		nPenSize = GWGetVmt( GGrid_VMT, pSelf )->GetPenSize( pSelf );
	}

#ifndef __GDELETE_PROP_BORDER__
	/* 矩形サイズ依存のX/Yオフセット算出 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	nBorderSize = GRCLoadBorder( GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
									((GBaseWindow*)pSelf)->usLayerID,
									GWGetVmt( GGrid_VMT, pSelf )->GetBorderID( pSelf ) )->nSize;
#else /* _DISABLE_GLAYER_ */
	nBorderSize = GRCLoadBorder( 1, 1,GWGetVmt( GGrid_VMT, pSelf )->GetBorderID( pSelf ) )->nSize;

#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	nBorderSize = 0;
#endif/* __GDELETE_PROP_BORDER__ */

	/* セル矩形領域確定 */
	pCellRect->nXmin = (short)( pCellRect->nXmin + nBorderSize );
	pCellRect->nYmin = (short)( pCellRect->nYmin + nBorderSize + nPenSize );
	pCellRect->nXmax = (short)( pCellRect->nXmin + GWGetVmt( GGrid_VMT, pSelf )->GetColumnWidth( pSelf, usColumn ) - 1 );
	pCellRect->nYmax = (short)( pCellRect->nYmin + GWGetVmt( GGrid_VMT, pSelf )->GetRowHeight( pSelf, usRow ) - 1 );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの描画
 *
 *	<parameter>		:	(i)GCWDC *pDC:				描画コンテキスト
 *						(i)unsigned short usRow:	行番号
 *						(i)unsigned short usColumn:	列番号
 *
 *	<return>		:	TRUE	:	描画成功
 *						FALSE	:	描画失敗
 *
 *	<description>	:	セルを描画する。
 */
long  GGrid_DrawCell( void *pSelf, GWDC *pDC, unsigned short usRow, unsigned short usColumn )
{
	HGDRAW hDraw;
	GRect grClient;		/* クライアント矩形 		*/
	GRect grClipBak;
	GPoint gpLocalOriginOffset;
	GPoint gpCtrlOrign;
	HGFONT hFont;
	unsigned short usActRow,usActColumn;
	GCaption gcCaption;
	GTCHAR *pszStr;
	short nPenSizeOffsetX;
	short nPenSizeOffsetY;
	long lRet;
	short nFocusStatus;
	short nRet;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return FALSE;
	}

	/* 描画ハンドル取出 */
	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );

	/*フォーカスセルの取得*/
	GWGetVmt( GGrid_VMT, pSelf )->GetActiveCell( pSelf, &usActRow, &usActColumn );


	/* セル領域取得 */
	GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &grClient, usRow, usColumn );

	/* 原点座標をセル原点に移動 */
	GWGetVmt( GGrid_VMT, pSelf )->GetPosition( pSelf, &gpCtrlOrign );
	gpLocalOriginOffset.nX = (short)( -grClient.nXmin );
	gpLocalOriginOffset.nY = (short)( -grClient.nYmin );
	GDOffsetLocalOrigin( hDraw, &gpLocalOriginOffset );

	/* クライアント座標を描画原点までオフセット */
	GROffsetRect( &grClient, (short)(-grClient.nXmin), (short)(-grClient.nYmin) );

	/* セル単位でクリッピング */
	nRet=GDInceptClipRect( hDraw, &grClient, &grClipBak );
	/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya >> */
	if(nRet==FALSE)
	{
		/*  原点座標を元に戻す */
		gpLocalOriginOffset.nX = (short)(-gpLocalOriginOffset.nX);
		gpLocalOriginOffset.nY = (short)(-gpLocalOriginOffset.nY);
		GDOffsetLocalOrigin( hDraw, &gpLocalOriginOffset );

		return TRUE;
	}
	/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya << */

	/*----------------------------------------------------------------------*/
	/* セル内描画処理													>>	*/
	/*----------------------------------------------------------------------*/

	lRet = GWGetVmt( GGrid_VMT, pSelf )->CallBackMessage( pSelf, GM_CB_ONDRAWCELL, (long) GWGetVmt( GScreen_VMT, GWGetScreen() )->GetWDC( GWGetScreen() ),	GGrid_MakeParamFromIndex(usRow,usColumn) );
	if(lRet != FALSE)
	{

		/* フォーカス状態取得 */
		if( (usRow == usActRow) && (usColumn == usActColumn) &&
		( GWGetVmt( GGrid_VMT, pSelf)->GetFocusStatus(pSelf) == TRUE ) )
		{
			nFocusStatus = TRUE;
		}
		else
		{
			nFocusStatus = FALSE;
		}

		/*フォーカス時の処理分岐*/
		if( (nFocusStatus == TRUE) &&
			( ( GWGetVmt( GGrid_VMT, pSelf )->GetFocusEffect(pSelf) == GFOCUS_EFFECT_CHG_COLOR)
			|| ( GWGetVmt( GGrid_VMT, pSelf )->GetFocusEffect(pSelf) == GFOCUS_EFFECT_BOTH_CHG_COLOR) ) )
		{
			GDSetBrush( hDraw, &((GGrid*)pSelf)->m_gbFocus );
		}
		else
		{
			GDSetBrush( hDraw, &((GGrid*)pSelf)->m_gbBrush );
		}
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDDrawRect( hDraw, &grClient );
		
		GDSetPenColor( hDraw, ((GGrid*)pSelf)->m_gcPenColor );
		GDSetPenDash( hDraw, ((GGrid*)pSelf)->m_usPenDash );
		GDSetPenSize( hDraw, ((GGrid*)pSelf)->m_usPenSize, ((GGrid*)pSelf)->m_usPenSize );

		if( (GWGetVmt( GGrid_VMT, pSelf)->GetCaptionStatus( pSelf ) == TRUE) &&
			((pszStr = GWGetVmt( GGrid_VMT, pSelf )->GetCellString( pSelf, usRow, usColumn )) != NULL) )
		{
			memcpy( &gcCaption, &((GGrid*)pSelf)->m_gcCaption, sizeof(GCaption) );
			/*フォーカス時の処理分岐*/
			if( (nFocusStatus == TRUE) &&
				( ( GWGetVmt( GGrid_VMT, pSelf )->GetFocusEffect(pSelf) == GFOCUS_EFFECT_TEXT_COLOR)
				|| ( GWGetVmt( GGrid_VMT, pSelf )->GetFocusEffect(pSelf) == GFOCUS_EFFECT_BOTH_CHG_COLOR) ) )
			{
				gcCaption.gcColor = ((GGrid*)pSelf)->m_gcFocusTextColor;
			}
			hFont = GDSetSimpleFontResource( hDraw, GWGetVmt( GGrid_VMT, pSelf )->GetFontID( pSelf ) );
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			GDDrawCaptionString( hDraw, &grClient, &gcCaption, pszStr );
			GFReleaseFont( hFont );
		}

		nPenSizeOffsetX = (short)( (GWGetVmt( GGrid_VMT, pSelf )->GetPenSize( pSelf )) / 2);
		nPenSizeOffsetY = (short)( (GWGetVmt( GGrid_VMT, pSelf )->GetPenSize( pSelf ) + 1 ) / 2 - 0.5);

		/* セル内に罫線描画(縦) */
		GDMoveTo( hDraw, (short)(grClient.nXmin + nPenSizeOffsetX), grClient.nYmin );
		GDLineTo( hDraw, (short)(grClient.nXmin + nPenSizeOffsetX), grClient.nYmax );

		/* セル内に罫線描画(横) */
		GDMoveTo( hDraw, grClient.nXmin, (short)(grClient.nYmax - nPenSizeOffsetY) );
		GDLineTo( hDraw, grClient.nXmax, (short)(grClient.nYmax - nPenSizeOffsetY) );

	}

	/*----------------------------------------------------------------------*/
	/* セル内描画処理													<<	*/
	/*----------------------------------------------------------------------*/

	/*  クリッピングを元に戻す */
	GDSetClipRect( hDraw, &grClipBak );

	/*  原点座標を元に戻す */
	gpLocalOriginOffset.nX = (short)(-gpLocalOriginOffset.nX);
	gpLocalOriginOffset.nY = (short)(-gpLocalOriginOffset.nY);
	GDOffsetLocalOrigin( hDraw, &gpLocalOriginOffset );


	return TRUE;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCGridオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GGrid_DrawControl(  void * pSelf, GWDC *pDC )
{
	GRect grClient;		/* クライアント矩形 		*/
	GRect grInside;		/* 立体枠を除いた矩形		*/
	GRect grClipBack;	/* クリッピングエリア保存用 */
	HGDRAW hDraw;
	GRect grStartCell;
	GRect grEndCell;
	GPoint gptPoint;
	unsigned short usStartRow,usStartCol,usEndRow,usEndCol;
	short nPenSizeOffset;
	unsigned short i,j;
	short nRet;

#ifdef CHECK_PARAMETER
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
#endif

	/* 描画ハンドル取出 */
	hDraw = GWGetVmt( GWDC_VMT, pDC )->GetHGDRAW( pDC );

	/* クライアント領域取得 */
	GWGetVmt( GGrid_VMT, pSelf )->GetClientRect( pSelf, &grClient );

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠の描画 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, 
							&grInside, 
							GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
							((GBaseWindow*)pSelf)->usLayerID,
							((GGrid*)pSelf)->m_usBorderID, FALSE );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( hDraw, &grClient, 
							&grInside, 1, 1, ((GGrid*)pSelf)->m_usBorderID, FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	grInside = grClient;
#endif/* __GDELETE_PROP_BORDER__ */

	GDSetPenColor( hDraw, ((GGrid*)pSelf)->m_gcPenColor );
	GDSetPenDash( hDraw, ((GGrid*)pSelf)->m_usPenDash );
	GDSetPenSize( hDraw, ((GGrid*)pSelf)->m_usPenSize, ((GGrid*)pSelf)->m_usPenSize );
	
	nRet=GDInceptClipRect( hDraw, &grInside, &grClipBack );
	if( nRet == FALSE)
	{
		return;
	}

	/* 始点セル情報の取得 */
	GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &grStartCell, 0, 0 );
	GROffsetRect( &grStartCell, 0, (short)( -((GGrid*)pSelf)->m_usPenSize ) );

	/* 末尾セルの情報取得 */
	GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &grEndCell, (unsigned short)( ((GGrid*)pSelf)->m_usRow - 1 ), (unsigned short)( ((GGrid*)pSelf)->m_usColumn - 1 ) );
	nPenSizeOffset = (short)( ((GGrid*)pSelf)->m_usPenSize / 2 );

	/* 上辺描画 */
	GDMoveTo( hDraw, grStartCell.nXmin, (short)(grStartCell.nYmin + nPenSizeOffset ) );
	GDLineTo( hDraw, (short)(grEndCell.nXmax) , (short)(grStartCell.nYmin + nPenSizeOffset ) );

	/* 右辺描画 */
	GDMoveTo( hDraw, (short)(grEndCell.nXmax + nPenSizeOffset + 1 ), grStartCell.nYmin);
	GDLineTo( hDraw, (short)(grEndCell.nXmax + nPenSizeOffset + 1 ), (short)( grEndCell.nYmax ) );

	/* 描画範囲外のチェック */
	if((GWGetVmt(GGrid_VMT, pSelf)->GetWidth(pSelf)  < (-1 * ((GGrid*)pSelf)->m_nViewX)) ||
	   (GWGetVmt(GGrid_VMT, pSelf)->GetHeight(pSelf) < (-1 * ((GGrid*)pSelf)->m_nViewY)) ||
	   (grEndCell.nXmax < 0) ||
	   (grEndCell.nYmax < 0))
	{
		return;
	}

	gptPoint.nX	= (short)(grInside.nXmin + ((GGrid*)pSelf)->m_usPenSize + 1);
	gptPoint.nY	= (short)(grInside.nYmin + ((GGrid*)pSelf)->m_usPenSize + 1);
	if(GWGetVmt( GGrid_VMT, pSelf )->PointToCellIndex( pSelf, gptPoint, &usStartRow, &usStartCol) == FALSE)
	{
		usStartRow = 0;
		usStartCol = 0;
	}
	
	gptPoint.nX	= grInside.nXmax;
	gptPoint.nY	= grInside.nYmax;
	if(GWGetVmt( GGrid_VMT, pSelf )->PointToCellIndex( pSelf, gptPoint, &usEndRow, &usEndCol) == FALSE)
	{
		usEndRow = ((GGrid*)pSelf)->m_usRow;
		usEndCol = ((GGrid*)pSelf)->m_usColumn;
	}

	/* 個別セル描画処理 */	
	for( i = usStartCol; i <= usEndCol ; i++)
	{
		for( j = usStartRow; j <= usEndRow ; j++)
		{
			GWGetVmt( GGrid_VMT, pSelf )->DrawCell( pSelf, pDC, j, i );
		}
	}

	/* クリッピングエリアを元に戻す */
	GDSetClipRect( hDraw, &grClipBack);
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						GCGridのオブジェクト削除処理では、動的確保した配列を解放後
 *						親クラスの処理としてGM_CB_ONDELETEのコールバックを実施。
 */
void GGrid_Delete( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	GWGetVmt( GGrid_VMT, pSelf )->RemoveAllCell( pSelf );
	GWGetGControlVMT()->Delete( (GControl*)pSelf );
}


#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCGridオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						コントロールの領域をリスト文字列領域と外周線、セル無描画の領域に分ける。
 *						セル文字列領域ではアクティブセル変更処理を実施する。
 */
long GGrid_OnLButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	unsigned short usRow,usColumn;
	short nRet;
	GRect grClient;	/* クライアント矩形領域 */
	GRect grInside;	/* 立体枠を除いた矩形領域 */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 立体枠内側部分の取得 */
	GWGetVmt( GGrid_VMT, pSelf)->GetClientRect( pSelf, &grClient );
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, 
									&grInside, 
									GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
									((GBaseWindow*)pSelf)->usLayerID,
									((GGrid*)pSelf)->m_usBorderID, 0 );
#else /* _DISABLE_GLAYER_ */
	GDDrawRectBorderResource( NULL, &grClient, 
									&grInside, 1, 1, ((GGrid*)pSelf)->m_usBorderID, 0 );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */

	/* 立体枠の内側押下時処理 */
	if(GRPointInRect( &gptPoint, &grInside ) == TRUE) {
		nRet = GWGetVmt( GGrid_VMT, pSelf )->PointToCellIndex( pSelf, gptPoint, &usRow, &usColumn);

		if( nRet == TRUE )
		{
			GWGetVmt( GGrid_VMT, pSelf )->SetActiveCell( pSelf, usRow, usColumn );
		}
	}

	/* 標準の処理呼出 */
	GWGetGControlVMT()->OnLButtonPress( (GControl*)pSelf, ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCGridオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 */
void GGrid_OnLButtonRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint )
{
	GWGetGControlVMT()->OnLButtonRelease( (GControl*)pSelf, ulStatus, gptPoint );
}
#endif /* _DISABLE_POINTING_DEVICE_ */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GCGridのキープレス処理では、親クラスの処理
 *						としてGM_CB_ONKEYPRESSのコールバック処理を実施。
*/
long GGrid_KeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	short nRowOffset = 0,nColumnOffset = 0;
	unsigned short usActRow,usActColumn;
	long lRet;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/*  2006.03.03 コールバックの戻り値により、フォーカス移動を制御 >> */
	lRet = GWGetVmt( GGrid_VMT,pSelf )->CallBackMessage( pSelf, GM_CB_ONKEYPRESS, usKeyCode, ulStatus);
	/*  コールバックからの戻り値がTRUEか、コールバック割付無い場合はフォーカス移動を行う */
	if((lRet == FALSE) || (lRet == -1))
	{
	switch(usKeyCode)
	{
	case GK_LEFT:
		nColumnOffset = -1;
		break;
	case GK_RIGHT:
		nColumnOffset = 1;
		break;
	case GK_UP:
		nRowOffset = -1;
		break;
	case GK_DOWN:
		nRowOffset = 1;
		break;
	default:
		break;
	}
	if( (nColumnOffset != 0) || (nRowOffset != 0) )
	{
		GWGetVmt( GGrid_VMT, pSelf )->GetActiveCell( pSelf, &usActRow, &usActColumn );
		if( ((short)(usActRow + nRowOffset) >= 0) && ((short)(usActColumn + nColumnOffset) >= 0))
		{
			GWGetVmt( GGrid_VMT, pSelf )->
				SetActiveCell( pSelf, (unsigned short)(usActRow + nRowOffset), (unsigned short)(usActColumn + nColumnOffset) );
		}
	}
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *						GCGridのキーリリース処理では、親クラスの
 *						処理としてGM_CB_ONKEYRELEASEのコールバック処理を実施。
 */
void GGrid_KeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus )
{
	GWGetGControlVMT()->KeyRelease( (GControl*)pSelf, usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						GCGridのフォーカス設定処理では、親クラスの
 *						処理としてGM_CB_ONSETFOCUSのコールバック処理
 *						を実施。
 */
void GGrid_SetFocus( void *pSelf )
{
	unsigned short usActRow,usActColumn;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	GWGetVmt( GGrid_VMT, pSelf )->GetActiveCell( pSelf, &usActRow, &usActColumn);
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, usActRow, usActColumn) == TRUE)
	{
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, usActRow, usActColumn);
	}
	GWGetGControlVMT()->SetFocus( (GControl*)pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *						GCGridのフォーカス消滅処理では、親クラスの
 *						処理としてGM_CB_ONKILLFOCUSのコールバック処理
 *						を実施。
 */
void GGrid_KillFocus( void *pSelf )
{
	unsigned short usActRow,usActColumn;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	GWGetVmt( GGrid_VMT, pSelf )->GetActiveCell( pSelf, &usActRow, &usActColumn);
	if(GWGetVmt( GGrid_VMT, pSelf )->IsDrawCell( pSelf, usActRow, usActColumn) == TRUE)
	{
		GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRectCell( pSelf, usActRow, usActColumn);
	}
	GWGetGControlVMT()->KillFocus( (GControl*)pSelf );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルを再描画領域に登録
 *
 *	<parameter>		:	(i)lunsigned short usRow;	行番号
 *						(i)unsigned short usColumn;	列番号
 *
 *	<return>		:	TRUE	:登録成功
 *						FALSE	:セル番地が不正(範囲外)
 *
 *	<description>	:	セルの矩形領域を再描画領域に登録する。
 *
 */
short GGrid_AddRefreshRectCell( void *pSelf, unsigned short usRow, unsigned short usColumn)
{
	GRect grCellRect;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		return FALSE;
	}
	GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &grCellRect, usRow, usColumn);
	GWGetVmt( GGrid_VMT, pSelf )->AddRefreshRect( pSelf, &grCellRect, GWGetVmt( GGrid_VMT, pSelf )->CheckBGEraseStatusCell( pSelf, usRow, usColumn ) );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コントロール原点からの相対座標からセル番地を求める
 *
 *	<parameter>		:	(i)GPoint gpPoint;				変換元の座標
 *						(o)lunsigned short *usRow;		行番号
 *						(o)unsigned short *usColumn;	列番号
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	該当個所にセルが存在しない
 *
 *	<description>	:	コントロール原点からの相対座標からセル番地を求める
 *
 */
short GGrid_PointToCellIndex( void *pSelf, const GPoint gpPoint, unsigned short *usRow, unsigned short *usColumn)
{
	short i;
	GPoint gpPointWork;
	GRect grCellRect;
	short nRow=-1;
	short nColumn=-1;
	short nSum;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (usRow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if (usColumn == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &grCellRect, 0, 0);

	gpPointWork.nX = (short)(gpPoint.nX - grCellRect.nXmin);
	gpPointWork.nY = (short)(gpPoint.nY - grCellRect.nYmin);
	
	if( (gpPointWork.nX < 0) || (gpPointWork.nY < 0) ) {
		return FALSE;
	}
	
	nSum = -1;
	for(i = 0 ; i < GWGetVmt( GGrid_VMT, pSelf )->GetRowNum( pSelf ) ; i++ )
	{
		nSum = (short)(nSum + GWGetVmt( GGrid_VMT, pSelf )->GetRowHeight( pSelf , i ) );
		if( nSum >= gpPointWork.nY )	/* セルのY方向終端がクリックされた座標を越えた */
		{
			nRow = i;
			break;
		}
	}

	nSum = -1;
	for(i = 0 ; i < GWGetVmt( GGrid_VMT, pSelf )->GetColumnNum( pSelf ) ; i++ )
	{
		nSum = (short)(nSum + GWGetVmt( GGrid_VMT, pSelf )->GetColumnWidth( pSelf , i ) );
		if( nSum >= gpPointWork.nX )	/* セルのX方向終端がクリックされた座標を越えた */
		{
			nColumn = i;
			break;
		}
	}

	if((nRow == -1) || (nColumn == -1))
	{
		return FALSE;
	}
	else
	{
		*usRow = (unsigned short)nRow;
		*usColumn = (unsigned short)nColumn;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル番地の有効確認
 *
 *	<parameter>		:	(i)unsigned short usRow;	行番号
 *						(i)unsigned short usColumn;	列番号
 *
 *	<return>		:	TRUE	:	有効
 *						FALSE	:	有効範囲外
 *
 *	<description>	:	セル番地の有効確認
 *
 */
short GGrid_IsValidCell( void *pSelf, unsigned short usRow, unsigned short usColumn)
{
	short	sResult = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( (((GGrid*)pSelf)->m_usRow > usRow) && (((GGrid*)pSelf)->m_usColumn > usColumn) )
	{
		sResult = TRUE;
	}
	else
	{
		sResult = FALSE;
	}
	return sResult;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル番地の描画範囲内チェック
 *
 *	<parameter>		:	(i)short nRow;	行番号
 *						(i)short nColumn;	列番号
 *
 *	<return>		:	TRUE	:	描画範囲内
 *						FALSE	:	描画範囲外
 *
 *	<description>	:	セル番地の描画範囲内チェック
 *
 */
short GGrid_IsDrawCell( void *pSelf, short nRow, short nColumn)
{
	unsigned short	nsCheckRow;
	unsigned short	nsCheckColumn;
	GRect			gRect;
	short			nBorderSize;
	short			nRet;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#ifndef __GDELETE_PROP_BORDER__
	/* 矩形サイズ依存のX/Yオフセット算出 */
/* 色環境 */
#ifndef _DISABLE_GLAYER_
	nBorderSize = GRCLoadBorder( GWGetVmt( GScreen_VMT, GWGetScreen())->GetID( GWGetScreen() ),
							((GBaseWindow*)pSelf)->usLayerID,
							GWGetVmt( GGrid_VMT, pSelf )->GetBorderID( pSelf ) )->nSize;
#else /* _DISABLE_GLAYER_ */
	nBorderSize = GRCLoadBorder( 1, 1, GWGetVmt( GGrid_VMT, pSelf )->GetBorderID( pSelf ) )->nSize;
#endif /* _DISABLE_GLAYER_ */
/* 色環境 */
#else/* __GDELETE_PROP_BORDER__ */
	nBorderSize = 0;
#endif/* __GDELETE_PROP_BORDER__ */

	nsCheckRow    = (unsigned short)((nRow    == -1) ? 0 : nRow);
	nsCheckColumn = (unsigned short)((nColumn == -1) ? 0 : nColumn);

	nRet = GWGetVmt( GGrid_VMT, pSelf )->GetCellRect( pSelf, &gRect, nsCheckRow, nsCheckColumn);
	if(!nRet) {
		return FALSE;
	}

	if(nRow != -1)
	{
		if((gRect.nYmax < 0) || ((GWGetVmt(GGrid_VMT, pSelf)->GetHeight(pSelf) - nBorderSize - 1) < gRect.nYmin))
		{
			return FALSE;
		}
	}

	if(nColumn != -1)
	{
		if((gRect.nXmax < 0) || ((GWGetVmt(GGrid_VMT, pSelf)->GetWidth(pSelf) - nBorderSize - 1) < gRect.nXmin))
		{
			return FALSE;
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル情報を全て破棄
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロールが動的に確保するセル情報を全て破棄する
 *
 */
void GGrid_RemoveAllCell( void *pSelf )
{
	int i;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/* 文字列へのポインタ配列をクリア */
	for(i = 0 ; i < ((GGrid*)pSelf)->m_usColumn ; i++)
	{
		if(((GGrid*)pSelf)->m_pszCellString[i] != NULL) {
			GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString[i] );
			((GGrid*)pSelf)->m_pszCellString[i] = NULL;
		}
	}
	/* ポインタ配列へのポインタ配列を開放 */
	if(((GGrid*)pSelf)->m_pszCellString != NULL) {
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_pszCellString );
		((GGrid*)pSelf)->m_pszCellString = NULL;
	}

	/* 行の高さ配列を開放 */
	if(((GGrid*)pSelf)->m_nRowHeight != NULL) {
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nRowHeight );
		((GGrid*)pSelf)->m_nRowHeight = NULL;
	}

	/* 列の幅配列を開放 */
	if(((GGrid*)pSelf)->m_nColumnWidth != NULL) {
		GMMemoryFree( ((GBaseWindow*)pSelf)->ucMemorySpaceType, ((GBaseWindow*)pSelf)->ucMemorySpacePlane, ((GGrid*)pSelf)->m_nColumnWidth );
		((GGrid*)pSelf)->m_nColumnWidth = NULL;
	}

	/* 行・列数をクリア */
	((GGrid*)pSelf)->m_usRow = 0;
	((GGrid*)pSelf)->m_usColumn = 0;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景ブラシから背景の再描画が必要かを判定する
 */
short GGrid_CheckBGEraseStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( (((GGrid*)pSelf)->m_gbFocus.nFillPattern == NO_DRAW) ||
		(((GGrid*)pSelf)->m_gcPenColor == NO_DRAW) ||
		(((GGrid*)pSelf)->m_gbBrush.nFillPattern == NO_DRAW) )
	{
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	セルの背景ブラシから背景の再描画が必要かを判定する
 */
short GGrid_CheckBGEraseStatusCell( void *pSelf, unsigned short usRow, unsigned short usColumn )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
	if(GWGetVmt( GGrid_VMT, pSelf )->IsValidCell( pSelf, usRow, usColumn ) == FALSE) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(	(((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurRow == usRow) &&
		(((GGrid*)pSelf)->m_gaciAvtiveCellInfo.nCurColumn == usColumn) )
	{
		/*  通常セルが塗りつぶし無しの場合は背景から描画する */
		if( ((GGrid*)pSelf)->m_gbBrush.nFillPattern == NO_DRAW )
		{
			return GW_REFRESH_BGERASE;
		}

		/* アクティブセルなのでアクティブセルのブラシを確認 */
		if( ((GGrid*)pSelf)->m_gbFocus.nFillPattern == NO_DRAW )
		{
			return GW_REFRESH_BGERASE;
		}
	}
	else
	{
		/* 非アクティブセルなので通常セルのブラシを確認 */
		if( ((GGrid*)pSelf)->m_gbBrush.nFillPattern == NO_DRAW )
		{
			return GW_REFRESH_BGERASE;
		}
	}

	return GW_REFRESH_BGNOERASE;
}
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya >> */
/*
 *	<histroy>		:  1.00    M.Sugaya      関数作成		（2004/12/17)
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
 *                      GBaseWindowのSetFocusStatusをオーバーライドする。
 *                      上記メソッド内ではコントロール全体の再描画処理が
 *                      行わてしまうため、グリッドコントロール全体の
 *                      再描画を行わないようにする
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GGrid_SetFocusStatus( void* pSelf, short fStatus )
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
	if( GWGetVmt( GGrid_VMT, pSelf )->GetFocusStatus(pSelf) == fStatus ){
		return;
	}
#endif

	GWGetVmt( GGrid_VMT, pSelf )->SetStyleStatus( pSelf, GW_STYLE_FOCUS, fStatus );
}
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya << */
