#include <stdlib.h>
#include <string.h>
#include "GAction.h"
#include "GPanel00001.h"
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
#include "GPLC_DATATRACE_SVGA_GUIStateScreen.h"
#include "gevent.h"
#include "GResource.h"
#include "GControlID.h"
#include "gcachetext.h"
#include "GScript.h"
#include "GDBObject.h"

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

#include "GPanel00001.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwPanelEnableCtrlBtn[]	=
{
	IDX_GPANEL00001_GBUTTON00217,
	IDX_GPANEL00001_GBUTTON00219,
	0xFFFF
};

static	WORD	gwPanelTxtHostName	=	IDX_GPANEL00001_GTEXTBOX00216;

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00001_VMT, pSelf)

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
void Initialize_GPanel00001Frame00001Panel000(void *pSelf);
void Initialize_GPanel00001Frame00001Panel001(void *pSelf);
void Initialize_GPanel00001Frame00001Panel002(void *pSelf);
void Initialize_GPanel00001Frame00001Panel003(void *pSelf);

static	void	Initialize_GPanel00001(void *pSelf);
static	void	OkBtnOnRelease(void *pSelf);
static	void	CancelBtnOnRelease(void *pSelf);
static	void	PlcBtnOnRelease(void *pSelf);
static	void	FrameChangeBtnOnRelease(void *pSelf, WORD wChangePage);

//{{FUNCTION_TABLE_TABLE
static const GPanel00001_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001_MessageProcedure,
	GPanel00001_CallBackMessageProcedure,
	GPanel00001_GetType,
	GPanel00001_GetID,
	GPanel00001_GetXPosition,
	GPanel00001_GetYPosition,
	GPanel00001_GetPosition,
	GPanel00001_GetWidth,
	GPanel00001_GetHeight,
	GPanel00001_GetSize,
	GPanel00001_SetBounds,
	GPanel00001_GetBounds,
	GPanel00001_CalcClientRect,
	GPanel00001_GetClientRect,
	GPanel00001_ClientToScreen,
	GPanel00001_GetStyle,
	GPanel00001_SetVisibleStatus,
	GPanel00001_GetVisibleStatus,
	GPanel00001_SetEnableStatus,
	GPanel00001_GetEnableStatus,
	GPanel00001_SetConsumableStatus,
	GPanel00001_GetConsumableStatus,
	GPanel00001_SetCaptionStatus,
	GPanel00001_GetCaptionStatus,
	GPanel00001_SetFocusStatus,
	GPanel00001_GetFocusStatus,
	GPanel00001_SetStyleStatus,
	GPanel00001_GetStyleStatus,
	GPanel00001_SetParent,
	GPanel00001_GetParent,
	GPanel00001_SetFocusInformation,
	GPanel00001_GetFocusInformation,
	GPanel00001_Create,
	GPanel00001_Delete,
	GPanel00001_ImportProperty,
	GPanel00001_ExportProperty,
	GPanel00001_Paint,
	GPanel00001_OnDraw,
	GPanel00001_OnNcDraw,
	GPanel00001_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001_MouseMove,
	GPanel00001_OnMouseMove,
	GPanel00001_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001_LButtonPress,
	GPanel00001_OnLButtonPress,
	GPanel00001_OnNcLButtonPress,
	GPanel00001_LButtonRelease,
	GPanel00001_OnLButtonRelease,
	GPanel00001_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001_RButtonPress,
	GPanel00001_OnRButtonPress,
	GPanel00001_OnNcRButtonPress,
	GPanel00001_RButtonRelease,
	GPanel00001_OnRButtonRelease,
	GPanel00001_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001_KeyPress,
	GPanel00001_KeyRelease,
	GPanel00001_SetFocus,
	GPanel00001_KillFocus,
	GPanel00001_Timer,
	GPanel00001_User,
	GPanel00001_Char,
	GPanel00001_Close,
	GPanel00001_DeleteChild,
	GPanel00001_SetMemorySpace,
	GPanel00001_GetMemorySpace,
	GPanel00001_SetDrawForceStatus,
	GPanel00001_GetDrawForceStatus,
	GPanel00001_SetRedrawStatus,
	GPanel00001_GetRedrawStatus,
	GPanel00001_ClearDrawStatus,
	GPanel00001_AddDirtyRect,
	GPanel00001_SetPrevTimerObject,
	GPanel00001_GetPrevTimerObject,
	GPanel00001_SetNextTimerObject,
	GPanel00001_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001_AddDirtyRectLayer,
	GPanel00001_SetDrawForceStatusLayer,
	GPanel00001_GetDrawForceStatusLayer,
	GPanel00001_SetRedrawStatusLayer,
	GPanel00001_GetRedrawStatusLayer,
	GPanel00001_SetLayerID,
	GPanel00001_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001_HoldImageData,
	GPanel00001_GetImageData,
	GPanel00001_CleanImageData,
	GPanel00001_Active,
	GPanel00001_OnActive,
	GPanel00001_SetActiveStatus,
	GPanel00001_GetActiveStatus,

	GPanel00001_OnCreate,
	GPanel00001_PreDelete,
	GPanel00001_PreKeyPress,
	GPanel00001_PreKeyRelease,
	GPanel00001_OnUser,
	GPanel00001_PrePress,
	GPanel00001_PreRelease,
	GPanel00001_PrePaint,
	GPanel00001_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001_OnUpdateDB,
	GPanel00001_IsMousePointInBounds,

	GPanel00001_SetBackGroundDesign,
	GPanel00001_GetBackGroundDesign,
	GPanel00001_CreateChildren,
	GPanel00001_AddChild,
	GPanel00001_DeleteAllChildren,
	GPanel00001_GetChild,
	GPanel00001_GetChildList,
	GPanel00001_DrawChildren,
	GPanel00001_DrawBackGround,
	GPanel00001_SetActiveChild,
	GPanel00001_GetActiveChild,
	GPanel00001_EndModal,
	GPanel00001_AddBlinkControl,
	GPanel00001_RemoveBlinkControl,
	GPanel00001_AddScrollControl,
	GPanel00001_RemoveScrollControl,
	GPanel00001_SetPictureData,
	GPanel00001_GetPictureData,
	GPanel00001_GetPositionChild,
	GPanel00001_SetNoResponseBaseArea,
	GPanel00001_GetNoResponseBaseArea,
	GPanel00001_SetReleaseType,
	GPanel00001_GetReleaseType,
	GPanel00001_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001_VMT *GWGetGPanel00001VMT( void )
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
 *	<Explanation>	:	GPanel00001オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001* GWNewGPanel00001( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001) );
	GWInitGPanel00001( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00001オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001( GPanel00001* pSelf )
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
GClassMP( GPanel00001 )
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
GBaseWindow* GPanel00001_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00001*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00001 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00001_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00001*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期処理*/
	Initialize_GPanel00001(pSelf);

	return TRUE;
}

long GPanel00001_GButton00217OnRelease(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00217OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00217OnRelease)

	/*OKﾎﾞﾀﾝ押下	*/
	OkBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00001_GButton00218OnRelease(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00218OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00218OnRelease)

	/*ｷｬﾝｾﾙﾎﾞﾀﾝ押下	*/
	CancelBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00001_GButton00219OnRelease(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00219OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00219OnRelease)

	/*PLCから読出ﾎﾞﾀﾝ押下	*/
	PlcBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00001_GButton00231OnPress(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/*ﾌﾚｰﾑﾍﾟｰｼﾞ初期化*/
	FrameChangeBtnOnRelease(pSelf, CONFIG_PAGE_SAMPTRG);
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00231OnPress)
	/*ﾄﾘｶﾞ&ｻﾝﾌﾟﾘﾝｸﾞﾀﾌﾞ*/ 
	GSCRScript00001(pSelf);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00231OnPress)
	return TRUE;
}

long GPanel00001_GButton00232OnPress(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/*ﾌﾚｰﾑﾍﾟｰｼﾞ初期化*/
	FrameChangeBtnOnRelease(pSelf, CONFIG_PAGE_BIT);
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00232OnPress)
	/*接点ｱﾄﾞﾚｽﾀﾌﾞ*/ 
	GSCRScript00003(pSelf);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00232OnPress)
	return TRUE;
}

long GPanel00001_GButton00233OnPress(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/*ﾌﾚｰﾑﾍﾟｰｼﾞ初期化*/
	FrameChangeBtnOnRelease(pSelf, CONFIG_PAGE_HOST);
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00233OnPress)
	/*ﾎｽﾄ選択ﾀﾌﾞ*/ 
	GSCRScript00004(pSelf);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00233OnPress)
	return TRUE;
}

long GPanel00001_GButton00372OnPress(GPanel00001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/*ﾌﾚｰﾑﾍﾟｰｼﾞ初期化*/
	FrameChangeBtnOnRelease(pSelf, CONFIG_PAGE_CHANNEL);
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00372OnPress)
	/*ﾁｬﾈﾙｱﾄﾞﾚｽﾀﾌﾞ*/ 
	GSCRScript00002(pSelf);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001_GButton00372OnPress)
	return TRUE;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

/**************************************************************************/
/***	初期化処理														***/
/**************************************************************************/
static	void	Initialize_GPanel00001(void *pSelf)
{
#if		(GUISTATE_USE != 0)
	WORD			i;
	GTCHAR			szNull[32] = {0};
	GButton			*pBtn = NULL;
	GTextBox		*pText = NULL;
	unsigned long	ulColor = 8;	/*DISABLE時文字色（濃い灰色）*/
	WORD			wNowState	= GetDTCtrlNowStatus();		/*現在状態取得	*/
	/*初期表示ﾌﾚｰﾑﾍﾟｰｼﾞ番号設定*/
	setCurrentFramePage(0);
#endif/*(GUISTATE_USE != 0)*/
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝﾃﾞｰﾀ保存		*/
	SaveConfigData();
	/*ﾎｽﾄ名表示ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得	*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtHostName);
	if (NULL != pText) {
		/*ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ保存		*/
		setConfigHostNameCtrl(pText);
		/*初期化済みならﾎｽﾄ名表示	*/
		if (DATATRACE_SELECT_INIT != getSelectedHostNo()) {
			GTextBox_SetString(pText, getHostName(getSelectedHostNo()));
		}
		else {
			GTextBox_SetString(pText, szNull);
		}
	}
	else {
		setConfigHostNameCtrl(NULL);
	}
#if		(GUISTATE_USE != 0)
	/*現在のﾄﾚｰｽ状態により、ﾎﾞﾀﾝｺﾝﾄﾛｰﾙ制御	*/
	if (
		(ID_MAIN_STATE_SAMP		== wNowState)	||		/*ｻﾝﾌﾟﾘﾝｸﾞ		*/
		(ID_MAIN_STATE_TRIGGER	== wNowState)	||		/*ﾄﾘｶﾞ済み		*/
		(DATATRACE_SELECT_INIT	== getSelectedHostNo())	/*登録ﾎｽﾄなし	*/
		) {
		for (i = 0; 0xFFFF != gwPanelEnableCtrlBtn[i]; i++) {
			/*OK,PLCから読込ﾎﾞﾀﾝDISABLE*/
			pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelEnableCtrlBtn[i]);
			if (NULL != pBtn) {
				GButton_SetEnableStatus(pBtn, FALSE);
				GActButtonSetStringColor(pBtn, ulColor);
			}
		}
	}
#endif/*(GUISTATE_USE != 0)*/
}

/**************************************************************************/
/***	OKﾎﾞﾀﾝ押下														***/
/**************************************************************************/
static	void	OkBtnOnRelease(void *pSelf)
{
	short		nRet = 0, i;
	GPanel		*pPanel = NULL;
	long		lScrNo = 0;
	/*登録ﾎｽﾄありか？*/
	if (DATATRACE_SELECT_INIT == getSelectedHostNo()) {
		/*ﾎｽﾄなしなので、ｷｬﾝｾﾙ終了	*/
		CancelBtnOnRelease(pSelf);
		return;
	}
	/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ設定*/
	nRet = SetTraceParam();
	if (0 == nRet) {
		/*設定OKなら、設定ﾃﾞｰﾀをﾊﾞｯｸｱｯﾌﾟ*/
		SaveConfigData();
		/*読込済みﾃﾞｰﾀ点数初期化		*/
		setBitDataCount(0);
		setChannelDataCount(0);
		/*表示ﾃﾞｰﾀ初期化*/
		setDrawDefaultSetting();
		/*本画面表示元画面番号取得*/
		lScrNo = getSaveScreenNo();
#if		(GUISTATE_USE != 0)
		/*設定初期化ｲﾍﾞﾝﾄ送信*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_SET, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
		/*遷移先画面ﾁｪｯｸ*/
		lScrNo = chgScreenNo(lScrNo);
		/*OKﾎﾞﾀﾝ押下 前画面に戻る*/
		GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, lScrNo, 0) , FALSE);
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		MessageBoxByID(MB_OK, getErrStringID((WORD)nRet));
	}
}

/**************************************************************************/
/***	ｷｬﾝｾﾙﾎﾞﾀﾝ押下													***/
/**************************************************************************/
static	void	CancelBtnOnRelease(void *pSelf)
{
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝﾃﾞｰﾀを元に戻す*/
	BackConfigData();
	/*本画面表示元画面番号取得*/
	long	lScrNo = getSaveScreenNo();
	/*遷移先画面ﾁｪｯｸ*/
	lScrNo = chgScreenNo(lScrNo);
	/*前画面に戻る*/
	GESetEvent(GECreateEventMessage(GM_SHOWPANEL, NULL, lScrNo, 0) , FALSE);
}

/**************************************************************************/
/***	PLCから読込押下													***/
/**************************************************************************/
static	void	PlcBtnOnRelease(void *pSelf)
{
	short		nRet = 0, i;
	GPanel		*pPanel = NULL;
	/*ﾄﾚｰｽﾊﾟﾗﾒｰﾀ読出*/
	nRet = GetTraceParam();
	if (0 == nRet) {
		/*正しく読み込めた場合、各画面に設定を反映	*/
		for (i = 0; ; i++) {
			if (i == getCurrentFramePage()) {
				continue;
			}
			/*ﾊﾟﾈﾙﾎﾟｲﾝﾀ取得*/
			pPanel = GSGetFramePanel((GPanel*)pSelf, FRAME00001, (i + 1));
			/*ﾊﾟﾈﾙﾎﾟｲﾝﾀ取得ﾁｪｯｸ*/
			if (NULL != pPanel) {
				/*各画面に設定を反映*/
				switch (i) {
				case 0:			/*ﾄﾘｶﾞ&ｻﾝﾌﾟﾘﾝｸﾞ	*/
					Initialize_GPanel00001Frame00001Panel000((void*)pPanel);
					break;
				case 1:			/*ﾁｬﾈﾙｱﾄﾞﾚｽ		*/
					Initialize_GPanel00001Frame00001Panel001((void*)pPanel);
					break;
				case 2:			/*接点ｱﾄﾞﾚｽ		*/
					Initialize_GPanel00001Frame00001Panel002((void*)pPanel);
					break;
				case 3:			/*ﾎｽﾄ選択	処理ﾅｼ	*/
				default:
					break;
				}
			}
			else {
				break;
			}
		}
		/*最前面画面の初期処理実行*/
		pPanel = GSGetFramePanel((GPanel*)pSelf, FRAME00001, (getCurrentFramePage() + 1));
		/*ﾊﾟﾈﾙﾎﾟｲﾝﾀ取得ﾁｪｯｸ*/
		if (NULL != pPanel) {
			/*各画面に設定を反映*/
			switch (getCurrentFramePage()) {
			case 0:			/*ﾄﾘｶﾞ&ｻﾝﾌﾟﾘﾝｸﾞ	*/
				Initialize_GPanel00001Frame00001Panel000((void*)pPanel);
				break;
			case 1:			/*ﾁｬﾈﾙｱﾄﾞﾚｽ		*/
				Initialize_GPanel00001Frame00001Panel001((void*)pPanel);
				break;
			case 2:			/*接点ｱﾄﾞﾚｽ		*/
				Initialize_GPanel00001Frame00001Panel002((void*)pPanel);
				break;
			case 3:			/*ﾎｽﾄ選択	処理ﾅｼ	*/
			default:
				break;
			}
		}
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		MessageBoxByID(MB_OK, getErrStringID((WORD)nRet));
	}
}

/**************************************************************************/
/***	各ﾌﾚｰﾑﾍﾟｰｼﾞ切換ﾎﾞﾀﾝ押下											***/
/**************************************************************************/
static	void	FrameChangeBtnOnRelease(void *pSelf, WORD wChangePage)
{
	/*ﾌﾚｰﾑﾍﾟｰｼﾞｵﾌﾞｼﾞｪｸﾄ取得*/
	GPanel		*pPanel = GSGetFramePanel((GPanel*)pSelf, FRAME00001, (wChangePage + 1));
	if (NULL != pPanel) {
		/*各画面に設定を反映*/
		switch (wChangePage) {
		case CONFIG_PAGE_SAMPTRG:			/*ﾄﾘｶﾞ&ｻﾝﾌﾟﾘﾝｸﾞ	*/
			Initialize_GPanel00001Frame00001Panel000((void*)pPanel);
			break;
		case CONFIG_PAGE_CHANNEL:			/*ﾁｬﾈﾙｱﾄﾞﾚｽ		*/
			Initialize_GPanel00001Frame00001Panel001((void*)pPanel);
			break;
		case CONFIG_PAGE_BIT:				/*接点ｱﾄﾞﾚｽ		*/
			Initialize_GPanel00001Frame00001Panel002((void*)pPanel);
			break;
		case CONFIG_PAGE_HOST:				/*ﾎｽﾄ選択	処理ﾅｼ	*/
		default:
			break;
		}
	}
	/*ﾌﾚｰﾑﾍﾟｰｼﾞ番号設定*/
	setCurrentFramePage(wChangePage);
}

#ifdef __cplusplus
};
#endif
