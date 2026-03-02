#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00007.h"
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

///#define	PDT_CONT_DEBUG_PRINT			1	///< エラー情報出力用
///#define	PDT_CONT_TIMER_DEBUG_PRINT		1	///< エラー情報出力用

#ifdef PDT_CONT_DEBUG_PRINT
#define	PDT_TRACE	printf
#else
#define	PDT_TRACE	noFunc
#endif

#ifdef PDT_CONT_TIMER_DEBUG_PRINT
#include <time.h>
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/

/**************************************************************************/
/***	関数宣言												***/
/**************************************************************************/
static	void	Initialize_GPanel00007(void *pSelf);
static	void	Terminate_GPanel00007(void *pSelf);

static	void	SetInitData(void *pSelf);
static	void	SetTitleData(void *pSelf);
static	void	SetMonitorTitle(void *pSelf, WORD wIndex);
static	void	SetData(void *pSelf);
static	void	ExecMonitorData(void *pSelf, WORD wIndex);
static	void	SetMonitorData(void *pSelf, WORD wIndex);
static	void	ChangeDevice(void *pSelf, WORD wIndex);

static	void	ContScrollUp(void *pSelf, WORD wIndex);
static	void	ContScrollDown(void *pSelf, WORD wIndex);
static	void	ContJump(void *pSelf, WORD wIndex);
static	void	ContSelectHost(void *pSelf, WORD wIndex);
static	void	ContSelectMode(void *pSelf, WORD wIndex);
static	void	ContSelectChannel(void *pSelf, WORD wIndex);

static	void	ContSetTimerEvent(void *pSelf);
#ifdef _UNICODE
static	long	MultiToWideChar(char *lpMultiByteStr, GTCHAR *lpWideCharStr, long lCount);
#endif	/*#ifdef _UNICODE*/

static	void	IndicateContHost(void *pSelf, WORD wIndex);
static	void	IndicateContDev(void *pSelf, WORD wIndex);
static	void	IndicateContAddr(void *pSelf, WORD wIndex);
static	void	IndicateContMode(void *pSelf, WORD wIndex);
static	void	IndicateContData(void *pSelf, WORD wIndex);

static	void	ClearData(void *pSelf, WORD wIndex);
static	void	SetDataColor(void *pSelf, WORD wIndex);


#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00007.prc"

/**************************************************************************/
/***	保存用変数														***/
/**************************************************************************/
static	WORD	*gpwSaveData = NULL;
static	bool	gbDataClearFlg[2] = {true, true};
static	WORD	gwMonitorIndex = 0;

const	WORD	gwDisableStrColor = 7;

/**************************************************************************/
/***	保存用変数設定・取得関数										***/
/**************************************************************************/
void	setClearFlg(WORD wIndex, bool bval)		{gbDataClearFlg[wIndex] = bval;};
bool	getClearFlg(WORD wIndex)				{return(gbDataClearFlg[wIndex]);};

enum {
	MONITOR_INDEX_UP = 0,
	MONITOR_INDEX_DOWN,
	MONITOR_INDEX_MAX
};

WORD	getMonitorIndex()						{return(gwMonitorIndex);}
void	setMonitorIndex(WORD wVal)				{gwMonitorIndex = wVal;}
void	setMonitorIndexReverse()				{
													if(0 == gwMonitorIndex) {gwMonitorIndex = 1;}
													else					{gwMonitorIndex = 0;}
												}

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwPanelContItemID[][DEVMON_CONT_ITEM_MAX] =
{	/*ﾎｽﾄ選択						ﾓｰﾄﾞ							Ch種別*/
	{IDX_GPANEL00007_GTEXTBOX00011,	IDX_GPANEL00007_GTEXTBOX00012,	IDX_GPANEL00007_GTEXTBOX00013},
	{IDX_GPANEL00007_GTEXTBOX00206,	IDX_GPANEL00007_GTEXTBOX00207,	IDX_GPANEL00007_GTEXTBOX00208},
};

static	CONTDATA_ID_TABLE_X	gwPanelContDataID[][CONT_ITEM_LINE_NUM_MAX] =
{
	{
		{IDX_GPANEL00007_GTEXTBOX00026, IDX_GPANEL00007_GTEXTBOX00027, IDX_GPANEL00007_GTEXTBOX00037},
		{IDX_GPANEL00007_GTEXTBOX00038, IDX_GPANEL00007_GTEXTBOX00039, IDX_GPANEL00007_GTEXTBOX00049},
		{IDX_GPANEL00007_GTEXTBOX00050, IDX_GPANEL00007_GTEXTBOX00051, IDX_GPANEL00007_GTEXTBOX00061},
		{IDX_GPANEL00007_GTEXTBOX00062, IDX_GPANEL00007_GTEXTBOX00063, IDX_GPANEL00007_GTEXTBOX00073},
		{IDX_GPANEL00007_GTEXTBOX00074, IDX_GPANEL00007_GTEXTBOX00075, IDX_GPANEL00007_GTEXTBOX00085},
		{IDX_GPANEL00007_GTEXTBOX00086, IDX_GPANEL00007_GTEXTBOX00087, IDX_GPANEL00007_GTEXTBOX00097},
		{IDX_GPANEL00007_GTEXTBOX00098, IDX_GPANEL00007_GTEXTBOX00099, IDX_GPANEL00007_GTEXTBOX00109},
		{IDX_GPANEL00007_GTEXTBOX00110, IDX_GPANEL00007_GTEXTBOX00111, IDX_GPANEL00007_GTEXTBOX00121},
		{IDX_GPANEL00007_GTEXTBOX00122, IDX_GPANEL00007_GTEXTBOX00123, IDX_GPANEL00007_GTEXTBOX00133},
		{IDX_GPANEL00007_GTEXTBOX00134, IDX_GPANEL00007_GTEXTBOX00135, IDX_GPANEL00007_GTEXTBOX00145},
		{IDX_GPANEL00007_GTEXTBOX00146, IDX_GPANEL00007_GTEXTBOX00147, IDX_GPANEL00007_GTEXTBOX00157},
		{IDX_GPANEL00007_GTEXTBOX00158, IDX_GPANEL00007_GTEXTBOX00159, IDX_GPANEL00007_GTEXTBOX00169},
		{IDX_GPANEL00007_GTEXTBOX00170, IDX_GPANEL00007_GTEXTBOX00171, IDX_GPANEL00007_GTEXTBOX00181},
		{IDX_GPANEL00007_GTEXTBOX00182, IDX_GPANEL00007_GTEXTBOX00183, IDX_GPANEL00007_GTEXTBOX00193},
		{IDX_GPANEL00007_GTEXTBOX00194, IDX_GPANEL00007_GTEXTBOX00195, IDX_GPANEL00007_GTEXTBOX00205},
	},
	{
		{IDX_GPANEL00007_GTEXTBOX00221, IDX_GPANEL00007_GTEXTBOX00222, IDX_GPANEL00007_GTEXTBOX00232},
		{IDX_GPANEL00007_GTEXTBOX00233, IDX_GPANEL00007_GTEXTBOX00234, IDX_GPANEL00007_GTEXTBOX00244},
		{IDX_GPANEL00007_GTEXTBOX00245, IDX_GPANEL00007_GTEXTBOX00246, IDX_GPANEL00007_GTEXTBOX00256},
		{IDX_GPANEL00007_GTEXTBOX00257, IDX_GPANEL00007_GTEXTBOX00258, IDX_GPANEL00007_GTEXTBOX00268},
		{IDX_GPANEL00007_GTEXTBOX00269, IDX_GPANEL00007_GTEXTBOX00270, IDX_GPANEL00007_GTEXTBOX00280},
		{IDX_GPANEL00007_GTEXTBOX00281, IDX_GPANEL00007_GTEXTBOX00282, IDX_GPANEL00007_GTEXTBOX00292},
		{IDX_GPANEL00007_GTEXTBOX00293, IDX_GPANEL00007_GTEXTBOX00294, IDX_GPANEL00007_GTEXTBOX00304},
		{IDX_GPANEL00007_GTEXTBOX00305, IDX_GPANEL00007_GTEXTBOX00306, IDX_GPANEL00007_GTEXTBOX00316},
		{IDX_GPANEL00007_GTEXTBOX00317, IDX_GPANEL00007_GTEXTBOX00318, IDX_GPANEL00007_GTEXTBOX00328},
		{IDX_GPANEL00007_GTEXTBOX00329, IDX_GPANEL00007_GTEXTBOX00330, IDX_GPANEL00007_GTEXTBOX00340},
		{IDX_GPANEL00007_GTEXTBOX00341, IDX_GPANEL00007_GTEXTBOX00342, IDX_GPANEL00007_GTEXTBOX00352},
		{IDX_GPANEL00007_GTEXTBOX00353, IDX_GPANEL00007_GTEXTBOX00354, IDX_GPANEL00007_GTEXTBOX00364},
		{IDX_GPANEL00007_GTEXTBOX00365, IDX_GPANEL00007_GTEXTBOX00366, IDX_GPANEL00007_GTEXTBOX00376},
		{IDX_GPANEL00007_GTEXTBOX00377, IDX_GPANEL00007_GTEXTBOX00378, IDX_GPANEL00007_GTEXTBOX00388},
		{IDX_GPANEL00007_GTEXTBOX00389, IDX_GPANEL00007_GTEXTBOX00390, IDX_GPANEL00007_GTEXTBOX00400},
	}
};

static	ULONG	gulContItemReadNum[] = {8, 4, 3};
static	ULONG	gulContDataReadNum[] = {1, 1, 10};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00007_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GPanel00007_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00007_MessageProcedure,
	GPanel00007_CallBackMessageProcedure,
	GPanel00007_GetType,
	GPanel00007_GetID,
	GPanel00007_GetXPosition,
	GPanel00007_GetYPosition,
	GPanel00007_GetPosition,
	GPanel00007_GetWidth,
	GPanel00007_GetHeight,
	GPanel00007_GetSize,
	GPanel00007_SetBounds,
	GPanel00007_GetBounds,
	GPanel00007_CalcClientRect,
	GPanel00007_GetClientRect,
	GPanel00007_ClientToScreen,
	GPanel00007_GetStyle,
	GPanel00007_SetVisibleStatus,
	GPanel00007_GetVisibleStatus,
	GPanel00007_SetEnableStatus,
	GPanel00007_GetEnableStatus,
	GPanel00007_SetConsumableStatus,
	GPanel00007_GetConsumableStatus,
	GPanel00007_SetCaptionStatus,
	GPanel00007_GetCaptionStatus,
	GPanel00007_SetFocusStatus,
	GPanel00007_GetFocusStatus,
	GPanel00007_SetStyleStatus,
	GPanel00007_GetStyleStatus,
	GPanel00007_SetParent,
	GPanel00007_GetParent,
	GPanel00007_SetFocusInformation,
	GPanel00007_GetFocusInformation,
	GPanel00007_Create,
	GPanel00007_Delete,
	GPanel00007_ImportProperty,
	GPanel00007_ExportProperty,
	GPanel00007_Paint,
	GPanel00007_OnDraw,
	GPanel00007_OnNcDraw,
	GPanel00007_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00007_MouseMove,
	GPanel00007_OnMouseMove,
	GPanel00007_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00007_LButtonPress,
	GPanel00007_OnLButtonPress,
	GPanel00007_OnNcLButtonPress,
	GPanel00007_LButtonRelease,
	GPanel00007_OnLButtonRelease,
	GPanel00007_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00007_RButtonPress,
	GPanel00007_OnRButtonPress,
	GPanel00007_OnNcRButtonPress,
	GPanel00007_RButtonRelease,
	GPanel00007_OnRButtonRelease,
	GPanel00007_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00007_KeyPress,
	GPanel00007_KeyRelease,
	GPanel00007_SetFocus,
	GPanel00007_KillFocus,
	GPanel00007_Timer,
	GPanel00007_User,
	GPanel00007_Char,
	GPanel00007_Close,
	GPanel00007_DeleteChild,
	GPanel00007_SetMemorySpace,
	GPanel00007_GetMemorySpace,
	GPanel00007_SetDrawForceStatus,
	GPanel00007_GetDrawForceStatus,
	GPanel00007_SetRedrawStatus,
	GPanel00007_GetRedrawStatus,
	GPanel00007_ClearDrawStatus,
	GPanel00007_AddDirtyRect,
	GPanel00007_SetPrevTimerObject,
	GPanel00007_GetPrevTimerObject,
	GPanel00007_SetNextTimerObject,
	GPanel00007_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00007_AddDirtyRectLayer,
	GPanel00007_SetDrawForceStatusLayer,
	GPanel00007_GetDrawForceStatusLayer,
	GPanel00007_SetRedrawStatusLayer,
	GPanel00007_GetRedrawStatusLayer,
	GPanel00007_SetLayerID,
	GPanel00007_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00007_HoldImageData,
	GPanel00007_GetImageData,
	GPanel00007_CleanImageData,
	GPanel00007_Active,
	GPanel00007_OnActive,
	GPanel00007_SetActiveStatus,
	GPanel00007_GetActiveStatus,

	GPanel00007_OnCreate,
	GPanel00007_PreDelete,
	GPanel00007_PreKeyPress,
	GPanel00007_PreKeyRelease,
	GPanel00007_OnUser,
	GPanel00007_PrePress,
	GPanel00007_PreRelease,
	GPanel00007_PrePaint,
	GPanel00007_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00007_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00007_OnUpdateDB,
	GPanel00007_IsMousePointInBounds,

	GPanel00007_SetBackGroundDesign,
	GPanel00007_GetBackGroundDesign,
	GPanel00007_CreateChildren,
	GPanel00007_AddChild,
	GPanel00007_DeleteAllChildren,
	GPanel00007_GetChild,
	GPanel00007_GetChildList,
	GPanel00007_DrawChildren,
	GPanel00007_DrawBackGround,
	GPanel00007_SetActiveChild,
	GPanel00007_GetActiveChild,
	GPanel00007_EndModal,
	GPanel00007_AddBlinkControl,
	GPanel00007_RemoveBlinkControl,
	GPanel00007_AddScrollControl,
	GPanel00007_RemoveScrollControl,
	GPanel00007_SetPictureData,
	GPanel00007_GetPictureData,
	GPanel00007_GetPositionChild,
	GPanel00007_SetNoResponseBaseArea,
	GPanel00007_GetNoResponseBaseArea,
	GPanel00007_SetReleaseType,
	GPanel00007_GetReleaseType,
	GPanel00007_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00007_VMT *GWGetGPanel00007VMT( void )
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
 *	<Explanation>	:	GPanel00007オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00007* GWNewGPanel00007( void )
{
	unsigned char ucType,ucPlane;
	GPanel00007 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00007*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00007));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00007) );
	GWInitGPanel00007( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00007* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00007オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00007( GPanel00007* pSelf )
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
GClassMP( GPanel00007 )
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
GBaseWindow* GPanel00007_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00007*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00007 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00007_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00007_VMT,pSelf )->AddChild( pSelf, pChild );
		((GPanel00007*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GPanel00007(pSelf);

	return TRUE;
}


long GPanel00007_GButton00000OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00000OnRelease)

	/*登録ﾓﾆﾀﾎﾞﾀﾝ押下*/
	RegistMonBtnOnRelease(pSelf, GPanel00007_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00007_ScrNo);
	/*後始末*/
	Terminate_GPanel00007(pSelf);

	return TRUE;
}

long GPanel00007_GButton00002OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00002OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00002OnRelease)

	/*故障情報ﾎﾞﾀﾝ押下*/
	ErrorInfoBtnOnRelease(pSelf, GPanel00007_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00007_ScrNo);
	/*後始末*/
	Terminate_GPanel00007(pSelf);

	return TRUE;
}

long GPanel00007_GButton00003OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00003OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00003OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽﾎﾞﾀﾝ押下*/
	SwitchBoxBtnOnRelease(pSelf, GPanel00007_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00007_ScrNo);
	/*後始末*/
	Terminate_GPanel00007(pSelf);

	return TRUE;
}

long GPanel00007_GButton00004OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00004OnRelease)

	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下*/
	EndDevMonBtnOnRelease(pSelf, GPanel00007_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00007_ScrNo);
	/*後始末*/
	Terminate_GPanel00007(pSelf);

	return TRUE;
}

long GPanel00007_GButton00005OnPress(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00005OnPress)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00005OnPress)

	/*ｽｸﾛｰﾙｱｯﾌﾟﾎﾞﾀﾝ押下*/
	ContScrollUp(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GButton00005OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00005OnRelease)
	return TRUE;
}

long GPanel00007_GButton00006OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00006OnRelease)

	/*JUMPﾎﾞﾀﾝ押下*/
	ContJump(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GButton00007OnPress(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00007OnPress)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00007OnPress)

	/*ｽｸﾛｰﾙﾀﾞｳﾝﾎﾞﾀﾝ押下*/
	ContScrollDown(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GButton00007OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00007OnRelease)
	return TRUE;
}

long GPanel00007_GButton00008OnPress(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00008OnPress)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00008OnPress)

	/*ｽｸﾛｰﾙｱｯﾌﾟﾎﾞﾀﾝ押下*/
	ContScrollUp(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}

long GPanel00007_GButton00008OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00008OnRelease)
	return TRUE;
}

long GPanel00007_GButton00009OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00009OnRelease)

	/*JUMPﾎﾞﾀﾝ押下*/
	ContJump(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}

long GPanel00007_GButton00010OnPress(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00010OnPress)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00010OnPress)

	/*ｽｸﾛｰﾙﾀﾞｳﾝﾎﾞﾀﾝ押下*/
	ContScrollDown(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}

long GPanel00007_GButton00010OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GButton00010OnRelease)
	return TRUE;
}

long GPanel00007_GTextBox00011OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00011OnRelease)

	/*ﾎｽﾄ選択押下*/
	ContSelectHost(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GTextBox00012OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00012OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00012OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	ContSelectMode(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GTextBox00013OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00013OnRelease)

	/*CH選択押下*/
	ContSelectChannel(pSelf, CONT_SELECT_INDEX_0);

	return TRUE;
}

long GPanel00007_GTextBox00206OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00206OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00206OnRelease)

	/*ﾎｽﾄ選択押下*/
	ContSelectHost(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}

long GPanel00007_GTextBox00207OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00207OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00207OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	ContSelectMode(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}

long GPanel00007_GTextBox00208OnRelease(GPanel00007 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00208OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_GTextBox00208OnRelease)

	/*CH選択押下*/
	ContSelectChannel(pSelf, CONT_SELECT_INDEX_1);

	return TRUE;
}


void GPanel00007_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_OnCreate)

	/*OnCreateﾊﾝﾄﾞﾗ*/
	OnCreateDevMonProc(pSelf, GPanel00007_ScrNo);

	return;
}

void GPanel00007_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00007_ScrNo);

	return;
}

void GPanel00007_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00007_OnTimer)

#ifdef PDT_CONT_TIMER_DEBUG_PRINT
time_t		timeOnTimer[8];
u_int32		tickOnTimer[8];
short		nTimeCnt = 0;
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/

	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*OnTimerﾊﾝﾄﾞﾗ*/
	OnTimerDevMonProc(pSelf, usTimerID);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
	/*表示更新*/
	SetTitleData(pSelf);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
	if (MONITOR_INDEX_MAX == getMonitorIndex()) {		/*画面表示後、最初は両方更新*/
		SetData(pSelf);
		setMonitorIndex(MONITOR_INDEX_UP);
	}
	else {												/*以後は、片方ずつ*/
		SetMonitorData(pSelf, getMonitorIndex());
		setMonitorIndexReverse();
	}
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);

#ifdef PDT_CONT_TIMER_DEBUG_PRINT
for (short i = 0; i < nTimeCnt; i++) {
	printf("GPanel00007_OnTimer: (%ld.%03ld) ---> [%d]\n", timeOnTimer[i]%100000, ( (tickOnTimer[i] & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 ), i);
}
printf("\n");
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GPanel00007(void *pSelf)
{
	WORD		i, j, k;
	void		*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00007_ScrNo);
	/*ﾓﾆﾀｱﾄﾞﾚｽ数保存*/
	saveContAddrCnt();
	/*ﾓﾆﾀ連続ｱﾄﾞﾚｽ点数保存*/
	saveContMonCnt();
	/*ﾓﾆﾀ連続ｱﾄﾞﾚｽ1行分点数保存*/
	saveContStepCnt();
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄ(ﾎｽﾄ、ﾓｰﾄﾞ、CH種別)をｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < getContAddrCnt(); i++) {
		for (j = 0; j < DEVMON_CONT_ITEM_MAX; j++) {
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelContItemID[i][j]);
			setContItemPtr(pCtrl, i, j);
		}
	}
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄ(ｱﾄﾞﾚｽ番号、ﾃﾞｰﾀ、文字列)をｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < getContAddrCnt(); i++) {
		for (j = 0; j < CONT_ITEM_LINE_NUM_MAX; j++) {
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelContDataID[i][j].wDev);
			setContDevPtr(pCtrl, i, j);
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelContDataID[i][j].wData);
			setContDataPtr(pCtrl, i, j);
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelContDataID[i][j].wStr);
			setContStrPtr(pCtrl, i, j);
		}
	}
	/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ初期化*/
	setMonitorIndex(MONITOR_INDEX_MAX);
	/*初期化処理*/
	InitializePanel(pSelf);
	/*ﾃﾞｰﾀの保存用ﾊﾞｯﾌｧ取得*/
	gpwSaveData = (WORD*)calloc((getContAddrCnt() * getContMonCnt()), sizeof(WORD));
	if (NULL == gpwSaveData) {
		/*終了ﾒｯｾｰｼﾞﾎﾟｽﾄ*/
		GESetEvent(GECreateEventMessage(GM_QUIT, NULL,  0, 0) , FALSE);
		return;
	}
	setClearFlg(0, true);
	setClearFlg(1, true);
	/*初期表示*/
	SetInitData(pSelf);
}

static	void	Terminate_GPanel00007(void *pSelf)
{
	WORD		i, j, k;
	/*ｸﾞﾛｰﾊﾞﾙの制御ｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄ(ﾎｽﾄ、ﾓｰﾄﾞ、CH種別)*/
	for (i = 0; i < DMON_100ADR; i++) {
		for (j = 0; j < DEVMON_CONT_ITEM_MAX; j++) {
			setContItemPtr(NULL, i, j);
		}
	}
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄ(ｱﾄﾞﾚｽ番号、ﾃﾞｰﾀ、文字列)*/
	for (i = 0; i < DMON_100ADR; i++) {
		for (j = 0; j < CONT_ITEM_LINE_NUM_MAX; j++) {
			setContDevPtr(NULL, i, j);			/*ｱﾄﾞﾚｽ番号*/
			setContDataPtr(NULL, i, j);		/*ﾃﾞｰﾀ*/
			setContStrPtr(NULL, i, j);
		}
	}
	/*ﾃﾞｰﾀの保存用ﾊﾞｯﾌｧ解放*/
	memory_free(gpwSaveData);
}

static	void	SetInitData(void *pSelf)
{
	for (WORD i = 0; i < getContAddrCnt(); i++) {
		IndicateContHost(pSelf, i);
		IndicateContDev(pSelf, i);
	}
}

static	void	SetTitleData(void *pSelf)
{
	for (WORD i = 0; i < getContAddrCnt(); i++) {
		SetMonitorTitle(pSelf, i);
	}
}

static	void	SetMonitorTitle(void *pSelf, WORD wIndex)
{
	IndicateContHost(pSelf, wIndex);
	IndicateContDev(pSelf, wIndex);
}

static	void	SetData(void *pSelf)
{
	for (WORD i = 0; i < getContAddrCnt(); i++) {
		SetMonitorData(pSelf, i);
	}
}

static	void	SetMonitorData(void *pSelf, WORD wIndex)
{
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*ﾎｽﾄ選択ﾁｪｯｸ*/
	if (pDmInf->nFlg) {
		/*ﾎｽﾄ選択済みならﾓｰﾄﾞ表示*/
		IndicateContMode(pSelf, wIndex);
		/*ﾃﾞﾊﾞｲｽ選択ﾁｪｯｸ*/
		if (pDmInf->nDevType > LDEV_NON) {
			/*ﾃﾞﾊﾞｲｽ選択済みならﾃﾞｰﾀ表示*/
			if (true == getClearFlg(wIndex)) {
				SetDataColor(pSelf, wIndex);
				IndicateContAddr(pSelf, wIndex);
			}
			IndicateContData(pSelf, wIndex);
		}
	}
}

static	void	ChangeDevice(void *pSelf, WORD wIndex)
{
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*ﾎｽﾄ選択ﾁｪｯｸ*/
	if (pDmInf->nFlg) {
		/*ﾃﾞﾊﾞｲｽ選択ﾁｪｯｸ*/
		if (pDmInf->nDevType > LDEV_NON) {
			/*OnTimerﾊﾝﾄﾞﾗ(ﾓﾆﾀ実行)*/
			OnTimerDevMonProc(pSelf, TIMER_ID_DEVMON_CONTINUOUS);
			/*ﾃﾞﾊﾞｲｽ選択済みならﾃﾞｰﾀ表示*/
			IndicateContDev(pSelf, wIndex);			/*ﾃﾞﾊﾞｲｽ*/
			SetDataColor(pSelf, wIndex);			/*表示色*/
			IndicateContAddr(pSelf, wIndex);		/*ｱﾄﾞﾚｽ*/
			IndicateContData(pSelf, wIndex);		/*ﾓﾆﾀ値*/
		}
	}
}

static	void	ExecMonitorData(void *pSelf, WORD wIndex)
{

#ifdef PDT_CONT_TIMER_DEBUG_PRINT
time_t		timeOnTimer[8];
u_int32		tickOnTimer[8];
short		nTimeCnt = 0;
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
PDT_TRACE("ExecMonitorData: *** START *** ---> wIndex[%d]\n", wIndex);
	/*OnTimerﾊﾝﾄﾞﾗ(ﾓﾆﾀ実行)*/
	OnTimerDevMonProc(pSelf, TIMER_ID_DEVMON_CONTINUOUS);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*ﾎｽﾄ選択ﾁｪｯｸ*/
	if (pDmInf->nFlg) {
		/*ﾃﾞﾊﾞｲｽ選択ﾁｪｯｸ*/
		if (pDmInf->nDevType > LDEV_NON) {
PDT_TRACE("ExecMonitorData: *** SetDataColor *** ---> wIndex[%d]\n", wIndex);
			/*表示色設定*/
			SetDataColor(pSelf, wIndex);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
PDT_TRACE("ExecMonitorData: *** IndicateContAddr *** ---> wIndex[%d]\n", wIndex);
			/*ｱﾄﾞﾚｽ設定*/
			IndicateContAddr(pSelf, wIndex);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
			/*比較しての表示とするため、ﾌﾗｸﾞOFF*/
			setClearFlg(wIndex, false);
PDT_TRACE("ExecMonitorData: *** IndicateContData *** ---> wIndex[%d]\n", wIndex);
			/*ﾓﾆﾀﾃﾞｰﾀ表示*/
			IndicateContData(pSelf, wIndex);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
_os_getime(&timeOnTimer[nTimeCnt], &tickOnTimer[nTimeCnt]);nTimeCnt++;
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
		}
	}
PDT_TRACE("ExecMonitorData: *** END *** ---> wIndex[%d]\n", wIndex);
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
for (short i = 0; i < nTimeCnt; i++) {
	printf("ExecMonitorData: (%ld.%03ld) ---> [%d]\n", timeOnTimer[i]%100000, ( (tickOnTimer[i] & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 ), 1);
}
printf("\n");
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
}

static	void	IndicateContHost(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getContItemPtr(wIndex, DEVMON_CONT_ITEM_HOST);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMMONHOST + (OFF_DMMON * wIndex),
							gulContItemReadNum[DEVMON_CONT_ITEM_HOST],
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

static	void	IndicateContDev(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getContItemPtr(wIndex, DEVMON_CONT_ITEM_DEV);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
		/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
		if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMMONTYPE + (OFF_DMMON * wIndex),
							gulContItemReadNum[DEVMON_CONT_ITEM_DEV],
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

static	void	IndicateContAddr(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf = NULL;
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*行数分ﾙｰﾌﾟ*/
	for (WORD i = 0; i < (getContMonCnt() / getContStepCnt()); i++) {
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContDevPtr(wIndex, i);
		if (NULL != pCtrl) {
			WORD	wVal = 0;
			/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みなら表示する*/
			if ((pDmInf->nFlg) && (pDmInf->nDevType > LDEV_NON)) {
				/*ﾊﾞｯﾌｧ初期化*/
				memset(szTextBuf, '\0', sizeof(szTextBuf));
				memset(szWork, '\0', sizeof(szWork));
				/*共有ﾒﾓﾘより設定値取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								AD_DMMONADRNO + (OFF_DMADRNO * wIndex) + i,
								gulContDataReadNum[DEVMON_CONT_DATA_ADDR],
								(short*)&wVal
								);
				sprintf(szWork, "%05d", wVal);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				/*設定値表示*/
				GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
			}
		}
	}
}

static	void	IndicateContMode(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getContItemPtr(wIndex, DEVMON_CONT_ITEM_MODE);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_DMMONMODE + (OFF_DMMON * wIndex),
							gulContItemReadNum[DEVMON_CONT_ITEM_MODE],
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

static	void	IndicateContData(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf = NULL;
	GTCHAR			gtDataBuf[DATATRACE_MAX_BUFF] = {0};
	GTCHAR			gtTextBuf[32] = {0};
	char			szLineBuf[128] = {0};
	char			szWork[16 * 2] = {0};
	WORD			wDataBuf[DMON_100CNT_X] = {0};
	WORD			wDataColor[DMON_100CNT_X] = {0};
	WORD			wAddrStrColor[DMON_100CNT_X] = {0};
	WORD			i = 0, j = 0;
	char			cStrBuf[DMON_100CNT_X * sizeof(WORD)] = {0};
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*ﾎｽﾄ選択済みでﾃﾞﾊﾞｲｽ選択済みか*/
	if ((!pDmInf->nFlg) || (pDmInf->nDevType <= LDEV_NON)) {
		return;			/*ﾎｽﾄ未選択、またはﾃﾞﾊﾞｲｽ未選択なら終了*/
	}
	/*共有ﾒﾓﾘからﾃﾞｰﾀ取得*/
	VLA_EvntRead(						/*DATA*/
					SMEM_OM_SYS,
					(AD_DMMONADRDAT + (OFF_DMADRMON * wIndex)),
					getContMonCnt(),
					(short*)wDataBuf
					);
	VLA_EvntRead(						/*STRING*/
					SMEM_OM_SYS,
					(AD_DMMONADRSTR + (OFF_DMADRMON * wIndex)),
					getContMonCnt(),
					(short*)cStrBuf
					);
	/*共有ﾒﾓﾘから色ﾃﾞｰﾀ取得*/
	VLA_EvntRead(						/*DATA*/
					SMEM_OM_SYS,
					(AD_DMMONCLR0 + (OFF_DMADRMON * wIndex)),
					getContMonCnt(),
					(short*)wDataColor
					);
	VLA_EvntRead(						/*STRING*/
					SMEM_OM_SYS,
					(AD_DMMONCLRAD0 + (OFF_DMADRNO * wIndex)),
					(getContMonCnt() / getContStepCnt()),
					(short*)wAddrStrColor
					);
	/*指定ｱﾄﾞﾚｽのﾃﾞｰﾀを、行毎に描画していく*/
	for (i = 0; i < (getContMonCnt() / getContStepCnt()); i++) {
		/*---------------------------------------------------
			DATA
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContDataPtr(wIndex, i);
		if (NULL != pCtrl) {
			/*ﾊﾞｯﾌｧ初期化*/
			memset(gtDataBuf, '\0', sizeof(gtDataBuf));
			/*先頭から非表示なら、行全体が非表示のため、処理しない*/
			if (gwDisableStrColor != wDataColor[(getContStepCnt() * i)]) {
				memset(szLineBuf, '\0', sizeof(szLineBuf));
				for (j = 0; j < getContStepCnt(); j++) {
					memset(szWork, '\0', sizeof(szWork));
					/*描画色ﾁｪｯｸ*/
					if (gwDisableStrColor == wDataColor[(getContStepCnt() * i) + j]) {
						/*非表示色なら、ｽﾍﾟｰｽ*/
						memset(szWork, 0x20, 8);
						szWork[8] = '\0';
					}
					else {
						/*ﾓﾆﾀ値表示*/
						sprintf(szWork, "  %04X  ", wDataBuf[(getContStepCnt() * i) + j]);
					}
					strcat(szLineBuf, szWork);
				}
#ifdef _UNICODE
				MultiToWideChar(szLineBuf, gtDataBuf, sizeof(gtDataBuf)/sizeof(gtDataBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(gtDataBuf, szLineBuf);
#endif	/*#ifdef _UNICODE*/
			}
			/*設定値表示*/
			GTextBox_SetString((GTextBox*)pCtrl, gtDataBuf);
		}
		/*---------------------------------------------------
			STRING
		---------------------------------------------------*/
		/*表示色ﾁｪｯｸ*/
		if (gwDisableStrColor != wAddrStrColor[i]) {
			memset(gtTextBuf, '\0', sizeof(gtTextBuf));
			/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
			pCtrl = getContStrPtr(wIndex, i);
			if (NULL != pCtrl) {
				memset(szWork, '\0', sizeof(szWork));
				/*共有ﾒﾓﾘより設定値取得*/
				memcpy(szWork, &cStrBuf[(getContStepCnt() * i) * sizeof(WORD)], sizeof(WORD) * getContStepCnt());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, gtTextBuf, sizeof(gtTextBuf)/sizeof(gtTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(gtTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				/*設定値表示*/
				GTextBox_SetString((GTextBox*)pCtrl, gtTextBuf);
			}
		}
	}
	/*比較用ﾃﾞｰﾀｺﾋﾟｰ*/
	if (NULL != gpwSaveData) {
		memcpy(&gpwSaveData[getContMonCnt() * wIndex], wDataBuf, sizeof(WORD) * getContMonCnt());
		setClearFlg(wIndex, false);
	}
}


static	void	ClearData(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	GTCHAR			szTextBuf[32] = {0};
	/*---------------------------------------------------
		ﾓｰﾄﾞｸﾘｱ
	---------------------------------------------------*/
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getContItemPtr(wIndex, DEVMON_CONT_ITEM_MODE);
	if (NULL != pCtrl) {
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*---------------------------------------------------
		指定ｱﾄﾞﾚｽのﾃﾞｰﾀを、行毎に描画していく*
	---------------------------------------------------*/
	for (WORD i = 0; i < (getContMonCnt() / getContStepCnt()); i++) {
		/*---------------------------------------------------
			ADDRESS
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContDevPtr(wIndex, i);
		if (NULL != pCtrl) {
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
		/*---------------------------------------------------
			DATA
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContDataPtr(wIndex, i);
		if (NULL != pCtrl) {
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
		/*---------------------------------------------------
			STRING
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContStrPtr(wIndex, i);
		if (NULL != pCtrl) {
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
	}
	/*ﾃﾞｰﾀの保存用ﾊﾞｯﾌｧｸﾘｱ*/
	if (NULL != gpwSaveData) {
		memset(&gpwSaveData[getContMonCnt() * wIndex], '\0', sizeof(WORD) * getContMonCnt());
		setClearFlg(wIndex, true);
	}
}

static	void	SetDataColor(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf = NULL;
	WORD			wAddrStrColor[DMON_100CNT_X] = {0};
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*共有ﾒﾓﾘから色ﾃﾞｰﾀ取得*/
	VLA_EvntRead(						/*STRING*/
					SMEM_OM_SYS,
					(AD_DMMONCLRAD0 + (OFF_DMADRNO * wIndex)),
					(getContMonCnt() / getContStepCnt()),
					(short*)wAddrStrColor
					);
	/*指定ｱﾄﾞﾚｽのﾃﾞｰﾀを、行毎に描画していく*/
	for (WORD i = 0; i < (getContMonCnt() / getContStepCnt()); i++) {
		/*---------------------------------------------------
			ADDRESS
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContDevPtr(wIndex, i);
		if (NULL != pCtrl) {
			/*読み込んだ文字色設定*/
			GActTextSetStringColor(pCtrl, (unsigned long)wAddrStrColor[i]);
		}
		/*---------------------------------------------------
			STRING
		---------------------------------------------------*/
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getContStrPtr(wIndex, i);
		if (NULL != pCtrl) {
			/*読み込んだ文字色設定*/
			GActTextSetStringColor(pCtrl, (unsigned long)wAddrStrColor[i]);
		}
	}
}

static	void	ContScrollUp(void *pSelf, WORD wIndex)
{
PDT_TRACE("ContScrollUp: *** START *** ---> wIndex[%d]\n", wIndex);

	WORD			wBefAdr = 0xFFFF;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO 	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	if (pDmInf->nDevType > LDEV_NON) {
		wBefAdr = pDmInf->wMonAdr;
	}
	/*ｽｸﾛｰﾙｱｯﾌﾟﾎﾞﾀﾝ押下*/
	ContScrollUpBtnOnRelease(pSelf, wIndex);
PDT_TRACE("ContScrollUp: *** ContScrollUpBtnOnRelease *** ---> wIndex[%d]\n", wIndex);
	/*設定変更ﾁｪｯｸ*/
	if (pDmInf->nDevType > LDEV_NON) {
		if (wBefAdr != pDmInf->wMonAdr) {
			setClearFlg(wIndex, true);
			setMonitorIndex(wIndex);		/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
			ContSetTimerEvent(pSelf);		/*ﾀｲﾏｲﾍﾞﾝﾄｾｯﾄ*/
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
printf("ContScrollUp: call ContSetTimerEvent() ---> wIndex[%d]\n", wIndex);
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
			return;
		}
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);

PDT_TRACE("ContScrollUp: *** END *** ---> wIndex[%d]\n", wIndex);
}

static	void	ContScrollDown(void *pSelf, WORD wIndex)
{
	PDT_TRACE("ContScrollDown: *** START *** ---> wIndex[%d]\n", wIndex);

	WORD			wBefAdr = 0xFFFF;
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO 	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	if (pDmInf->nDevType > LDEV_NON) {
		wBefAdr = pDmInf->wMonAdr;
	}
	/*ｽｸﾛｰﾙｱｯﾌﾟﾎﾞﾀﾝ押下*/
	ContScrollDownBtnOnRelease(pSelf, wIndex);
PDT_TRACE("ContScrollDown: *** ContScrollDownBtnOnRelease *** ---> wIndex[%d]\n", wIndex);
	/*設定変更ﾁｪｯｸ*/
	if (pDmInf->nDevType > LDEV_NON) {
		if (wBefAdr != pDmInf->wMonAdr) {
			setClearFlg(wIndex, true);
			setMonitorIndex(wIndex);		/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
			ContSetTimerEvent(pSelf);		/*ﾀｲﾏｲﾍﾞﾝﾄｾｯﾄ*/
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
printf("ContScrollDown: call ContSetTimerEvent() ---> wIndex[%d]\n", wIndex);
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
			return;
		}
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);

PDT_TRACE("ContScrollDown: *** END *** ---> wIndex[%d]\n", wIndex);
}

static	void	ContJump(void *pSelf, WORD wIndex)
{
PDT_TRACE("ContJump: *** START *** ---> wIndex[%d]\n", wIndex);

	WORD	wBefAdr = 0xFFFF;
	/*ﾓﾆﾀ情報取得*/
	PUF_DMON_INFO 	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	/*ﾃﾞﾊﾞｲｽ選択ﾁｪｯｸ*/
	if ((!pDmInf->nFlg) || (pDmInf->nDevType <= LDEV_NON)) {
		return;			/*ﾎｽﾄ未選択、またはﾃﾞﾊﾞｲｽ未選択なら終了*/
	}
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*上JUMPﾎﾞﾀﾝ押下*/
	ContJumpBtnOnRelease(pSelf, wIndex);
PDT_TRACE("ContJump: *** ContJumpBtnOnRelease *** ---> wIndex[%d]\n", wIndex);
	/*設定変更ﾁｪｯｸ*/
	if (pDmInf->nDevType > LDEV_NON) {
		if (wBefAdr != pDmInf->wMonAdr) {
			setClearFlg(wIndex, true);
			setMonitorIndex(wIndex);		/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
			ContSetTimerEvent(pSelf);		/*ﾀｲﾏｲﾍﾞﾝﾄｾｯﾄ*/
#ifdef PDT_CONT_TIMER_DEBUG_PRINT
printf("ContJump: call ContSetTimerEvent() ---> wIndex[%d]\n", wIndex);
#endif	/*#ifdef PDT_CONT_TIMER_DEBUG_PRINT*/
			return;
		}
	}
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);

PDT_TRACE("ContJump: *** END *** ---> wIndex[%d]\n", wIndex);
}

static	void	ContSelectHost(void *pSelf, WORD wIndex)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*現在のﾓﾆﾀ情報取得*/
	PUF_DMON_INFO 	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	short			nHostID = pDmInf->nHostID;
	/*ﾎｽﾄ選択*/
	SelectHostCont(pSelf, wIndex, GPanel00007_ScrNo);
	/*設定されたﾓﾆﾀ情報取得*/
	if (nHostID != pDmInf->nHostID) {
		/*設定変更なら、ﾎｽﾄ名表示*/
		IndicateContHost(pSelf, wIndex);
	}
	/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
	setMonitorIndex(wIndex);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);
}

static	void	ContSelectMode(void *pSelf, WORD wIndex)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*ﾓｰﾄﾞ選択押下*/
	SelectModeCont(pSelf, wIndex, GPanel00007_ScrNo);
	/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
	setMonitorIndex(wIndex);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);
}

static	void	ContSelectChannel(void *pSelf, WORD wIndex)
{
	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00007_ScrNo);
	/*現在のﾓﾆﾀ情報取得*/
	PUF_DMON_INFO 	pDmInf = &(getDmonConf())->uf_DmMon100[wIndex];
	short	nDevType = pDmInf->nDevType;
	WORD	wMonAdr = pDmInf->wMonAdr;
	/*CH選択*/
	SelectChannelCont(pSelf, wIndex, GPanel00007_ScrNo);
	/*設定されたﾓﾆﾀ情報取得*/
	if (pDmInf->nDevType == LDEV_NON) {
		/*設定ｸﾘｱなら表示ｸﾘｱ*/
		ClearData(pSelf, wIndex);
	}
	else if ((nDevType != pDmInf->nDevType) || (wMonAdr != pDmInf->wMonAdr)) {
		/*設定変更なら、ﾓﾆﾀして結果表示*/
		ChangeDevice(pSelf, wIndex);
	}
	/*ﾓﾆﾀｲﾝﾃﾞｯｸｽ設定*/
	setMonitorIndex(wIndex);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00007_ScrNo);
}

#include "gevent.h"

static	void	ContSetTimerEvent(void *pSelf)
{
	GESetEvent(GECreateEventMessage(GM_TIMER, pSelf, TIMER_ID_DEVMON_CONTINUOUS, 0), FALSE);
}

#ifdef _UNICODE
static	long	MultiToWideChar(char *lpMultiByteStr, GTCHAR *lpWideCharStr, long lCount)
{
	BYTE		*lpMB	= (BYTE *)lpMultiByteStr;
	LPWSTR		lpWC	= lpWideCharStr;
	long		lcnt;
	for (lcnt = 0; *lpMB != '\0' && lcnt < lCount; lpMB++, lcnt++) {
		*lpWC = (WCHAR)(*lpMB);
		lpWC++;
	}
	*lpWC = NULL;

	return(lcnt);
}
#endif	/*#ifdef _UNICODE*/

#ifdef __cplusplus
};
#endif
