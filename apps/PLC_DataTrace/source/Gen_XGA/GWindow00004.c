#include <stdlib.h>
#include <string.h>
#include "GWindow00004.h"
//#include "gbasiccontrol.h"
#include "gbutton.h"
//#include "gcheckbox.h"
#include "glabel.h"
#include "glist.h"
#include "gpicture.h"
//#include "gprogressbar.h"
//#include "gradiobutton.h"
#include "gtextbox.h"
//#include "gtextboxex.h"
//#include "gscrollbarex.h"
//#include "ggrid.h"
#include "gstatictext.h"
#include "gnumbmp.h"
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"
#include "gevent.h"
#include "GResource.h"
#include "GControlID.h"
#include "gcachetext.h"
#include "GScript.h"
#include "GDBObject.h"

#include "gsline.h"

#define GUISTATE_USE 1

#if		(GUISTATE_USE != 0)
#include "GUIState/DTCtrl/DataTraceCtrlMain.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain_def.h"
#include "GUIState/Protocol/ProtocolMain.h"
#include "GUIState/Protocol/ProtocolMain_def.h"
#endif/*(GUISTATE_USE != 0)*/

#include "CommonDataTrace.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00004.prc"

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
static	void	InitializeMyself(void *pSelf);
static	void	SetMySize(void *pSelf, int nXSize, int nYSize);
static	void	SetMyString(void *pSelf, GTCHAR* pszText);
static	void	InitPosition(void *pSelf);

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyCtrl(id)	GWGetVmt(GWindow00004_VMT, pSelf)->GetChildAt(pSelf, id)

//{{FUNCTION_TABLE_TABLE
static const GWindow00004_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00004_MessageProcedure,
	GWindow00004_CallBackMessageProcedure,
	GWindow00004_GetType,
	GWindow00004_GetID,
	GWindow00004_GetXPosition,
	GWindow00004_GetYPosition,
	GWindow00004_GetPosition,
	GWindow00004_GetWidth,
	GWindow00004_GetHeight,
	GWindow00004_GetSize,
	GWindow00004_SetBounds,
	GWindow00004_GetBounds,
	GWindow00004_CalcClientRect,
	GWindow00004_GetClientRect,
	GWindow00004_ClientToScreen,
	GWindow00004_GetStyle,
	GWindow00004_SetVisibleStatus,
	GWindow00004_GetVisibleStatus,
	GWindow00004_SetEnableStatus,
	GWindow00004_GetEnableStatus,
	GWindow00004_SetConsumableStatus,
	GWindow00004_GetConsumableStatus,
	GWindow00004_SetCaptionStatus,
	GWindow00004_GetCaptionStatus,
	GWindow00004_SetFocusStatus,
	GWindow00004_GetFocusStatus,
	GWindow00004_SetStyleStatus,
	GWindow00004_GetStyleStatus,
	GWindow00004_SetParent,
	GWindow00004_GetParent,
	GWindow00004_SetFocusInformation,
	GWindow00004_GetFocusInformation,
	GWindow00004_Create,
	GWindow00004_Delete,
	GWindow00004_ImportProperty,
	GWindow00004_ExportProperty,
	GWindow00004_Paint,
	GWindow00004_OnDraw,
	GWindow00004_OnNcDraw,
	GWindow00004_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00004_MouseMove,
	GWindow00004_OnMouseMove,
	GWindow00004_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00004_LButtonPress,
	GWindow00004_OnLButtonPress,
	GWindow00004_OnNcLButtonPress,
	GWindow00004_LButtonRelease,
	GWindow00004_OnLButtonRelease,
	GWindow00004_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00004_RButtonPress,
	GWindow00004_OnRButtonPress,
	GWindow00004_OnNcRButtonPress,
	GWindow00004_RButtonRelease,
	GWindow00004_OnRButtonRelease,
	GWindow00004_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00004_KeyPress,
	GWindow00004_KeyRelease,
	GWindow00004_SetFocus,
	GWindow00004_KillFocus,
	GWindow00004_Timer,
	GWindow00004_User,
	GWindow00004_Char,
	GWindow00004_Close,
	GWindow00004_DeleteChild,
	GWindow00004_SetMemorySpace,
	GWindow00004_GetMemorySpace,
	GWindow00004_SetDrawForceStatus,
	GWindow00004_GetDrawForceStatus,
	GWindow00004_SetRedrawStatus,
	GWindow00004_GetRedrawStatus,
	GWindow00004_ClearDrawStatus,
	GWindow00004_AddDirtyRect,
	GWindow00004_SetPrevTimerObject,
	GWindow00004_GetPrevTimerObject,
	GWindow00004_SetNextTimerObject,
	GWindow00004_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00004_AddDirtyRectLayer,
	GWindow00004_SetDrawForceStatusLayer,
	GWindow00004_GetDrawForceStatusLayer,
	GWindow00004_SetRedrawStatusLayer,
	GWindow00004_GetRedrawStatusLayer,
	GWindow00004_SetLayerID,
	GWindow00004_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00004_HoldImageData,
	GWindow00004_GetImageData,
	GWindow00004_CleanImageData,
	GWindow00004_Active,
	GWindow00004_OnActive,
	GWindow00004_SetActiveStatus,
	GWindow00004_GetActiveStatus,

	GWindow00004_OnCreate,
	GWindow00004_PreDelete,
	GWindow00004_PreKeyPress,
	GWindow00004_PreKeyRelease,
	GWindow00004_OnUser,
	GWindow00004_PrePress,
	GWindow00004_PreRelease,
	GWindow00004_PrePaint,
	GWindow00004_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00004_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00004_OnUpdateDB,
	GWindow00004_IsMousePointInBounds,

	GWindow00004_SetBackGroundDesign,
	GWindow00004_GetBackGroundDesign,
	GWindow00004_CreateChildren,
	GWindow00004_AddChild,
	GWindow00004_DeleteAllChildren,
	GWindow00004_GetChild,
	GWindow00004_GetChildList,
	GWindow00004_DrawChildren,
	GWindow00004_DrawBackGround,
	GWindow00004_SetActiveChild,
	GWindow00004_GetActiveChild,
	GWindow00004_EndModal,
	GWindow00004_AddBlinkControl,
	GWindow00004_RemoveBlinkControl,
	GWindow00004_AddScrollControl,
	GWindow00004_RemoveScrollControl,
	GWindow00004_SetPictureData,
	GWindow00004_GetPictureData,
	GWindow00004_GetPositionChild,
	GWindow00004_SetNoResponseBaseArea,
	GWindow00004_GetNoResponseBaseArea,
	GWindow00004_SetReleaseType,
	GWindow00004_GetReleaseType,
	GWindow00004_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00004_VMT *GWGetGWindow00004VMT( void )
{
	return &vmt;
}
/*
 *	<summary>		:	オブジェクト生成。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<Explanation>	:	GWindow00004オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00004* GWNewGWindow00004( void )
{
	unsigned char ucType,ucPlane;
	GWindow00004 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00004*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00004));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00004) );
	GWInitGWindow00004( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00004* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00004オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00004( GWindow00004* pSelf )
{
	if(pSelf == NULL){
		return FALSE;
	}

	GWInitGPanel( (GPanel*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	return TRUE;
}

/*
 *	<summary>		:	イベントメッセージプロシージャ。
 *
 *	<parameter>		:	(i)GBaseWindow* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	イベントメッセージに対応する関数の呼び出しを行う。
 *						
 */
GClassMP( GWindow00004 )
//{{MESSAGEPROCEDURE
//}}MESSAGEPROCEDURE
GInheritMP( GPanel )


/*
 *	<summary>		:	子オブジェクトの検索
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned short usIdx;	:検索する子オブジェクトのインデックス
 *
 *	<return>		:	インデックスが範囲内	オブジェクトへのポインタ
 *	 					インデックスが範囲外	NULL
 *
 *	<description>	:	指定のIDを持つGPanelの子オブジェクトを検索する。
 *
 *	<exception>		:	指定のインデックス値を持つGCPanelの子オブジェクトを返す。
 *
 */
GBaseWindow* GWindow00004_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00004*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00004 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00004_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00004_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GWindow00004*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期表示処理*/
	InitializeMyself(pSelf);

	return TRUE;
}


long GWindow00004_GButton00001OnRelease(GWindow00004 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00001OnRelease)
	/*OKﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00004_VMT, pSelf)->EndModal(pSelf, RET_OK);
	return TRUE;
}

long GWindow00004_GButton00003OnRelease(GWindow00004 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00003OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00003OnRelease)
	/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動ﾓｰﾄﾞ設定	*/
	setMoveMode(TRUE);
	/*移動対象に自身を設定	*/
	setMovePopupObject(pSelf);
	return TRUE;
}

long GWindow00004_GButton00004OnRelease(GWindow00004 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_GButton00004OnRelease)
	GWGetVmt(GWindow00004_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);
	return TRUE;
}


void GWindow00004_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00004_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

static	void	InitializeMyself(void *pSelf)
{
	int			nAddXSize = 0, nAddYSize = 0;
	int			nLen = 0, nLines = 0;
	GTCHAR		*pszMsg		= NULL;
	/*表示ﾒｯｾｰｼﾞ確認	*/
	if (TRUE == IsIndicateMsgID()) {
		/*表示するﾒｯｾｰｼﾞID取得	*/
		WORD	wMsgID = getIndicateMsgID();
		/*表示するﾒｯｾｰｼﾞ取得		*/
		pszMsg = GRCLoadString(wMsgID);
	}
	else {
		if (TRUE == IsIndicateMsg()) {
			pszMsg = getIndicateMsg();
		}
	}
	if (NULL != pszMsg) {
		/*表示ﾒｯｾｰｼﾞの行数、最も長いﾒｯｾｰｼﾞのﾊﾞｲﾄ数取得	*/
		GetMessageCount(&nLen, &nLines, pszMsg);
		/*高さﾁｪｯｸ	*/
		if (MSG_BASE_LINES < nLines) {
			/*基準行数より多いため、追加縦ｻｲｽﾞ取得*/
			nAddYSize = (MSG_ADD_HEIGHT + 1) * (nLines - MSG_BASE_LINES);
		}
		/*幅ﾁｪｯｸ	*/
		if (MSG_BASE_BYTES < nLen) {
			/*基準ｻｲｽﾞより多いため、追加横ｻｲｽﾞ取得*/
			nAddXSize = MSG_ADD_WIDTH * (nLen - MSG_BASE_BYTES);
		}
		/*ｻｲｽﾞ調整	*/
		SetMySize(pSelf, nAddXSize, nAddYSize);
		/*表示ﾒｯｾｰｼﾞ設定	*/
		SetMyString(pSelf, pszMsg);
	}
	else {
		SetMyString(pSelf, NULL);
	}
	/*表示ﾒｯｾｰｼﾞ初期化	*/
	InitializeMsg();
	/*表示ｲﾒｰｼﾞﾁｪｯｸ*/
	if (0 != getIndicateImageID()) {
		GPicture		*pPic	= NULL;
		/*ﾒｯｾｰｼﾞ表示ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
		pPic = (GPicture*)GetMyCtrl(IDX_GWINDOW00004_GPICTURE00002);
		if (NULL != pPic) {
			/*表示ｲﾒｰｼﾞ設定*/
			GPicture_SetPictureData(pPic, GPicture_GetStatus(pPic), GRCLoadImage(getIndicateImageID()));
		}
	}
	/*表示位置初期化			*/
	InitPosition(pSelf);
}

static	void	SetMySize(void *pSelf, int nXSize, int nYSize)
{
	int				nAddXSize = 0, nAddYSize = 0;
	short			nXLen = 0, nYLen = 0;
	short			nXPos = 0, nYPos = 0;
	GWindow			*pWin		= NULL;
	GBaseWindow		*pParent	= NULL;
	GStaticText		*pStatic	= NULL;
	GButton			*pBtn		= NULL;
	GButton			*pTitle		= NULL,
					*pClose		= NULL;
	GSLine			*pLine1		= NULL,
					*pLine2		= NULL;
	GRect			rectR		= {0},
					rectP		= {0},
					rectWrk		= {0};
	/*引数ﾁｪｯｸ	*/
	if ((0 == nXSize) && (0 == nYSize)) {
		return;
	}
	/*移動量ｺﾋﾟｰ*/
	nAddXSize = nXSize;
	nAddYSize = nYSize;
	/*Windowｵﾌﾞｼﾞｪｸﾄ取得*/
	pWin = (GWindow*)GWindow_GetParent(pSelf);
	if (NULL != pWin) {
		/*ﾍﾞｰｽ画面ｵﾌﾞｼﾞｪｸﾄ取得*/
		pParent = GWindow_GetParent(pWin);
		if (NULL != pParent) {
			/*ﾍﾞｰｽ画面の座標取得	*/
			GBaseWindow_GetBounds(pParent, &rectP);
			/*自分の座標取得		*/
			GWindow_GetBounds(pWin, &rectR);
			/*ﾒｯｾｰｼﾞ表示ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
			pStatic = (GStaticText*)GetMyCtrl(IDX_GWINDOW00004_GSTATICTEXT00000);
			/*ﾎﾞﾀﾝｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
			pBtn = (GButton*)GetMyCtrl(IDX_GWINDOW00004_GBUTTON00001);
			/*縦増加量ﾁｪｯｸ*/
			if (0 != nAddYSize) {
				/*範囲ﾁｪｯｸ*/
				if ((rectP.nYmax - rectP.nYmin + 1) < ((rectR.nYmax - rectR.nYmin + 1) + nAddYSize)) {
					nAddYSize = (rectP.nYmax - rectP.nYmin + 1) - (rectR.nYmax - rectR.nYmin + 1);
				}
				rectR.nYmax += nAddYSize;
				/*自分の座標再設定	*/
				GWindow_SetBounds(pWin, &rectR);
				/*ﾒｯｾｰｼﾞ表示ｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pStatic) {
					/*増加分設定*/
					GStaticText_GetBounds(pStatic, &rectWrk);
					rectWrk.nYmax += nAddYSize;
					GStaticText_SetBounds(pStatic, &rectWrk);
				}
				/*ﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pBtn, &rectWrk);
					rectWrk.nYmin += nAddYSize;
					rectWrk.nYmax += nAddYSize;
					GButton_SetBounds(pBtn, &rectWrk);
				}
			}
			/*横増加量ﾁｪｯｸ*/
			if (0 != nAddXSize) {
				/*範囲ﾁｪｯｸ*/
				if ((rectP.nXmax - rectP.nXmin + 1) < ((rectR.nXmax - rectR.nXmin + 1) + nAddXSize)) {
					nAddXSize = (rectP.nXmax - rectP.nXmin + 1) - (rectR.nXmax - rectR.nXmin + 1);
				}
				rectR.nXmax += nAddXSize;
				/*自分の座標再設定	*/
				GWindow_SetBounds(pWin, &rectR);
				/*ﾒｯｾｰｼﾞ表示ｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pStatic) {
					/*増加分設定*/
					GStaticText_GetBounds(pStatic, &rectWrk);
					rectWrk.nXmax += nAddXSize;
					GStaticText_SetBounds(pStatic, &rectWrk);
				}
				/*ﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pBtn, &rectWrk);
					rectWrk.nXmin += (nAddXSize / 2);
					rectWrk.nXmax += (nAddXSize / 2);
					GButton_SetBounds(pBtn, &rectWrk);
				}
				/*ﾀｲﾄﾙ・ｸﾛｰｽﾞﾎﾞﾀﾝ、線×2*/
				pTitle = (GButton*)GetMyCtrl(IDX_GWINDOW00004_GBUTTON00003);
				pClose = (GButton*)GetMyCtrl(IDX_GWINDOW00004_GBUTTON00004);
				pLine1 = (GSLine*)GetMyCtrl(IDX_GWINDOW00004_GSLINE00005);
				pLine2 = (GSLine*)GetMyCtrl(IDX_GWINDOW00004_GSLINE00006);
				if (NULL != pTitle) {
					/*増加分設定*/
					GButton_GetBounds(pTitle, &rectWrk);
					rectWrk.nXmax += nAddXSize;
					GButton_SetBounds(pTitle, &rectWrk);
				}
				if (NULL != pClose) {
					/*増加分設定*/
					GButton_GetBounds(pClose, &rectWrk);
					rectWrk.nXmin += nAddXSize;
					rectWrk.nXmax += nAddXSize;
					GButton_SetBounds(pClose, &rectWrk);
				}
				if (NULL != pLine1) {
					/*増加分設定*/
					GButton_GetBounds(pLine1, &rectWrk);
					rectWrk.nXmin += nAddXSize;
					rectWrk.nXmax += nAddXSize;
					GSLine_SetBounds(pLine1, &rectWrk);
				}
				if (NULL != pLine2) {
					/*増加分設定*/
					GButton_GetBounds(pLine2, &rectWrk);
					rectWrk.nXmin += nAddXSize;
					rectWrk.nXmax += nAddXSize;
					GSLine_SetBounds(pLine2, &rectWrk);
				}
			}
			/*画面ｻｲｽﾞ変更ﾁｪｯｸ*/
			if ((0 != nAddXSize) || (0 != nAddYSize)) {
				/****************/
				/*画面中央に表示*/
				/****************/
				/*X座標設定		*/
				nXPos = ((rectP.nXmax - rectP.nXmin + 1) - (rectR.nXmax - rectR.nXmin + 1))/ 2;
				nXLen = nXPos - rectR.nXmin;
				rectR.nXmin = nXPos;
				rectR.nXmax += nXLen;
				/*Y座標設定		*/
				nYPos = ((rectP.nYmax - rectP.nYmin + 1) - (rectR.nYmax - rectR.nYmin + 1))/ 2;
				nYLen = nYPos - rectR.nYmin;
				rectR.nYmin = nYPos;
				rectR.nYmax += nYLen;
				/*座標設定*/
				GWindow_SetBounds(pWin, &rectR);
				/*再描画に登録	*/
				GWindow_AddRefreshRect(pWin, NULL, GW_REFRESH_BGERASE);		/*ｳｨﾝﾄﾞｳ	*/
				GWindow_AddRefreshRect(pParent, NULL, GW_REFRESH_BGERASE);	/*ﾍﾞｰｽ画面	*/
			}
		}
	}
}

static	void	SetMyString(void *pSelf, GTCHAR* pszText)
{
	GStaticText		*pStatic	= NULL;
	GTCHAR			gtMsg[8]	= {0};
	/*ﾒｯｾｰｼﾞ表示ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
	pStatic = (GStaticText*)GetMyCtrl(IDX_GWINDOW00004_GSTATICTEXT00000);
	if (NULL != pStatic) {
		if (NULL != pszText) {
			GStaticText_SetString(pStatic, pszText);	/*指定ﾒｯｾｰｼﾞあり*/
		}
		else {
			GStaticText_SetString(pStatic, gtMsg);		/*指定ﾒｯｾｰｼﾞがNULLなら空白表示*/
		}
	}
}

static	void	InitPosition(void *pSelf)
{
	/*自身のｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setMovePopupObject(pSelf);
	/*ｾﾝﾀﾘﾝｸﾞ*/
	CenteringWindow();
	/*ｸﾞﾛｰﾊﾞﾙを初期化*/
	setMovePopupObject(NULL);
}

#ifdef __cplusplus
};
#endif
