#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00006.h"
#include "gbasiccontrol.h"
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

#define GUISTATE_USE 1

#if		(GUISTATE_USE != 0)
#include "GUIState/DTCtrl/DataTraceCtrlMain.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain_def.h"
#include "GUIState/Protocol/ProtocolMain.h"
#include "GUIState/Protocol/ProtocolMain_def.h"
#endif/*(GUISTATE_USE != 0)*/

#include "CommonDataTrace.h"
#include "DevMonCommon.h"

/**************************************************************************/
/***	関数宣言												***/
/**************************************************************************/
static	void	Initialize_GPanel00006(void *pSelf);
static	void	Terminate_GPanel00006(void *pSelf);

static	void	SetInitData(void *pSelf);
static	void	SetData(void *pSelf);
static	void	IndicateRegistHost(void *pSelf, WORD wLine);
static	void	IndicateRegistDev(void *pSelf, WORD wLine);
static	void	IndicateRegistAddr(void *pSelf, WORD wLine);
static	void	IndicateRegistMode(void *pSelf, WORD wLine);
static	void	IndicateRegistData(void *pSelf, WORD wLine);

#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00006.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwPanelRegistItemID[][DEVMON_REGIST_ITEM_MAX] =
{	/*ﾎｽﾄ選択						ﾓｰﾄﾞ							Ch種別							ｱﾄﾞﾚｽ							FLG									HEX								BIN								文字	*/
	{IDX_GPANEL00006_GTEXTBOX00013,	IDX_GPANEL00006_GTEXTBOX00014,	IDX_GPANEL00006_GTEXTBOX00015,	IDX_GPANEL00006_GTEXTBOX00016,	IDX_GPANEL00006_GTEXTBOX00199,	IDX_GPANEL00006_GTEXTBOX00018,	IDX_GPANEL00006_GTEXTBOX00019,	IDX_GPANEL00006_GTEXTBOX00020},
	{IDX_GPANEL00006_GTEXTBOX00023,	IDX_GPANEL00006_GTEXTBOX00024,	IDX_GPANEL00006_GTEXTBOX00025,	IDX_GPANEL00006_GTEXTBOX00026,	IDX_GPANEL00006_GTEXTBOX00200,	IDX_GPANEL00006_GTEXTBOX00028,	IDX_GPANEL00006_GTEXTBOX00029,	IDX_GPANEL00006_GTEXTBOX00030},
	{IDX_GPANEL00006_GTEXTBOX00033,	IDX_GPANEL00006_GTEXTBOX00034,	IDX_GPANEL00006_GTEXTBOX00035,	IDX_GPANEL00006_GTEXTBOX00036,	IDX_GPANEL00006_GTEXTBOX00201,	IDX_GPANEL00006_GTEXTBOX00038,	IDX_GPANEL00006_GTEXTBOX00039,	IDX_GPANEL00006_GTEXTBOX00040},
	{IDX_GPANEL00006_GTEXTBOX00043,	IDX_GPANEL00006_GTEXTBOX00044,	IDX_GPANEL00006_GTEXTBOX00045,	IDX_GPANEL00006_GTEXTBOX00046,	IDX_GPANEL00006_GTEXTBOX00202,	IDX_GPANEL00006_GTEXTBOX00048,	IDX_GPANEL00006_GTEXTBOX00049,	IDX_GPANEL00006_GTEXTBOX00050},
	{IDX_GPANEL00006_GTEXTBOX00053,	IDX_GPANEL00006_GTEXTBOX00054,	IDX_GPANEL00006_GTEXTBOX00055,	IDX_GPANEL00006_GTEXTBOX00056,	IDX_GPANEL00006_GTEXTBOX00203,	IDX_GPANEL00006_GTEXTBOX00058,	IDX_GPANEL00006_GTEXTBOX00059,	IDX_GPANEL00006_GTEXTBOX00060},
	{IDX_GPANEL00006_GTEXTBOX00063,	IDX_GPANEL00006_GTEXTBOX00064,	IDX_GPANEL00006_GTEXTBOX00065,	IDX_GPANEL00006_GTEXTBOX00066,	IDX_GPANEL00006_GTEXTBOX00204,	IDX_GPANEL00006_GTEXTBOX00068,	IDX_GPANEL00006_GTEXTBOX00069,	IDX_GPANEL00006_GTEXTBOX00070},
	{IDX_GPANEL00006_GTEXTBOX00073,	IDX_GPANEL00006_GTEXTBOX00074,	IDX_GPANEL00006_GTEXTBOX00075,	IDX_GPANEL00006_GTEXTBOX00076,	IDX_GPANEL00006_GTEXTBOX00205,	IDX_GPANEL00006_GTEXTBOX00078,	IDX_GPANEL00006_GTEXTBOX00079,	IDX_GPANEL00006_GTEXTBOX00080},
	{IDX_GPANEL00006_GTEXTBOX00082,	IDX_GPANEL00006_GTEXTBOX00083,	IDX_GPANEL00006_GTEXTBOX00084,	IDX_GPANEL00006_GTEXTBOX00085,	IDX_GPANEL00006_GTEXTBOX00206,	IDX_GPANEL00006_GTEXTBOX00087,	IDX_GPANEL00006_GTEXTBOX00088,	IDX_GPANEL00006_GTEXTBOX00089},
	{IDX_GPANEL00006_GTEXTBOX00091,	IDX_GPANEL00006_GTEXTBOX00092,	IDX_GPANEL00006_GTEXTBOX00093,	IDX_GPANEL00006_GTEXTBOX00094,	IDX_GPANEL00006_GTEXTBOX00207,	IDX_GPANEL00006_GTEXTBOX00096,	IDX_GPANEL00006_GTEXTBOX00097,	IDX_GPANEL00006_GTEXTBOX00098},
	{IDX_GPANEL00006_GTEXTBOX00100,	IDX_GPANEL00006_GTEXTBOX00101,	IDX_GPANEL00006_GTEXTBOX00102,	IDX_GPANEL00006_GTEXTBOX00103,	IDX_GPANEL00006_GTEXTBOX00208,	IDX_GPANEL00006_GTEXTBOX00105,	IDX_GPANEL00006_GTEXTBOX00106,	IDX_GPANEL00006_GTEXTBOX00107},
	{IDX_GPANEL00006_GTEXTBOX00109,	IDX_GPANEL00006_GTEXTBOX00110,	IDX_GPANEL00006_GTEXTBOX00111,	IDX_GPANEL00006_GTEXTBOX00112,	IDX_GPANEL00006_GTEXTBOX00209,	IDX_GPANEL00006_GTEXTBOX00114,	IDX_GPANEL00006_GTEXTBOX00115,	IDX_GPANEL00006_GTEXTBOX00116},
	{IDX_GPANEL00006_GTEXTBOX00118,	IDX_GPANEL00006_GTEXTBOX00119,	IDX_GPANEL00006_GTEXTBOX00120,	IDX_GPANEL00006_GTEXTBOX00121,	IDX_GPANEL00006_GTEXTBOX00210,	IDX_GPANEL00006_GTEXTBOX00123,	IDX_GPANEL00006_GTEXTBOX00124,	IDX_GPANEL00006_GTEXTBOX00125},
	{IDX_GPANEL00006_GTEXTBOX00127,	IDX_GPANEL00006_GTEXTBOX00128,	IDX_GPANEL00006_GTEXTBOX00129,	IDX_GPANEL00006_GTEXTBOX00130,	IDX_GPANEL00006_GTEXTBOX00211,	IDX_GPANEL00006_GTEXTBOX00132,	IDX_GPANEL00006_GTEXTBOX00133,	IDX_GPANEL00006_GTEXTBOX00134},
	{IDX_GPANEL00006_GTEXTBOX00136,	IDX_GPANEL00006_GTEXTBOX00137,	IDX_GPANEL00006_GTEXTBOX00138,	IDX_GPANEL00006_GTEXTBOX00139,	IDX_GPANEL00006_GTEXTBOX00212,	IDX_GPANEL00006_GTEXTBOX00141,	IDX_GPANEL00006_GTEXTBOX00142,	IDX_GPANEL00006_GTEXTBOX00143},
	{IDX_GPANEL00006_GTEXTBOX00145,	IDX_GPANEL00006_GTEXTBOX00146,	IDX_GPANEL00006_GTEXTBOX00147,	IDX_GPANEL00006_GTEXTBOX00148,	IDX_GPANEL00006_GTEXTBOX00213,	IDX_GPANEL00006_GTEXTBOX00150,	IDX_GPANEL00006_GTEXTBOX00151,	IDX_GPANEL00006_GTEXTBOX00152},
	{IDX_GPANEL00006_GTEXTBOX00154,	IDX_GPANEL00006_GTEXTBOX00155,	IDX_GPANEL00006_GTEXTBOX00156,	IDX_GPANEL00006_GTEXTBOX00157,	IDX_GPANEL00006_GTEXTBOX00214,	IDX_GPANEL00006_GTEXTBOX00159,	IDX_GPANEL00006_GTEXTBOX00160,	IDX_GPANEL00006_GTEXTBOX00161},
	{IDX_GPANEL00006_GTEXTBOX00163,	IDX_GPANEL00006_GTEXTBOX00164,	IDX_GPANEL00006_GTEXTBOX00165,	IDX_GPANEL00006_GTEXTBOX00166,	IDX_GPANEL00006_GTEXTBOX00215,	IDX_GPANEL00006_GTEXTBOX00168,	IDX_GPANEL00006_GTEXTBOX00169,	IDX_GPANEL00006_GTEXTBOX00170},
	{IDX_GPANEL00006_GTEXTBOX00172,	IDX_GPANEL00006_GTEXTBOX00173,	IDX_GPANEL00006_GTEXTBOX00174,	IDX_GPANEL00006_GTEXTBOX00175,	IDX_GPANEL00006_GTEXTBOX00216,	IDX_GPANEL00006_GTEXTBOX00177,	IDX_GPANEL00006_GTEXTBOX00178,	IDX_GPANEL00006_GTEXTBOX00179},
	{IDX_GPANEL00006_GTEXTBOX00181,	IDX_GPANEL00006_GTEXTBOX00182,	IDX_GPANEL00006_GTEXTBOX00183,	IDX_GPANEL00006_GTEXTBOX00184,	IDX_GPANEL00006_GTEXTBOX00217,	IDX_GPANEL00006_GTEXTBOX00186,	IDX_GPANEL00006_GTEXTBOX00187,	IDX_GPANEL00006_GTEXTBOX00188},
	{IDX_GPANEL00006_GTEXTBOX00190,	IDX_GPANEL00006_GTEXTBOX00191,	IDX_GPANEL00006_GTEXTBOX00192,	IDX_GPANEL00006_GTEXTBOX00193,	IDX_GPANEL00006_GTEXTBOX00218,	IDX_GPANEL00006_GTEXTBOX00195,	IDX_GPANEL00006_GTEXTBOX00196,	IDX_GPANEL00006_GTEXTBOX00197},
};

static	ULONG	gulRegistItemReadNum[] = {8, 4, 3, 1, 1, 1, 8, 1};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00006_VMT, pSelf)


//{{FUNCTION_TABLE_TABLE
static const GPanel00006_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00006_MessageProcedure,
	GPanel00006_CallBackMessageProcedure,
	GPanel00006_GetType,
	GPanel00006_GetID,
	GPanel00006_GetXPosition,
	GPanel00006_GetYPosition,
	GPanel00006_GetPosition,
	GPanel00006_GetWidth,
	GPanel00006_GetHeight,
	GPanel00006_GetSize,
	GPanel00006_SetBounds,
	GPanel00006_GetBounds,
	GPanel00006_CalcClientRect,
	GPanel00006_GetClientRect,
	GPanel00006_ClientToScreen,
	GPanel00006_GetStyle,
	GPanel00006_SetVisibleStatus,
	GPanel00006_GetVisibleStatus,
	GPanel00006_SetEnableStatus,
	GPanel00006_GetEnableStatus,
	GPanel00006_SetConsumableStatus,
	GPanel00006_GetConsumableStatus,
	GPanel00006_SetCaptionStatus,
	GPanel00006_GetCaptionStatus,
	GPanel00006_SetFocusStatus,
	GPanel00006_GetFocusStatus,
	GPanel00006_SetStyleStatus,
	GPanel00006_GetStyleStatus,
	GPanel00006_SetParent,
	GPanel00006_GetParent,
	GPanel00006_SetFocusInformation,
	GPanel00006_GetFocusInformation,
	GPanel00006_Create,
	GPanel00006_Delete,
	GPanel00006_ImportProperty,
	GPanel00006_ExportProperty,
	GPanel00006_Paint,
	GPanel00006_OnDraw,
	GPanel00006_OnNcDraw,
	GPanel00006_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00006_MouseMove,
	GPanel00006_OnMouseMove,
	GPanel00006_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00006_LButtonPress,
	GPanel00006_OnLButtonPress,
	GPanel00006_OnNcLButtonPress,
	GPanel00006_LButtonRelease,
	GPanel00006_OnLButtonRelease,
	GPanel00006_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00006_RButtonPress,
	GPanel00006_OnRButtonPress,
	GPanel00006_OnNcRButtonPress,
	GPanel00006_RButtonRelease,
	GPanel00006_OnRButtonRelease,
	GPanel00006_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00006_KeyPress,
	GPanel00006_KeyRelease,
	GPanel00006_SetFocus,
	GPanel00006_KillFocus,
	GPanel00006_Timer,
	GPanel00006_User,
	GPanel00006_Char,
	GPanel00006_Close,
	GPanel00006_DeleteChild,
	GPanel00006_SetMemorySpace,
	GPanel00006_GetMemorySpace,
	GPanel00006_SetDrawForceStatus,
	GPanel00006_GetDrawForceStatus,
	GPanel00006_SetRedrawStatus,
	GPanel00006_GetRedrawStatus,
	GPanel00006_ClearDrawStatus,
	GPanel00006_AddDirtyRect,
	GPanel00006_SetPrevTimerObject,
	GPanel00006_GetPrevTimerObject,
	GPanel00006_SetNextTimerObject,
	GPanel00006_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00006_AddDirtyRectLayer,
	GPanel00006_SetDrawForceStatusLayer,
	GPanel00006_GetDrawForceStatusLayer,
	GPanel00006_SetRedrawStatusLayer,
	GPanel00006_GetRedrawStatusLayer,
	GPanel00006_SetLayerID,
	GPanel00006_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00006_HoldImageData,
	GPanel00006_GetImageData,
	GPanel00006_CleanImageData,
	GPanel00006_Active,
	GPanel00006_OnActive,
	GPanel00006_SetActiveStatus,
	GPanel00006_GetActiveStatus,

	GPanel00006_OnCreate,
	GPanel00006_PreDelete,
	GPanel00006_PreKeyPress,
	GPanel00006_PreKeyRelease,
	GPanel00006_OnUser,
	GPanel00006_PrePress,
	GPanel00006_PreRelease,
	GPanel00006_PrePaint,
	GPanel00006_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00006_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00006_OnUpdateDB,
	GPanel00006_IsMousePointInBounds,

	GPanel00006_SetBackGroundDesign,
	GPanel00006_GetBackGroundDesign,
	GPanel00006_CreateChildren,
	GPanel00006_AddChild,
	GPanel00006_DeleteAllChildren,
	GPanel00006_GetChild,
	GPanel00006_GetChildList,
	GPanel00006_DrawChildren,
	GPanel00006_DrawBackGround,
	GPanel00006_SetActiveChild,
	GPanel00006_GetActiveChild,
	GPanel00006_EndModal,
	GPanel00006_AddBlinkControl,
	GPanel00006_RemoveBlinkControl,
	GPanel00006_AddScrollControl,
	GPanel00006_RemoveScrollControl,
	GPanel00006_SetPictureData,
	GPanel00006_GetPictureData,
	GPanel00006_GetPositionChild,
	GPanel00006_SetNoResponseBaseArea,
	GPanel00006_GetNoResponseBaseArea,
	GPanel00006_SetReleaseType,
	GPanel00006_GetReleaseType,
	GPanel00006_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00006_VMT *GWGetGPanel00006VMT( void )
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
 *	<Explanation>	:	GPanel00006オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00006* GWNewGPanel00006( void )
{
	unsigned char ucType,ucPlane;
	GPanel00006 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00006*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00006));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00006) );
	GWInitGPanel00006( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00006* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00006オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00006( GPanel00006* pSelf )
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
GClassMP( GPanel00006 )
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
GBaseWindow* GPanel00006_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00006*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00006 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00006_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00006_VMT,pSelf )->AddChild( pSelf, pChild );
		((GPanel00006*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GPanel00006(pSelf);

	return TRUE;
}


long GPanel00006_GButton00001OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00001OnRelease)

	/*連続ﾓﾆﾀﾎﾞﾀﾝ押下*/
	ContMonBtnOnRelease(pSelf, GPanel00006_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00006_ScrNo);
	/*後始末*/
	Terminate_GPanel00006(pSelf);

	return TRUE;
}

long GPanel00006_GButton00002OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00002OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00002OnRelease)

	/*故障情報ﾎﾞﾀﾝ押下*/
	ErrorInfoBtnOnRelease(pSelf, GPanel00006_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00006_ScrNo);
	/*後始末*/
	Terminate_GPanel00006(pSelf);

	return TRUE;
}

long GPanel00006_GButton00003OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00003OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00003OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽﾎﾞﾀﾝ押下*/
	SwitchBoxBtnOnRelease(pSelf, GPanel00006_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00006_ScrNo);
	/*後始末*/
	Terminate_GPanel00006(pSelf);

	return TRUE;
}

long GPanel00006_GButton00004OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00004OnRelease)

	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下*/
	EndDevMonBtnOnRelease(pSelf, GPanel00006_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00006_ScrNo);
	/*後始末*/
	Terminate_GPanel00006(pSelf);

	return TRUE;
}

long GPanel00006_GButton00021OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00021OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00021OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_0, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00031OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00031OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00031OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_1, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00041OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00041OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00041OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_2, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00051OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00051OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00051OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_3, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00061OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00061OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00061OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_4, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00071OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00071OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00071OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_5, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00081OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00081OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00081OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_6, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00090OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00090OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00090OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_7, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00099OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00099OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00099OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_8, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00108OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00108OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00108OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_9, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00117OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00117OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00117OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_10, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00126OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00126OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00126OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_11, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00135OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00135OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00135OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_12, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00144OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00144OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00144OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_13, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00153OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00153OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00153OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_14, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00162OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00162OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00162OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_15, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00171OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00171OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00171OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_16, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00180OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00180OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00180OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_17, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00189OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00189OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00189OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_18, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GButton00198OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00198OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GButton00198OnRelease)

	/*変更ﾎﾞﾀﾝ押下*/
	ChangeChannelValue(pSelf, REGIST_SELECT_INDEX_19, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00013OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00013OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_0, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00014OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00014OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00014OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_0, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00015OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00015OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00015OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_0, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00016OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00016OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00016OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_0, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00023OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00023OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00023OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_1, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00024OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00024OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00024OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_1, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00025OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00025OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00025OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_1, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00026OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00026OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00026OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_1, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00033OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00033OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00033OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_2, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00034OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00034OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00034OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_2, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00035OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00035OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00035OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_2, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00036OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00036OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00036OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_2, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00043OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00043OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00043OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_3, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00044OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00044OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00044OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_3, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00045OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00045OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00045OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_3, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00046OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00046OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00046OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_3, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00053OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00053OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00053OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_4, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00054OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00054OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00054OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_4, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00055OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00055OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00055OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_4, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00056OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00056OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00056OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_4, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00063OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00063OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00063OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_5, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00064OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00064OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00064OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_5, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00065OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00065OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00065OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_5, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00066OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00066OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00066OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_5, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00073OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00073OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00073OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_6, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00074OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00074OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00074OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_6, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00075OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00075OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00075OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_6, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00076OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00076OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00076OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_6, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00082OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00082OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00082OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_7, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00083OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00083OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00083OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_7, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00084OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00084OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00084OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_7, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00085OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00085OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00085OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_7, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00091OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00091OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00091OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_8, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00092OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00092OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00092OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_8, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00093OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00093OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00093OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_8, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00094OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00094OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00094OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_8, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00100OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00100OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00100OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_9, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00101OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00101OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00101OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_9, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00102OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00102OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00102OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_9, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00103OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00103OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00103OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_9, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00109OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00109OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00109OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_10, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00110OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00110OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00110OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_10, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00111OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00111OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00111OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_10, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00112OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00112OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00112OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_10, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00118OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00118OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00118OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_11, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00119OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00119OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00119OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_11, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00120OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00120OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00120OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_11, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00121OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00121OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00121OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_11, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00127OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00127OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00127OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_12, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00128OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00128OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00128OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_12, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00129OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00129OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00129OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_12, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00130OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00130OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00130OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_12, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00136OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00136OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00136OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_13, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00137OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00137OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00137OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_13, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00138OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00138OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00138OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_13, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00139OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00139OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00139OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_13, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00145OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00145OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00145OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_14, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00146OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00146OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00146OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_14, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00147OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00147OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00147OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_14, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00148OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00148OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00148OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_14, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00154OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00154OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00154OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_15, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00155OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00155OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00155OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_15, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00156OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00156OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00156OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_15, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00157OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00157OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00157OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_15, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00163OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00163OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00163OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_16, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00164OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00164OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00164OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_16, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00165OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00165OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00165OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_16, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00166OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00166OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00166OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_16, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00172OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00172OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00172OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_17, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00173OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00173OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00173OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_17, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00174OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00174OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00174OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_17, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00175OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00175OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00175OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_17, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00181OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00181OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00181OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_18, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00182OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00182OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00182OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_18, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00183OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00183OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00183OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_18, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00184OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00184OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00184OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_18, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00190OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00190OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00190OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, REGIST_SELECT_INDEX_19, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00191OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00191OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00191OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, REGIST_SELECT_INDEX_19, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00192OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00192OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00192OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_19, GPanel00006_ScrNo);

	return TRUE;
}

long GPanel00006_GTextBox00193OnRelease(GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00193OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_GTextBox00193OnRelease)

	/*CH選択押下*/
	SelectChannel(pSelf, REGIST_SELECT_INDEX_19, GPanel00006_ScrNo);

	return TRUE;
}


void GPanel00006_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_OnCreate)

	/*OnCreateﾊﾝﾄﾞﾗ*/
	OnCreateDevMonProc(pSelf, GPanel00006_ScrNo);

	return;
}

void GPanel00006_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00006_ScrNo);

	return;
}

void GPanel00006_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00006_OnTimer)

	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00006_ScrNo);
	/*OnTimerﾊﾝﾄﾞﾗ*/
	OnTimerDevMonProc(pSelf, usTimerID);
	/*表示更新*/
	SetInitData(pSelf);
	SetData(pSelf);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00006_ScrNo);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GPanel00006(void *pSelf)
{
	WORD		i, j;
	void		*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00006_ScrNo);
	/*ﾓﾆﾀｱﾄﾞﾚｽ数保存*/
	saveRegistMonCnt();
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < REGIST_ITEM_LINE_NUM_MAX; i++) {
		for (j = 0; j < DEVMON_REGIST_ITEM_MAX; j++) {
			/*表示行数異常はｸﾘｱ*/
			if (i >= getRegistMonCnt()) {
				pCtrl = NULL;
			}
			else {
				pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelRegistItemID[i][j]);
			}
			setRegistItemPtr(pCtrl, i, j);
		}
	}
	/*初期化処理*/
	InitializePanel(pSelf);
	/*初期表示*/
	SetInitData(pSelf);
}

static	void	Terminate_GPanel00006(void *pSelf)
{
	WORD		i, j;
	/*ｸﾞﾛｰﾊﾞﾙの制御ｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < REGIST_ITEM_LINE_NUM_MAX; i++) {
		for (j = 0; j < DEVMON_REGIST_ITEM_MAX; j++) {
			setRegistItemPtr(NULL, i, j);
		}
	}
}

static	void	SetInitData(void *pSelf)
{
	for (WORD i = 0; i < getRegistMonCnt(); i++) {
		IndicateRegistHost(pSelf, i);
		IndicateRegistDev(pSelf, i);
		IndicateRegistAddr(pSelf, i);
	}
}

static	void	SetData(void *pSelf)
{
	for (WORD i = 0; i < getRegistMonCnt(); i++) {
		IndicateRegistMode(pSelf, i);
		IndicateRegistData(pSelf, i);
	}
}

static	void	IndicateRegistHost(void *pSelf, WORD wLine)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_HOST);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmEntry[wLine];
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTHOST + (OFF_DMENT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_HOST],
							(short*)szWork
							);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateRegistDev(void *pSelf, WORD wLine)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_CH);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmEntry[wLine];
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
						AD_DMENTTYPE + (OFF_DMENT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_CH],
							(short*)szWork
							);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateRegistAddr(void *pSelf, WORD wLine)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_ADDR);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmEntry[wLine];
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			WORD	wVal = 0;
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTADR + (OFF_DMENT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_ADDR],
							(short*)&wVal
							);
			sprintf(szWork, "%d", wVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateRegistMode(void *pSelf, WORD wLine)
{
	void			*pCtrl = NULL;

	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_MODE);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmEntry[wLine];
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTMODE + (OFF_DMENT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_MODE],
							(short*)szWork
							);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateRegistData(void *pSelf, WORD wLine)
{
	void			*pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf = NULL;
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmEntry[wLine];
	/*---------------------------------------------------
		FLG
	---------------------------------------------------*/
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_FLG);
	if (NULL != pCtrl) {
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTFLG + (OFF_DMENTDAT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_FLG],
							(short*)szWork
							);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*---------------------------------------------------
		BIN
	---------------------------------------------------*/
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_BIN);
	if (NULL != pCtrl) {
		memset(szTextBuf, '\0', sizeof(szTextBuf));
		memset(szWork, '\0', sizeof(szWork));
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTBIN + (OFF_DMENTDAT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_BIN],
							(short*)szWork
							);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*---------------------------------------------------
		HEX
	---------------------------------------------------*/
	WORD	wHexVal = 0;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_HEX);
	if (NULL != pCtrl) {
		memset(szTextBuf, '\0', sizeof(szTextBuf));
		memset(szWork, '\0', sizeof(szWork));
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMENTDATA + (OFF_DMENTDAT * wLine),
							gulRegistItemReadNum[DEVMON_REGIST_ITEM_HEX],
							(short*)&wHexVal
							);
			sprintf(szWork, "%X", wHexVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*---------------------------------------------------
		文字　→　参照するﾃﾞｰﾀはHEXと同じ
	---------------------------------------------------*/
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getRegistItemPtr(wLine, DEVMON_REGIST_ITEM_STR);
	if (NULL != pCtrl) {
		memset(szTextBuf, '\0', sizeof(szTextBuf));
		memset(szWork, '\0', sizeof(szWork));
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			memcpy(szWork, (char*)&wHexVal, sizeof(WORD));
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}


#ifdef __cplusplus
};
#endif
