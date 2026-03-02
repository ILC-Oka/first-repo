#include <stdlib.h>
#include <string.h>
#include "GWindow00003.h"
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

#include "GWindow00003.prc"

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
#define	GetMyCtrl(id)	GWGetVmt(GWindow00003_VMT, pSelf)->GetChildAt(pSelf, id)

//{{FUNCTION_TABLE_TABLE
static const GWindow00003_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00003_MessageProcedure,
	GWindow00003_CallBackMessageProcedure,
	GWindow00003_GetType,
	GWindow00003_GetID,
	GWindow00003_GetXPosition,
	GWindow00003_GetYPosition,
	GWindow00003_GetPosition,
	GWindow00003_GetWidth,
	GWindow00003_GetHeight,
	GWindow00003_GetSize,
	GWindow00003_SetBounds,
	GWindow00003_GetBounds,
	GWindow00003_CalcClientRect,
	GWindow00003_GetClientRect,
	GWindow00003_ClientToScreen,
	GWindow00003_GetStyle,
	GWindow00003_SetVisibleStatus,
	GWindow00003_GetVisibleStatus,
	GWindow00003_SetEnableStatus,
	GWindow00003_GetEnableStatus,
	GWindow00003_SetConsumableStatus,
	GWindow00003_GetConsumableStatus,
	GWindow00003_SetCaptionStatus,
	GWindow00003_GetCaptionStatus,
	GWindow00003_SetFocusStatus,
	GWindow00003_GetFocusStatus,
	GWindow00003_SetStyleStatus,
	GWindow00003_GetStyleStatus,
	GWindow00003_SetParent,
	GWindow00003_GetParent,
	GWindow00003_SetFocusInformation,
	GWindow00003_GetFocusInformation,
	GWindow00003_Create,
	GWindow00003_Delete,
	GWindow00003_ImportProperty,
	GWindow00003_ExportProperty,
	GWindow00003_Paint,
	GWindow00003_OnDraw,
	GWindow00003_OnNcDraw,
	GWindow00003_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00003_MouseMove,
	GWindow00003_OnMouseMove,
	GWindow00003_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00003_LButtonPress,
	GWindow00003_OnLButtonPress,
	GWindow00003_OnNcLButtonPress,
	GWindow00003_LButtonRelease,
	GWindow00003_OnLButtonRelease,
	GWindow00003_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00003_RButtonPress,
	GWindow00003_OnRButtonPress,
	GWindow00003_OnNcRButtonPress,
	GWindow00003_RButtonRelease,
	GWindow00003_OnRButtonRelease,
	GWindow00003_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00003_KeyPress,
	GWindow00003_KeyRelease,
	GWindow00003_SetFocus,
	GWindow00003_KillFocus,
	GWindow00003_Timer,
	GWindow00003_User,
	GWindow00003_Char,
	GWindow00003_Close,
	GWindow00003_DeleteChild,
	GWindow00003_SetMemorySpace,
	GWindow00003_GetMemorySpace,
	GWindow00003_SetDrawForceStatus,
	GWindow00003_GetDrawForceStatus,
	GWindow00003_SetRedrawStatus,
	GWindow00003_GetRedrawStatus,
	GWindow00003_ClearDrawStatus,
	GWindow00003_AddDirtyRect,
	GWindow00003_SetPrevTimerObject,
	GWindow00003_GetPrevTimerObject,
	GWindow00003_SetNextTimerObject,
	GWindow00003_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00003_AddDirtyRectLayer,
	GWindow00003_SetDrawForceStatusLayer,
	GWindow00003_GetDrawForceStatusLayer,
	GWindow00003_SetRedrawStatusLayer,
	GWindow00003_GetRedrawStatusLayer,
	GWindow00003_SetLayerID,
	GWindow00003_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00003_HoldImageData,
	GWindow00003_GetImageData,
	GWindow00003_CleanImageData,
	GWindow00003_Active,
	GWindow00003_OnActive,
	GWindow00003_SetActiveStatus,
	GWindow00003_GetActiveStatus,

	GWindow00003_OnCreate,
	GWindow00003_PreDelete,
	GWindow00003_PreKeyPress,
	GWindow00003_PreKeyRelease,
	GWindow00003_OnUser,
	GWindow00003_PrePress,
	GWindow00003_PreRelease,
	GWindow00003_PrePaint,
	GWindow00003_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00003_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00003_OnUpdateDB,
	GWindow00003_IsMousePointInBounds,

	GWindow00003_SetBackGroundDesign,
	GWindow00003_GetBackGroundDesign,
	GWindow00003_CreateChildren,
	GWindow00003_AddChild,
	GWindow00003_DeleteAllChildren,
	GWindow00003_GetChild,
	GWindow00003_GetChildList,
	GWindow00003_DrawChildren,
	GWindow00003_DrawBackGround,
	GWindow00003_SetActiveChild,
	GWindow00003_GetActiveChild,
	GWindow00003_EndModal,
	GWindow00003_AddBlinkControl,
	GWindow00003_RemoveBlinkControl,
	GWindow00003_AddScrollControl,
	GWindow00003_RemoveScrollControl,
	GWindow00003_SetPictureData,
	GWindow00003_GetPictureData,
	GWindow00003_GetPositionChild,
	GWindow00003_SetNoResponseBaseArea,
	GWindow00003_GetNoResponseBaseArea,
	GWindow00003_SetReleaseType,
	GWindow00003_GetReleaseType,
	GWindow00003_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00003_VMT *GWGetGWindow00003VMT( void )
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
 *	<Explanation>	:	GWindow00003オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00003* GWNewGWindow00003( void )
{
	unsigned char ucType,ucPlane;
	GWindow00003 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00003*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00003));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00003) );
	GWInitGWindow00003( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00003* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00003オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00003( GWindow00003* pSelf )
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
GClassMP( GWindow00003 )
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
GBaseWindow* GWindow00003_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00003*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00003 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00003_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00003_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GWindow00003*)pSelf)->m_pObjectTable[i] = pChild;
	}
	/*初期表示処理*/
	InitializeMyself(pSelf);

	return TRUE;
}


long GWindow00003_GButton00003OnRelease(GWindow00003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00003OnRelease)
	/*はいﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00003_VMT, pSelf)->EndModal(pSelf, RET_OK);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00003OnRelease)
	return TRUE;
}

long GWindow00003_GButton00004OnRelease(GWindow00003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00004OnRelease)
	/*いいえﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00003_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00004OnRelease)
	return TRUE;
}

long GWindow00003_GButton00010OnRelease(GWindow00003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00010OnRelease)
	/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動ﾓｰﾄﾞ設定	*/
	setMoveMode(TRUE);
	/*移動対象に自身を設定	*/
	setMovePopupObject(pSelf);
	return TRUE;
}

long GWindow00003_GButton00011OnRelease(GWindow00003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_GButton00011OnRelease)
	GWGetVmt(GWindow00003_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);
	return TRUE;
}


void GWindow00003_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00003_PreDelete)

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
		pPic = (GPicture*)GetMyCtrl(IDX_GWINDOW00003_GPICTURE00016);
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
	GButton			*pYBtn		= NULL,
					*pNBtn		= NULL;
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
			pStatic = (GStaticText*)GetMyCtrl(IDX_GWINDOW00003_GSTATICTEXT00002);
			/*はい・いいえﾎﾞﾀﾝｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
			pYBtn = (GButton*)GetMyCtrl(IDX_GWINDOW00003_GBUTTON00003);
			pNBtn = (GButton*)GetMyCtrl(IDX_GWINDOW00003_GBUTTON00004);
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
				/*はいﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pYBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pYBtn, &rectWrk);
					rectWrk.nYmin += nAddYSize;
					rectWrk.nYmax += nAddYSize;
					GButton_SetBounds(pYBtn, &rectWrk);
				}
				/*いいえﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pNBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pNBtn, &rectWrk);
					rectWrk.nYmin += nAddYSize;
					rectWrk.nYmax += nAddYSize;
					GButton_SetBounds(pNBtn, &rectWrk);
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
				/*はいﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pYBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pYBtn, &rectWrk);
					rectWrk.nXmin += (nAddXSize / 2);
					rectWrk.nXmax += (nAddXSize / 2);
					GButton_SetBounds(pYBtn, &rectWrk);
				}
				/*いいえﾎﾞﾀﾝｺﾝﾄﾛｰﾙの座標取得	*/
				if (NULL != pNBtn) {
					/*増加分設定(ﾎﾞﾀﾝは移動となる)*/
					GButton_GetBounds(pNBtn, &rectWrk);
					rectWrk.nXmin += (nAddXSize / 2);
					rectWrk.nXmax += (nAddXSize / 2);
					GButton_SetBounds(pNBtn, &rectWrk);
				}
				/*ﾀｲﾄﾙ・ｸﾛｰｽﾞﾎﾞﾀﾝ、線×2*/
				pTitle = (GButton*)GetMyCtrl(IDX_GWINDOW00003_GBUTTON00010);
				pClose = (GButton*)GetMyCtrl(IDX_GWINDOW00003_GBUTTON00011);
				pLine1 = (GSLine*)GetMyCtrl(IDX_GWINDOW00003_GSLINE00012);
				pLine2 = (GSLine*)GetMyCtrl(IDX_GWINDOW00003_GSLINE00013);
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
	pStatic = (GStaticText*)GetMyCtrl(IDX_GWINDOW00003_GSTATICTEXT00002);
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
