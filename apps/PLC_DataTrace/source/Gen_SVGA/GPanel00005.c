#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00005.h"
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
#include "gsline.h"
#include "gspoly.h"
#include "gsrect.h"

/**************************************************************************/
/***	関数(別ﾌｧｲﾙ)													***/
/**************************************************************************/
/*DataTraceCtrlMain.c*/
void	SetCtrlStatus(WORD wStatus);
void	SetConfigReadCtrl(BOOL bState);
void	SetConfigReadVisCtrl(BOOL bState);
void	SetConfigReadItemVisCtrl(BOOL bState);


#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00005.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwPanelBtnCtrlIDTbl[CTRL_BTN_MAX] =
{
	IDX_GPANEL00005_GBUTTON00060,		/*実行ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00061,		/*停止ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00062,		/*ﾄﾘｶﾞﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00063,		/*読出ﾎﾞﾀﾝ		*/
};

static WORD	gwPanelConfigReadCtrlIDTbl[CONFIGREAD_CHLCTRL_MAX] =
{
	IDX_GPANEL00005_GBUTTON00073,		/*ｸﾞﾗﾌ表示移動制御ﾎﾞﾀﾝ	*/
	IDX_GPANEL00005_GBUTTON00074,
	IDX_GPANEL00005_GBUTTON00080,
	IDX_GPANEL00005_GBUTTON00081,
	IDX_GPANEL00005_GBUTTON00075,		/*ｶｰｿﾙ移動制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00076,
	IDX_GPANEL00005_GBUTTON00078,
	IDX_GPANEL00005_GBUTTON00079,
	IDX_GPANEL00005_GBUTTON00095,		/*表示ｱﾄﾞﾚｽ制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00096,
	IDX_GPANEL00005_GBUTTON00211,
	IDX_GPANEL00005_GBUTTON00212,
	IDX_GPANEL00005_GBUTTON00116,		/*表示点数制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00118,
	IDX_GPANEL00005_GBUTTON00065,
	IDX_GPANEL00005_GBUTTON00117,		/*表示範囲制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GBUTTON00119,
	IDX_GPANEL00005_GBUTTON00066,
	IDX_GPANEL00005_GBUTTON00140,		/*表示書式制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00005_GLIST00141,			/*表示書式ﾘｽﾄ			*/
	IDX_GPANEL00005_GTEXTBOX00077,		/*ｶｰｿﾙ現在位置時間表示ﾃｷｽﾄ	*/
};

static WORD	gwPanelStaticTextCtrl	= IDX_GPANEL00005_GSTATICTEXT00071;
static WORD	gwPanelGraphCtrl		= IDX_GPANEL00005_GBASICCONTROL00210;

static WORD	gwPanelAddrCtrlIDTbl[][CTRL_IDX_MAX] =
{	/*変数種別						ｱﾄﾞﾚｽ							ｶｰｿﾙ位置値						*/
	{IDX_GPANEL00005_GTEXTBOX00082,	IDX_GPANEL00005_GTEXTBOX00083,	IDX_GPANEL00005_GTEXTBOX00134,	IDX_GPANEL00005_GSRECT00121,	IDX_GPANEL00005_GSRECT00128},
	{IDX_GPANEL00005_GTEXTBOX00084,	IDX_GPANEL00005_GTEXTBOX00085,	IDX_GPANEL00005_GTEXTBOX00135,	IDX_GPANEL00005_GSRECT00122,	IDX_GPANEL00005_GSRECT00129},
	{IDX_GPANEL00005_GTEXTBOX00086,	IDX_GPANEL00005_GTEXTBOX00087,	IDX_GPANEL00005_GTEXTBOX00136,	IDX_GPANEL00005_GSRECT00123,	IDX_GPANEL00005_GSRECT00130},
	{IDX_GPANEL00005_GTEXTBOX00088,	IDX_GPANEL00005_GTEXTBOX00089,	IDX_GPANEL00005_GTEXTBOX00137,	IDX_GPANEL00005_GSRECT00124,	IDX_GPANEL00005_GSRECT00131},
	{IDX_GPANEL00005_GTEXTBOX00090,	IDX_GPANEL00005_GTEXTBOX00091,	IDX_GPANEL00005_GTEXTBOX00138,	IDX_GPANEL00005_GSRECT00125,	IDX_GPANEL00005_GSRECT00132},
	{IDX_GPANEL00005_GTEXTBOX00092,	IDX_GPANEL00005_GTEXTBOX00093,	IDX_GPANEL00005_GTEXTBOX00139,	IDX_GPANEL00005_GSRECT00126,	IDX_GPANEL00005_GSRECT00133},
	{GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
};

static WORD	gwPanelSampCtrlIDTbl[SAMP_IDX_MAX] =
{
	IDX_GPANEL00005_GTEXTBOX00103,		/*ｻﾝﾌﾟﾘﾝｸﾞ時間目盛	*/
	IDX_GPANEL00005_GTEXTBOX00104,
	IDX_GPANEL00005_GTEXTBOX00105,
	IDX_GPANEL00005_GTEXTBOX00106,
	IDX_GPANEL00005_GTEXTBOX00107,
	IDX_GPANEL00005_GSTATICTEXT00072,	/*ｻﾝﾌﾟﾘﾝｸﾞ単位		*/
	IDX_GPANEL00005_GTEXTBOX00142,		/*最大値表示		*/
	IDX_GPANEL00005_GTEXTBOX00143,		/*最小値表示		*/
};

static WORD	gwPanelCurCtrlIDTbl[CUR_IDX_MAX] =
{
	IDX_GPANEL00005_GSPOLY00207,	/*多角形	*/
	IDX_GPANEL00005_GSLINE00208		/*直線		*/
};

static WORD	gwPanelHostCtrl	= IDX_GPANEL00005_GTEXTBOX00067;		/*ﾎｽﾄ名称	*/
static WORD	gwPanelCPUCtrl	= IDX_GPANEL00005_GTEXTBOX00069;		/*機種名	*/
static WORD	gwPanelModeCtrl	= IDX_GPANEL00005_GSTATICTEXT00070;		/*ﾓｰﾄﾞ		*/
static WORD	gwPanelModeStringID[]	=
{
	ID_STRING00052A,	/*ｵﾌﾗｲﾝ（PROGRAMとする）*/
	ID_STRING00052A,	/*PROGRAM				*/
	ID_STRING00053,		/*MONITOR				*/
	ID_STRING00054		/*RUN					*/
};

static WORD	gwPanelSampUnitCtrl	= IDX_GPANEL00005_GSTATICTEXT00072;	/*ｻﾝﾌﾟﾘﾝｸﾞ時間単位	*/
static WORD	gwPanelSampUnitStringID[]	=
{
	ID_STRING00051,	/*秒	*/
	ID_STRING00050,	/*ｻﾝﾌﾟﾙ	*/
};

static WORD	gwPanelCursorTime	= IDX_GPANEL00005_GTEXTBOX00077;	/*ｶｰｿﾙ位置時間		*/
static WORD	gwPanelFormatList	= IDX_GPANEL00005_GLIST00141;		/*表示書式ﾘｽﾄ			*/
static WORD	gwPanelBtnBit		= IDX_GPANEL00005_GBUTTON00108;		/*ﾁｬﾈﾙ表示ﾎﾞﾀﾝ*/

static WORD	gwPanelBasicListCtrl	= IDX_GPANEL00005_GBASICCONTROL00215;

static	GRect	rectListOrg = {0};
static	GRect	rectListMove = {0};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00005_VMT, pSelf)

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
static	void	Initialize_GPanel00005(void *pSelf);
static	void	Terminate_GPanel00005(void *pSelf);
static	void	ExecBtnOnRelease(void *pSelf);
static	void	StopBtnOnRelease(void *pSelf);
static	void	TriggerBtnOnRelease(void *pSelf);
static	void	ReadBtnOnRelease(void *pSelf);
static	void	XInitBtnOnRelease(void *pSelf);
static	void	XZoomBtnOnRelease(void *pSelf);
static	void	XFarBtnOnRelease(void *pSelf);
static	void	YInitBtnOnRelease(void *pSelf);
static	void	YZoomBtnOnRelease(void *pSelf);
static	void	YFarBtnOnRelease(void *pSelf);
static	void	GraphBasicCtrlOnDraw(void *pSelf, unsigned short usMessage, long lLParam, long lUParam);
static	void	ListCtrlBasicCtrlOnRelease(void *pSelf, unsigned short usMessage, long lLParam, long lUParam);
static	void	DispBtnOnRelease(void *pSelf);
static	void	FormatListOnRelease(void *pSelf);
static	void	HLBtnOnRelease(void *pSelf);
static	void	HPageLBtnOnRelease(void *pSelf);
static	void	CurHLBtnOnRelease(void *pSelf);
static	void	CurHPageLBtnOnRelease(void *pSelf);
static	void	HRBtnOnRelease(void *pSelf);
static	void	HPageRBtnOnRelease(void *pSelf);
static	void	CurHRBtnOnRelease(void *pSelf);
static	void	CurHPageRBtnOnRelease(void *pSelf);
static	void	UpBtnOnRelease(void *pSelf);
static	void	DownBtnOnRelease(void *pSelf);
static	void	PageUpBtnOnRelease(void *pSelf);
static	void	PageDownBtnOnRelease(void *pSelf);
static	void	TxtTimeOnRelease(void *pSelf);
static	void	CaptureBtnOnRelease(void *pSelf);
static	void	SaveCSVBtnOnRelease(void *pSelf);

static	void	OnCreateProc(void *pSelf);
static	void	PreDeleteProc(void *pSelf);
static	void	OnTimerProc(void *pSelf, unsigned short usTimerID);

static	short	ReadDataTrace(void *pSelf);
static	void	PanelTimerProc(void *pSelf);

static	void	PanelDrawChannelDataTraceGraph(void *pSelf, HGDRAW hDraw);
static	void	PanelDrawChannelGraph(HGDRAW hDraw, WORD wIndex);
static	void	SetChannelFormatList(void *pSelf);

static	short	IndicateMessageByID(void *pSelf, WORD wMsgKind, WORD wMsgID);
static	short	StartPanelTimer(void *pSelf);
static	short	StopPanelTimer(void *pSelf);

static	void	MoveFormatList(void *pSelf, BOOL bStatus);

/******************************/
/***	別ﾌｧｲﾙ、ﾗｲﾌﾞﾗﾘ		***/
/******************************/
void draw_fill(short nX, short nY, short nWidth, short nHeight, unsigned short usColor);
void draw_line(short nX1, short nY1, short nX2, short nY2, unsigned short usColor);
void draw_point(short nX, short nY, unsigned short usColor);
void draw_poly(GPoly *pgpPolygon, unsigned short usColor, GRect pgrClip);
void draw_flush(short nX, short nY, short nWidth, short nHeight);

void draw_set_bold(short nBold);

//{{FUNCTION_TABLE_TABLE
static const GPanel00005_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00005_MessageProcedure,
	GPanel00005_CallBackMessageProcedure,
	GPanel00005_GetType,
	GPanel00005_GetID,
	GPanel00005_GetXPosition,
	GPanel00005_GetYPosition,
	GPanel00005_GetPosition,
	GPanel00005_GetWidth,
	GPanel00005_GetHeight,
	GPanel00005_GetSize,
	GPanel00005_SetBounds,
	GPanel00005_GetBounds,
	GPanel00005_CalcClientRect,
	GPanel00005_GetClientRect,
	GPanel00005_ClientToScreen,
	GPanel00005_GetStyle,
	GPanel00005_SetVisibleStatus,
	GPanel00005_GetVisibleStatus,
	GPanel00005_SetEnableStatus,
	GPanel00005_GetEnableStatus,
	GPanel00005_SetConsumableStatus,
	GPanel00005_GetConsumableStatus,
	GPanel00005_SetCaptionStatus,
	GPanel00005_GetCaptionStatus,
	GPanel00005_SetFocusStatus,
	GPanel00005_GetFocusStatus,
	GPanel00005_SetStyleStatus,
	GPanel00005_GetStyleStatus,
	GPanel00005_SetParent,
	GPanel00005_GetParent,
	GPanel00005_SetFocusInformation,
	GPanel00005_GetFocusInformation,
	GPanel00005_Create,
	GPanel00005_Delete,
	GPanel00005_ImportProperty,
	GPanel00005_ExportProperty,
	GPanel00005_Paint,
	GPanel00005_OnDraw,
	GPanel00005_OnNcDraw,
	GPanel00005_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00005_MouseMove,
	GPanel00005_OnMouseMove,
	GPanel00005_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00005_LButtonPress,
	GPanel00005_OnLButtonPress,
	GPanel00005_OnNcLButtonPress,
	GPanel00005_LButtonRelease,
	GPanel00005_OnLButtonRelease,
	GPanel00005_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00005_RButtonPress,
	GPanel00005_OnRButtonPress,
	GPanel00005_OnNcRButtonPress,
	GPanel00005_RButtonRelease,
	GPanel00005_OnRButtonRelease,
	GPanel00005_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00005_KeyPress,
	GPanel00005_KeyRelease,
	GPanel00005_SetFocus,
	GPanel00005_KillFocus,
	GPanel00005_Timer,
	GPanel00005_User,
	GPanel00005_Char,
	GPanel00005_Close,
	GPanel00005_DeleteChild,
	GPanel00005_SetMemorySpace,
	GPanel00005_GetMemorySpace,
	GPanel00005_SetDrawForceStatus,
	GPanel00005_GetDrawForceStatus,
	GPanel00005_SetRedrawStatus,
	GPanel00005_GetRedrawStatus,
	GPanel00005_ClearDrawStatus,
	GPanel00005_AddDirtyRect,
	GPanel00005_SetPrevTimerObject,
	GPanel00005_GetPrevTimerObject,
	GPanel00005_SetNextTimerObject,
	GPanel00005_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00005_AddDirtyRectLayer,
	GPanel00005_SetDrawForceStatusLayer,
	GPanel00005_GetDrawForceStatusLayer,
	GPanel00005_SetRedrawStatusLayer,
	GPanel00005_GetRedrawStatusLayer,
	GPanel00005_SetLayerID,
	GPanel00005_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00005_HoldImageData,
	GPanel00005_GetImageData,
	GPanel00005_CleanImageData,
	GPanel00005_Active,
	GPanel00005_OnActive,
	GPanel00005_SetActiveStatus,
	GPanel00005_GetActiveStatus,

	GPanel00005_OnCreate,
	GPanel00005_PreDelete,
	GPanel00005_PreKeyPress,
	GPanel00005_PreKeyRelease,
	GPanel00005_OnUser,
	GPanel00005_PrePress,
	GPanel00005_PreRelease,
	GPanel00005_PrePaint,
	GPanel00005_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00005_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00005_OnUpdateDB,
	GPanel00005_IsMousePointInBounds,

	GPanel00005_SetBackGroundDesign,
	GPanel00005_GetBackGroundDesign,
	GPanel00005_CreateChildren,
	GPanel00005_AddChild,
	GPanel00005_DeleteAllChildren,
	GPanel00005_GetChild,
	GPanel00005_GetChildList,
	GPanel00005_DrawChildren,
	GPanel00005_DrawBackGround,
	GPanel00005_SetActiveChild,
	GPanel00005_GetActiveChild,
	GPanel00005_EndModal,
	GPanel00005_AddBlinkControl,
	GPanel00005_RemoveBlinkControl,
	GPanel00005_AddScrollControl,
	GPanel00005_RemoveScrollControl,
	GPanel00005_SetPictureData,
	GPanel00005_GetPictureData,
	GPanel00005_GetPositionChild,
	GPanel00005_SetNoResponseBaseArea,
	GPanel00005_GetNoResponseBaseArea,
	GPanel00005_SetReleaseType,
	GPanel00005_GetReleaseType,
	GPanel00005_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00005_VMT *GWGetGPanel00005VMT( void )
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
 *	<Explanation>	:	GPanel00005オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00005* GWNewGPanel00005( void )
{
	unsigned char ucType,ucPlane;
	GPanel00005 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00005*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00005));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00005) );
	GWInitGPanel00005( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00005* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00005オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00005( GPanel00005* pSelf )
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
GClassMP( GPanel00005 )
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
GBaseWindow* GPanel00005_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00005*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00005 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00005_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00005_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00005*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期処理*/
	Initialize_GPanel00005(pSelf);

	return TRUE;
}


long GPanel00005_GBasicControl00210OnDraw(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GBasicControl00210OnDraw)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GBasicControl00210OnDraw)

	/*ｸﾞﾗﾌ描画*/
	GraphBasicCtrlOnDraw(pSelf, usMessage, lLParam, lUParam);

	return TRUE;
}

long GPanel00005_GBasicControl00215OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GBasicControl00215OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GBasicControl00215OnRelease)

	/*表示書式ﾘｽﾄ制御ｺﾝﾄﾛｰﾙ押下*/
	ListCtrlBasicCtrlOnRelease(pSelf, usMessage, lLParam, lUParam);

	return TRUE;
}

long GPanel00005_GButton00058OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00058OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00058OnRelease)

	/*終了*/
	GESetEvent(GECreateEventMessage(GM_QUIT, NULL,  0, 0 ) , FALSE);

	return TRUE;
}

long GPanel00005_GButton00059OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00059OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00059OnRelease)

	/*設定ボタン押下	*/
	GESetEvent( GECreateEventMessage( GM_SHOWPANEL, NULL,  1, 0 ) , FALSE );

	return TRUE;
}

long GPanel00005_GButton00060OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00060OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00060OnRelease)

	/*実行ﾎﾞﾀﾝ押下	*/
	ExecBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00061OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00061OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00061OnRelease)

	/*停止ﾎﾞﾀﾝ押下	*/
	StopBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00062OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00062OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00062OnRelease)

	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下	*/
	TriggerBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00063OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00063OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00063OnRelease)

	/*読出ﾎﾞﾀﾝ押下	*/
	ReadBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00065OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00065OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00065OnRelease)

	/*X軸縮小ﾎﾞﾀﾝ押下*/
	XFarBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00066OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00066OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00066OnRelease)

	/*Y軸縮小ﾎﾞﾀﾝ押下*/
	YFarBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00073OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00073OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00073OnRelease)

	/*時間左移動ﾎﾞﾀﾝ押下*/
	HLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00074OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00074OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00074OnRelease)

	/*時間ﾍﾟｰｼﾞ左移動ﾎﾞﾀﾝ押下*/
	HPageLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00075OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00075OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00075OnRelease)

	/*ｶｰｿﾙ左移動ﾎﾞﾀﾝ押下	*/
	CurHLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00076OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00076OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00076OnRelease)

	/*ｶｰｿﾙ左ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下	*/
	CurHPageLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00078OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00078OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00078OnRelease)

	/*ｶｰｿﾙ右ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下	*/
	CurHPageRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00079OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00079OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00079OnRelease)

	/*ｶｰｿﾙ右移動ﾎﾞﾀﾝ押下	*/
	CurHRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00080OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00080OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00080OnRelease)

	/*時間ﾍﾟｰｼﾞ右移動ﾎﾞﾀﾝ押下*/
	HPageRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00081OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00081OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00081OnRelease)

	/*時間右移動ﾎﾞﾀﾝ押下*/
	HRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00095OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00095OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00095OnRelease)

	/*表示範囲表示ｱｯﾌﾟﾎﾞﾀﾝ押下	*/
	UpBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00096OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00096OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00096OnRelease)

	/*表示範囲表示ﾀﾞｳﾝﾎﾞﾀﾝ押下	*/
	DownBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00108OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00108OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00108OnRelease)

	/*接点表示ﾎﾞﾀﾝ押下	*/
	/*遷移先画面ﾁｪｯｸ*/
	long	lScrNo = chgScreenNo(GPanel00000_ScrNo);
	if (GPanel00000_ScrNo == lScrNo || !getInitializeConfigData()) {
		GESetEvent( GECreateEventMessage( GM_SHOWPANEL, NULL,  GPanel00000_ScrNo, 0 ) , FALSE );
	}
	return TRUE;
}

long GPanel00005_GButton00109OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00109OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00109OnRelease)

	/*CSV保存ﾎﾞﾀﾝ押下	*/
	SaveCSVBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00110OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00110OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00110OnRelease)

	/*ｷｬﾌﾟﾁｬﾎﾞﾀﾝ押下	*/
	CaptureBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00111OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00111OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00111OnRelease)

	/*IOｺﾒﾝﾄﾎﾞﾀﾝ押下	*/

	return TRUE;
}

long GPanel00005_GButton00116OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00116OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00116OnRelease)

	/*X軸倍率初期値ﾎﾞﾀﾝ押下	*/
	XInitBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00117OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00117OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00117OnRelease)

	/*Y軸最大ﾎﾞﾀﾝ押下	*/
	YInitBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00118OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00118OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00118OnRelease)

	/*X軸拡大ﾎﾞﾀﾝ押下	*/
	XZoomBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00119OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00119OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00119OnRelease)

	/*Y軸拡大ﾎﾞﾀﾝ押下	*/
	YZoomBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00140OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00140OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00140OnRelease)

	/*ﾁｬﾈﾙ表示書式ﾎﾞﾀﾝ押下*/
	DispBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00211OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00211OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00211OnRelease)

	/*表示範囲表示ﾍﾟｰｼﾞｱｯﾌﾟﾎﾞﾀﾝ押下	*/
	PageUpBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00212OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00212OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00212OnRelease)

	/*表示範囲表示ﾍﾟｰｼﾞﾀﾞｳﾝﾎﾞﾀﾝ押下	*/
	PageDownBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GButton00213OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00213OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GButton00213OnRelease)

	/*IOｺﾒﾝﾄ設定ﾎﾞﾀﾝ押下*/

	return TRUE;
}

long GPanel00005_GList00141OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GList00141OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GList00141OnRelease)

	/*表示書式ﾘｽﾄ選択*/
	FormatListOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GTextBox00077OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00077OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00077OnRelease)

	/*ｶｰｿﾙ位置時間表示押下*/
	TxtTimeOnRelease(pSelf);

	return TRUE;
}

long GPanel00005_GTextBox00082OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00082OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00082OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00083OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00083OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00083OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00084OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00084OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00084OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00085OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00085OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00085OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00086OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00086OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00086OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00087OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00087OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00087OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00088OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00088OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00088OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00089OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00089OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00089OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00090OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00090OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00090OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00091OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00091OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00091OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00092OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00092OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00092OnRelease)
	return TRUE;
}

long GPanel00005_GTextBox00093OnRelease(GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00093OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_GTextBox00093OnRelease)
	return TRUE;
}


void GPanel00005_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_OnCreate)

	/*OnCretaeﾊﾝﾄﾞﾗ	*/
	OnCreateProc(pSelf);

	return;
}

void GPanel00005_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ	*/
	PreDeleteProc(pSelf);

	return;
}

void GPanel00005_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00005_OnTimer)

	/*OnTimerﾊﾝﾄﾞﾗ	*/
	OnTimerProc(pSelf, usTimerID);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

static	void	Initialize_GPanel00005(void *pSelf)
{
	WORD			i, j;
	char			szBuffer[DATATRACE_MAX_BUFF] = {0};
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GButton			*pBtn		= NULL;
	GTextBox		*pText		= NULL;
	GStaticText		*pStatic	= NULL;
	GRect			rectR		= {0};
	GSRect			*pRect		= NULL;
	GSPoly			*pPoly		= NULL;
	GSLine			*pLine		= NULL;
	GBasicControl	*pBasic		= NULL;
	void			*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00005_ScrNo);
#if		(GUISTATE_USE != 0)
	/*現在状態取得	*/
	WORD			wNowState	= GetDTCtrlNowStatus();
#endif/*(GUISTATE_USE != 0)*/
	/*自身のﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCtrlPanel(pSelf);
	/*制御するﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ(実行、停止、ﾄﾘｶﾞ、読出)をｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < CTRL_BTN_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
		pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnCtrlIDTbl[i]);
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ保存*/
		setCtrlBtn(pBtn, i);
	}
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定後、制御するﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ(ｸﾞﾗﾌ表示、ｶｰｿﾙ制御)をｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < CONFIGREAD_CHLCTRL_MAX; i++) {
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelConfigReadCtrlIDTbl[i]);
		/*ｵﾌﾞｼﾞｪｸﾄ保存*/
		setConfigReadChlCtrl(pCtrl, i);
	}
	/*ﾃﾞｰﾀﾄﾚｰｽ状態表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelStaticTextCtrl);
	/*ﾃﾞｰﾀﾄﾚｰｽ状態表示ｽﾀﾃｨｯｸﾃｷｽﾄｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCtrlStatic(pStatic);

	/*ｱﾄﾞﾚｽ情報表示用ｺﾝﾄﾛｰﾙ設定*/
	for (i = 0; i < getGraphMaxCount(); i++) {
		/*表示本数以上にはNULLを設定*/
		if (i >= getChannelGraphCount()) {
			for (j = 0; j < CTRL_IDX_MAX; j++) {
				setChannelAddrInfoCtrl(i, j, NULL);
			}
			continue;
		}
		/*変数種別*/
		pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_KIND]);
		setChannelAddrInfoCtrl(i, CTRL_IDX_KIND, (void*)pText);
		/*ｱﾄﾞﾚｽ*/
		pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_ADDR]);
		setChannelAddrInfoCtrl(i, CTRL_IDX_ADDR, (void*)pText);
		/*ｶｰｿﾙ位置値*/
		pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_VALUE]);
		setChannelAddrInfoCtrl(i, CTRL_IDX_VALUE, (void*)pStatic);
		/*ｸﾞﾗﾌ色表示-1*/
		pRect = (GSRect*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_COLOR_1]);
		setChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_1, (void*)pRect);
		/*ｸﾞﾗﾌ色表示-2*/
		pRect = (GSRect*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_COLOR_2]);
		setChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_2, (void*)pRect);
	}
	/*ｻﾝﾌﾟﾘﾝｸﾞ時間・単位・ｸﾞﾗﾌ範囲最大最小値表示用ｺﾝﾄﾛｰﾙ設定	*/
	for (i = 0; i < SAMP_IDX_MAX; i++) {
		if (GRAPH_DISP_CTRLID_TERMINATOR == gwPanelSampCtrlIDTbl[i]) {
			setSampInfoCtrl(i, NULL);
		}
		else {
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示ｵﾌﾞｼﾞｪｸﾄ取得	*/
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSampCtrlIDTbl[i]);
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間表示ｵﾌﾞｼﾞｪｸﾄ保存	*/
			setSampInfoCtrl(i, pCtrl);
		}
	}

	/*ｸﾞﾗﾌ描画ｺﾝﾄﾛｰﾙ取得*/
	pBasic = (GBasicControl*)GetMyVmt->GetChildAt(pSelf, gwPanelGraphCtrl);
	if (NULL != pBasic) {
		/*ｸﾞﾗﾌ描画ｺﾝﾄﾛｰﾙの座標取得*/
		GBasicControl_GetBounds(pBasic, &rectR);
		/*ｸﾞﾗﾌ描画座標保存*/
		setGraphCtrlRect(rectR);
	}
	/*ｶｰｿﾙ用多角形ｺﾝﾄﾛｰﾙ取得*/
	pPoly = (GSPoly*)GetMyVmt->GetChildAt(pSelf, gwPanelCurCtrlIDTbl[CUR_IDX_POLY]);
	/*ｶｰｿﾙ用多角形ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCursorCtrl(CUR_IDX_POLY, (void*)pPoly);
	/*ｶｰｿﾙ用直線ｺﾝﾄﾛｰﾙ取得*/
	pLine = (GSLine*)GetMyVmt->GetChildAt(pSelf, gwPanelCurCtrlIDTbl[CUR_IDX_LINE]);
	/*ｶｰｿﾙ用直線ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCursorCtrl(CUR_IDX_LINE, (void*)pLine);

	/*ｶｰｿﾙ位置時間表示ｵﾌﾞｼﾞｪｸﾄ取得	*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelCursorTime);
	/*ｶｰｿﾙ位置時間表示ｵﾌﾞｼﾞｪｸﾄ保存	*/
	setCursorTimeCtrl((void*)pText);
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定ﾁｪｯｸ*/
	if (getInitializeConfigData()) {
		/*選択されているﾎｽﾄ名を表示		*/
		pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelHostCtrl);
		if (NULL != pText) {
			GTextBox_SetString(pText, getHostName(getSelectedHostNo()));
		}
		/*選択されている機種名を表示	*/
		if (0 == GetCPUNameCom(szBuffer)) {
			pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelCPUCtrl);
			if (NULL != pText) {
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szBuffer, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szBuffer);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pText, szTextBuf);
			}
			/*機種名保存*/
			setHostCPUName(szBuffer);
		}
		/*ｱﾄﾞﾚｽ表示を表示*/
		SetConfigReadItemVisCtrl(TRUE);
		/*登録ｱﾄﾞﾚｽ表示*/
		DrawChannelDataTrace((DATATRACE_DRAW_KIND | DATATRACE_DRAW_ADDR));
		/*読出済みﾁｪｯｸ	*/
		BOOL	bState = FALSE;
		if (0 < getBitDataCount()) {
			bState = TRUE;
		}
		/*ｸﾞﾗﾌ表示制御ﾎﾞﾀﾝ・ﾃｷｽﾄ非表示*/
		SetConfigReadCtrl(bState);
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間、ｶｰｿﾙ位置値表示を非表示*/
		SetConfigReadVisCtrl(bState);
		if (TRUE == bState) {
			/*ｻﾝﾌﾟﾘﾝｸﾞ時間単位表示	*/
			pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSampUnitCtrl);
			if (NULL != pStatic) {
				GStaticText_SetStringID(pStatic, gwPanelSampUnitStringID[getSamplingKind()]);
			}
		}
		/*接点⇔ﾁｬﾈﾙ画面遷移制御*/
		if (0 >= getBitAddrCount()) {
			/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
			pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnBit);
			if (NULL != pBtn) {
				/*ﾎﾞﾀﾝ状態設定		*/
				GButton_SetEnableStatus(pBtn, FALSE);
				GActButtonSetStringColor(pBtn, 8);
			}
		}
	}
	else {
		/*ｸﾞﾗﾌ表示制御ﾎﾞﾀﾝ・ﾃｷｽﾄ非表示*/
		SetConfigReadCtrl(FALSE);
		/*ｱﾄﾞﾚｽ表示、ｻﾝﾌﾟﾘﾝｸﾞ時間、ｶｰｿﾙ位置値表示を非表示*/
		SetConfigReadVisCtrl(FALSE);
		/*ｱﾄﾞﾚｽ表示を非表示*/
		SetConfigReadItemVisCtrl(FALSE);
	}
	/*読出済みﾁｪｯｸ	*/
	if (0 < getChannelDataCount()) {
//		/*ｸﾞﾗﾌ表示初期化	*/
//		setDrawDefaultSetting();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動	*/
		MoveCursor();
	}
	/*保存しているPLCﾓｰﾄﾞを初期化*/
	setCurrentCPUState(0xFFFF);
	/*表示書式ﾘｽﾄ設定*/
	SetChannelFormatList(pSelf);

#if		(GUISTATE_USE != 0)
	/*現在状態に基づいた表示に変更*/
	SetCtrlStatus(wNowState);
#endif/*(GUISTATE_USE != 0)*/
}

static	void	Terminate_GPanel00005(void *pSelf)
{
	short	i;
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾊﾟﾈﾙｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlPanel(NULL);
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < CTRL_BTN_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ初期化	*/
		setCtrlBtn(NULL, i);
	}
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < CONFIGREAD_CHLCTRL_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ初期化	*/
		setConfigReadChlCtrl(NULL, i);
	}
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < CONFIGREAD_CHLVISCTRL_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ初期化	*/
		setConfigReadChlVisCtrl(NULL, i);
	}
	/*ｸﾞﾛｰﾊﾞﾙの制御ｽﾀﾃｨｯｸﾃｷｽﾄｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	setCtrlStatic(NULL);
}

static	void	ExecBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 実行ﾎﾞﾀﾝ押下			***/
	/******************************/
	/*ﾄﾚｰｽ実行ｺﾏﾝﾄﾞ送信*/
	int	nRet = ExecDataTrace();
#if		(GUISTATE_USE != 0)
	if (0 == nRet) {
		/*実行ｲﾍﾞﾝﾄ送信*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_EXEC, ID_DTCTRL, NULL, 0, 0) , FALSE);
		/*設定をﾃﾞﾌｫﾙﾄに戻す	*/
		setDrawDefaultSetting();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
		/*ｵﾌﾗｲﾝﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_OFFLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
	}
#endif/*(GUISTATE_USE != 0)*/
}

static	void	StopBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 停止ﾎﾞﾀﾝ押下			***/
	/******************************/
	short	sRet = RET_CANCEL;
	/*確認ﾒｯｾｰｼﾞ画面表示*/
	sRet = IndicateMessageByID(pSelf, MB_YESNO, ID_STRING00167);
	if (RET_OK == sRet) {
		/*停止ｺﾏﾝﾄﾞ送信	*/
		int	nRet = StopDataTrace();
#if		(GUISTATE_USE != 0)
		if (0 == nRet) {
			/*停止ｲﾍﾞﾝﾄ送信	*/
			GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_STOP, ID_DTCTRL, NULL, 0, 0) , FALSE);
		}
		else {
			/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
			IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
			/*ｵﾌﾗｲﾝﾍﾞﾝﾄ送信	*/
			GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_OFFLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
		}
#endif/*(GUISTATE_USE != 0)*/
	}
}

static	void	TriggerBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ﾄﾘｶﾞﾎﾞﾀﾝ押下			***/
	/******************************/
	/*ﾄﾘｶﾞｺﾏﾝﾄﾞ送信	*/
	int	nRet = TriggerDataTrace();
#if		(GUISTATE_USE != 0)
	if (0 == nRet) {
		/*ﾄﾘｶﾞｲﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_TRIGGER, ID_DTCTRL, NULL, 0, 0) , FALSE);
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
		/*ｵﾌﾗｲﾝﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_OFFLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
	}
#endif/*(GUISTATE_USE != 0)*/
}

static	void	ReadBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 読出ﾎﾞﾀﾝ押下			***/
	/******************************/
	short	sRet = RET_CANCEL;
	/*確認ﾒｯｾｰｼﾞ画面表示*/
	sRet = IndicateMessageByID(pSelf, MB_YESNO, ID_STRING00167);
	if (RET_OK == sRet) {
		/*設定をﾃﾞﾌｫﾙﾄに戻す	*/
		setDrawDefaultSetting();
#if	(READ_DIRECT != 0)
		/*読出実行	*/
		ReadDataTrace(pSelf);
		/*ｸﾞﾗﾌ描画	*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動	*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*表示書式ﾘｽﾄ制御*/
		MoveFormatList(pSelf, FALSE);
#else	/*#if	(READ_DIRECT != 0)*/
#if		(GUISTATE_USE != 0)
		/*読出ｲﾍﾞﾝﾄ送信		*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_READ, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
		/*ﾄﾚｰｽﾃﾞｰﾀ読込み実行ﾌﾗｸﾞON*/
		setExecReadFlg(TRUE);
#endif	/*#if	(READ_DIRECT != 0)*/
	}
}

static	void	XInitBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** X軸初期値ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (getGraphXPoint() != getDefaultGraphXPoint()) {
		/*ﾃﾞﾌｫﾙﾄ点数設定	*/
		setDefaultGraphXPoint();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	XZoomBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** X軸拡大ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxZoomXScale()) {
		/*ｸﾞﾗﾌ拡大			*/
		ZoomGraphXScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	XFarBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** X軸縮小ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxFarXScale()) {
		/*ｸﾞﾗﾌ縮小			*/
		FarGraphXScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	YInitBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** Y軸最大ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxFarYScale()) {
		/*ﾃﾞﾌｫﾙﾄ表示範囲設定	*/
		setDefaultGraphYScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	YZoomBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** Y軸拡大ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxZoomYScale()) {
		/*ｸﾞﾗﾌ拡大			*/
		ZoomGraphYScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	YFarBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** Y軸縮小ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxFarYScale()) {
		/*ｸﾞﾗﾌ縮小			*/
		FarGraphYScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	GraphBasicCtrlOnDraw(void *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/**********************************/
	/*** ｸﾞﾗﾌ表示用基本ｺﾝﾛｰﾙ再描画	***/
	/**********************************/
	GWDC		*pGWDC = (GWDC*)lLParam;
	HGDRAW		hDraw = pGWDC->hDraw;
	/*ｸﾞﾗﾌ描画			*/
	PanelDrawChannelDataTraceGraph(pSelf, hDraw);
	setChangeGraphDraw(FALSE);
}

static	void	ListCtrlBasicCtrlOnRelease(void *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	/**********************************/
	/*** 表示書式ﾘｽﾄ制御ｺﾝﾄﾛｰﾙ押下	***/
	/**********************************/
	/*表示書式ﾘｽﾄ制御*/
	MoveFormatList(pSelf, FALSE);
	/*自身のｵﾌﾞｼﾞｪｸﾄ取得*/
	GBasicControl	*pBasic = NULL;
	pBasic = (GBasicControl*)GetMyVmt->GetChildAt(pSelf, gwPanelBasicListCtrl);
	if (NULL != pBasic) {
		GBasicControl_SetVisibleStatus(pBasic, FALSE);		/*非表示*/
		GBasicControl_SetEnableStatus(pBasic, FALSE);		/*入力不許可*/
	}
}

static	void	DispBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 表示書式ﾎﾞﾀﾝ押下		***/
	/******************************/
	GList			*pList	= NULL;
	GBasicControl	*pBasic = NULL;
	/*ﾘｽﾄ制御用基本ｺﾝﾄﾛｰﾙのｵﾌﾞｼﾞｪｸﾄ取得*/
	pBasic = (GBasicControl*)GetMyVmt->GetChildAt(pSelf, gwPanelBasicListCtrl);
	if (NULL != pBasic) {
		GBasicControl_SetVisibleStatus(pBasic, FALSE);		/*非表示*/
		GBasicControl_SetEnableStatus(pBasic, FALSE);		/*入力不許可*/
	}
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelFormatList);
	if (NULL != pList) {
		if (TRUE == GList_GetVisibleStatus(pList)) {
			/*表示されていたら、非表示にする*/
			/*表示書式ﾘｽﾄ制御*/
			MoveFormatList(pSelf, FALSE);
			GBasicControl_SetVisibleStatus(pBasic, FALSE);		/*非表示*/
			GBasicControl_SetEnableStatus(pBasic, FALSE);		/*入力不許可*/
		}
		else {
			/*非表示の場合、表示する*/
			/*表示書式ﾘｽﾄ制御*/
			MoveFormatList(pSelf, TRUE);
			GBasicControl_SetVisibleStatus(pBasic, TRUE);		/*表示*/
			GBasicControl_SetEnableStatus(pBasic, TRUE);		/*入力許可*/
			/*選択されている書式を選択*/
			GList_SetCurrentSelect(pList, (long)getChannelFormat());
		}
	}
}

static	void	HLBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌ左移動ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsGraphPointMin()) {
		/*ｸﾞﾗﾌ表示開始位置ﾃﾞｸﾘﾒﾝﾄ*/
		DecGraphPointTop();
		/*ｸﾞﾗﾌ再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	FormatListOnRelease(void *pSelf)
{
	/******************************/
	/*** 表示書式ﾘｽﾄ選択		***/
	/******************************/
	GList		*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelFormatList);
	if (NULL != pList) {
		if (FALSE == GList_GetVisibleStatus(pList)) {
			/*非表示なら何もしない*/
			return;
		}
		/*選択されている書式を保存*/
		setChannelFormat((WORD)GList_GetCurrentSelect(pList));
		/*表示書式ﾘｽﾄ制御*/
		MoveFormatList(pSelf, FALSE);
		/*ﾘｽﾄ制御用基本ｺﾝﾄﾛｰﾙのｵﾌﾞｼﾞｪｸﾄ取得*/
		GBasicControl	*pBasic = (GBasicControl*)GetMyVmt->GetChildAt(pSelf, gwPanelBasicListCtrl);
		if (NULL != pBasic) {
			GBasicControl_SetVisibleStatus(pBasic, FALSE);		/*非表示*/
			GBasicControl_SetEnableStatus(pBasic, FALSE);		/*入力不許可*/
		}
		/*画面再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
	}
}

static	void	HPageLBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌ左ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下***/
	/******************************/
	if (!IsGraphPointMin()) {
		/*ｸﾞﾗﾌ表示開始位置ﾍﾟｰｼﾞﾃﾞｸﾘﾒﾝﾄ*/
		DecPageGraphPointTop();
		/*ｶｰｿﾙを右端へ*/
		MoveREdgeCurPos();
		/*ｸﾞﾗﾌ再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	HRBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌ右移動ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsGraphPointMax()) {
		/*ｸﾞﾗﾌ表示開始位置ｲﾝｸﾘﾒﾝﾄ*/
		IncGraphPointTop();
		/*ｸﾞﾗﾌ再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	HPageRBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌ右ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下***/
	/******************************/
	if (!IsGraphPointMax()) {
		/*ｸﾞﾗﾌ表示開始位置ﾍﾟｰｼﾞｲﾝｸﾘﾒﾝﾄ*/
		IncPageGraphPointTop();
		/*ｶｰｿﾙを左端へ	*/
		MoveLEdgeCurPos();
		/*ｸﾞﾗﾌ再描画	*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動		*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	CurHLBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｶｰｿﾙ左移動ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMinCurPos()) {
		/*ｶｰｿﾙ位置ﾃﾞｸﾘﾒﾝﾄ*/
		MoveLCurPos();
		/*ｶｰｿﾙ位置値再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	CurHPageLBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｶｰｿﾙ左ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下***/
	/******************************/
	if (!IsMinCurPos()) {
		/*ｶｰｿﾙ位置ﾃﾞｸﾘﾒﾝﾄ*/
		MoveLLCurPos();
		/*ｶｰｿﾙ位置値再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	CurHRBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｶｰｿﾙ右移動ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (!IsMaxCurPos()) {
		/*ｶｰｿﾙ位置ｲﾝｸﾘﾒﾝﾄ*/
		MoveRCurPos();
		/*ｶｰｿﾙ位置値再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	CurHPageRBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｶｰｿﾙ右ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下***/
	/******************************/
	if (!IsMaxCurPos()) {
		/*ｶｰｿﾙ位置ｲﾝｸﾘﾒﾝﾄ*/
		MoveRRCurPos();
		/*ｶｰｿﾙ位置値再描画*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	UpBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌｱｯﾌﾟﾎﾞﾀﾝ押下	***/
	/******************************/
	if (!IsMaxYScale()) {
		/*ｸﾞﾗﾌ表示ｱｯﾌﾟ*/
		IncGraphYScale();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	DownBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｸﾞﾗﾌ表示ﾀﾞｳﾝﾎﾞﾀﾝ押下	***/
	/******************************/
	if (!IsMinYScale()) {
		/*ｸﾞﾗﾌ表示ﾀﾞｳﾝ*/
		DecGraphYScale();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	PageUpBtnOnRelease(void *pSelf)
{
	/**************************************/
	/*** 表示範囲表示ﾍﾟｰｼﾞｱｯﾌﾟﾎﾞﾀﾝ押下	***/
	/**************************************/
	if (!IsMaxYScale()) {
		/*ｸﾞﾗﾌ表示ﾍﾟｰｼﾞｱｯﾌﾟ*/
		IncPageGraphYScale();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	PageDownBtnOnRelease(void *pSelf)
{
	/**************************************/
	/*** 表示範囲表示ﾍﾟｰｼﾞﾀﾞｳﾝﾎﾞﾀﾝ押下		***/
	/**************************************/
	if (!IsMinYScale()) {
		/*ｸﾞﾗﾌ表示ﾍﾟｰｼﾞﾀﾞｳﾝ*/
		DecPageGraphYScale();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	TxtTimeOnRelease(void *pSelf)
{
	/******************************/
	/*** ｶｰｿﾙ位置時間ｸﾘｯｸ		***/
	/******************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelCursorTime);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存		*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*数値入力画面表示*/
	short	sRet = RET_CANCEL;
	WORD	wPos = 0;
	sRet = Tenkey(
					INPUTTYPE_CUR,																	/*ﾀｲﾌﾟ設定*/
					(float)((float)GetCurPosTimeVal() / (float)DATATRACE_SAMPTIME_PER),				/*現在値設定*/
					(float)((float)GetSamplingTime(SAMP_IDX_5) / (float)DATATRACE_SAMPTIME_PER),	/*最大値設定*/
					(float)((float)GetSamplingTime(SAMP_IDX_1) / (float)DATATRACE_SAMPTIME_PER)		/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得	*/
		float	fVal = getNumInputVal();
		/*入力値を保存	*/
		setCurPosTime((long)(fVal * DATATRACE_SAMPTIME_PER));
		/*ｶｰｿﾙ位置取得	*/
		wPos = GetCurPosByTime();
		/*ｶｰｿﾙ位置ﾁｪｯｸ		*/
		if ((0 <= wPos) && (wPos < getGraphXPoint())) {
			/*ｶｰｿﾙ位置設定	*/
			setCursorPos(wPos);
			/*ｶｰｿﾙ位置値再描画*/
			DrawChannelDataTrace(DATATRACE_DRAW_ALL);
			/*ｶｰｿﾙ移動*/
			MoveCursor();
			/*再描画登録*/
			GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		}
	}
	/*再描画ﾌﾗｸﾞON	*/
	setChangeGraphDraw(TRUE);
}

static	void	CaptureBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** ｷｬﾌﾟﾁｬﾎﾞﾀﾝ押下			***/
	/******************************/
	int nRet = ScreenCapture();
	if (0 != nRet) {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
	}
	else {
		/*ｷｬﾌﾟﾁｬ起動成功なら、状態ﾁｪｯｸ*/
		nRet = CheckScreenCapture();
		if (0 != nRet) {
			/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
			IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
		}
	}
}

static	void	SaveCSVBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** CSV保存ﾎﾞﾀﾝ押下		***/
	/******************************/
	int nRet = SaveCSVFile();
	if (0 != nRet) {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
	}
}

static	void	OnCreateProc(void *pSelf)
{
	/******************************/
	/*** OnCreateﾊﾝﾄﾞﾗ			***/
	/******************************/
	/*ﾀｲﾏ起動*/
	StartPanelTimer(pSelf);
}

static	void	PreDeleteProc(void *pSelf)
{
	/******************************/
	/*** PreDeleteﾊﾝﾄﾞﾗ			***/
	/******************************/
	/*ﾀｲﾏ停止*/
	StopPanelTimer(pSelf);
}

static	void	OnTimerProc(void *pSelf, unsigned short usTimerID)
{
	/******************************/
	/*** OnTimerﾊﾝﾄﾞﾗ			***/
	/******************************/
	if (TIMER_ID_PANELTIMERPROC == usTimerID) {
		PanelTimerProc(pSelf);
	}
}


/**************************************************************************/
/***																	***/
/***	以降、内部処理関数												***/
/***																	***/
/**************************************************************************/
/******************************/
/***	ﾄﾚｰｽﾃﾞｰﾀ読出		***/
/******************************/
static	short	ReadDataTrace(void *pSelf)
{
	short	sRet= 0;

#if	(READ_DIRECT != 0)
#if		(GUISTATE_USE != 0)
	/*読出ｲﾍﾞﾝﾄ送信		*/
	GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_READ, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
#endif	/*#if	(READ_DIRECT != 0)*/
	/*読出ｺﾏﾝﾄﾞ送信	*/
	int	nRet = ReadTraceData();
	if (0 == nRet) {
#if		(GUISTATE_USE != 0)
		/*読出完了ｲﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_READEND, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
#if	(READ_DIRECT != 0)
//		/*ｸﾞﾗﾌ描画			*/
//		DrawChannelDataTrace(DATATRACE_DRAW_ALL);
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
#endif	/*#if	(READ_DIRECT != 0)*/
	}
	else {
		sRet = -1;
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
#if		(GUISTATE_USE != 0)
		/*ｵﾌﾗｲﾝｲﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_OFFLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
	}

	return(sRet);
}

/******************************/
/***	定周期処理			***/
/******************************/
static	void	PanelTimerProc(void *pSelf)
{
	int				nRet = 0;
	WORD			wStatus = 0, wNowState = 0;
	WORD			wVal = 0, wEvent = 0xFFFF;
	GStaticText		*pSText		= NULL;
	/*定周期ﾀｲﾏ停止*/
	StopPanelTimer(pSelf);
	/*初期化ﾁｪｯｸ*/
	if (getInitializeConfigData()) {
#if	(READ_DIRECT != 0)
		;	/*nop*/
#else	/*#if	(READ_DIRECT != 0)*/
		if (TRUE == getExecReadFlg()) {
			/*ﾄﾚｰｽﾃﾞｰﾀ読出し実行*/
			short	sRet = ReadDataTrace(pSelf);
			if (0 == sRet) {
				/*ｶｰｿﾙ位置値再描画*/
				DrawChannelDataTrace(DATATRACE_DRAW_ALL);
				/*ｶｰｿﾙ移動*/
				MoveCursor();
				/*読出し実行ﾌﾗｸﾞOFF*/
				setExecReadFlg(FALSE);
				/*現在状態に基づいた表示に変更*/
				SetCtrlStatus(wStatus);
				/*再描画	*/
				GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
				/*表示書式ﾘｽﾄ制御*/
				MoveFormatList(pSelf, FALSE);
			}
			/*終了*/
			goto EXIT_PanelTimerProc;
		}
#endif	/*#if	(READ_DIRECT != 0)*/
		/*CPUﾓｰﾄﾞ取得	*/
		nRet = GetContorollerStatusCom(&wVal);
		if (0 == nRet) {
			/*現在の状態取得	*/
			wNowState = GetDTCtrlNowStatus();
			/*現在の状態ﾁｪｯｸ	*/
			if (ID_MAIN_STATE_OFFLINE == wNowState) {
				/*ｵﾌﾗｲﾝだったらｵﾝﾗｲﾝｲﾍﾞﾝﾄ送信して終了	*/
				GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_ONLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
				goto EXIT_PanelTimerProc;
			}
			/*ﾓｰﾄﾞ変化あり？	*/
			if (getCurrentCPUState() != wVal) {
				/*取得したﾓｰﾄﾞを表示	*/
				pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelModeCtrl);
				if (NULL != pSText) {
					GStaticText_SetStringID(pSText, gwPanelModeStringID[wVal]);
				}
				/*取得したﾓｰﾄﾞを保存	*/
				setCurrentCPUState(wVal);
			}
		}
		/*ﾄﾚｰｽ状態取得	*/
		nRet = ReadTraceStatus(&wVal);
		if (0 == nRet) {
			/*現在の状態取得	*/
			wNowState = GetDTCtrlNowStatus();
			wStatus = wNowState;
			/*現在の状態ﾁｪｯｸ	*/
			if ((ID_MAIN_STATE_READING != wNowState) || (ID_MAIN_STATE_AUTOREADING != wNowState)) {
				/*読出中でなければ、取得した状態ﾁｪｯｸ*/
				switch(wVal & 0xF800) {
				case	0xA000:
					wStatus	= ID_MAIN_STATE_SAMP;		/*ｻﾝﾌﾟﾘﾝｸﾞ	*/
					break;
				case	0x0800:
					wStatus = ID_MAIN_STATE_END;		/*終了		*/
					break;
				case	0xE800:
					wStatus = ID_MAIN_STATE_TRIGGER;	/*ﾄﾘｶﾞ済み	*/
					wEvent	= ID_MAIN_EVENT_BTN_TRIGGER;
					break;
				case	0xA800:
					wStatus = ID_MAIN_STATE_TRIGGER;	/*ﾄﾘｶﾞ済み	*/
					wEvent	= ID_MAIN_EVENT_BTN_TRIGGER;
					break;
				case	0xE000:
					wStatus = ID_MAIN_STATE_TRIGGER;	/*ﾄﾘｶﾞ済み	*/
					wEvent	= ID_MAIN_EVENT_BTN_TRIGGER;
					break;
				case	0x1800:
					wStatus = ID_MAIN_STATE_COMP;		/*完了		*/
					wEvent	= ID_MAIN_EVENT_TRACEEND;
					break;
				default:
					wStatus = ID_MAIN_STATE_IDLE;		/*ｱｲﾄﾞﾙ		*/
					break;
				}
				/*変化ありかﾁｪｯｸ*/
				if (wNowState != wStatus) {
#if		(GUISTATE_USE != 0)
					if (0xFFFF != wEvent) {
						/*ｲﾍﾞﾝﾄ送信		*/
						GESetEvent(CreateStateEventMsg(wEvent, ID_DTCTRL, NULL, 0, 0) , FALSE);
					}
#endif/*(GUISTATE_USE != 0)*/
					/*ﾄﾘｶﾞ済みか？*/
					if (ID_MAIN_STATE_TRIGGER == wStatus) {
						wNowState = ID_MAIN_STATE_TRIGGER;
					}
					/*ｵﾌﾗｲﾝからｱｲﾄﾞﾙor終了への変化か？*/
					if (
						(ID_MAIN_STATE_OFFLINE == wNowState) &&	/*現在ｵﾌﾗｲﾝ	*/
						(
							(ID_MAIN_STATE_IDLE == wStatus) ||	/*ｱｲﾄﾞﾙ		*/
							(ID_MAIN_STATE_END == wStatus)		/*終了		*/
						)
						) {
						wNowState = ID_MAIN_STATE_END;
					}
					else {
						/*元の状態がｻﾝﾌﾟﾘﾝｸﾞでないなら、監視処理終了	*/
						if ((ID_MAIN_STATE_SAMP == wNowState) || (ID_MAIN_STATE_TRIGGER == wNowState)) {
							/*ﾄﾚｰｽ完了ﾁｪｯｸ	*/
							if ((wVal & 0x1000)) {		/*AR508.12がONならﾄﾚｰｽ完了*/
#if	(READ_DIRECT != 0)
								/*完了ﾌﾗｸﾞがONなので、読出実行*/
								ReadDataTrace(pSelf);
								/*ｶｰｿﾙ位置値再描画*/
								DrawChannelDataTrace(DATATRACE_DRAW_ALL);
								/*ｶｰｿﾙ移動*/
								MoveCursor();
								/*表示書式ﾘｽﾄ制御*/
								MoveFormatList(pSelf, FALSE);
#else	/*#if	(READ_DIRECT != 0)*/
#if		(GUISTATE_USE != 0)
								/*読出ｲﾍﾞﾝﾄ送信		*/
								GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_BTN_READ, ID_DTCTRL, NULL, 0, 0) , FALSE);
#endif/*(GUISTATE_USE != 0)*/
								/*ﾄﾚｰｽﾃﾞｰﾀ読込み実行ﾌﾗｸﾞON*/
								setExecReadFlg(TRUE);
#endif	/*#if	(READ_DIRECT != 0)*/
							}
						}
					}
					/*現在状態に基づいた表示に変更*/
					SetCtrlStatus(wStatus);
				}
			}
		}
	}
EXIT_PanelTimerProc:;
	/*定周期ﾀｲﾏ開始*/
	StartPanelTimer(pSelf);
}


#define	DRAW_GRAPH_CLIP

static	void	PanelDrawChannelDataTraceGraph(void *pSelf, HGDRAW hDraw)
{
	WORD			i;
	WORD			wGraphCount = 0;
	GRect			rectR = {0}, rectSave = {0};
#ifdef	DRAW_GRAPH_CLIP
	GRect			grClient = {0}, grClipBak = {0};
#endif	/*#ifdef	DRAW_GRAPH_CLIP*/
	GStaticText		*pStatic	= NULL;
	GBasicControl	*pBasic = NULL;
	short			sLen = 0, nRet = 0;
	/*ｸﾞﾗﾌ描画ｺﾝﾄﾛｰﾙ取得*/
	pBasic = (GBasicControl*)GetMyVmt->GetChildAt(pSelf, gwPanelGraphCtrl);
	if (NULL == pBasic) {
		return;
	}
	/*描画領域取得*/
	GBasicControl_GetBounds(pBasic, &rectR);
	/*描画領域保存*/
	rectSave = rectR;
	/*相対座標に変換する*/
	sLen = rectR.nXmin;
	rectR.nXmin = 0;
	rectR.nXmax -= sLen;
	sLen = rectR.nYmin;
	rectR.nYmin = 0;
	rectR.nYmax -= sLen;
	/*描画領域保存*/
	setGraphCtrlRect(rectR);
#ifdef	DRAW_GRAPH_CLIP
	/*相対座標でｸﾘｯﾋﾟﾝｸﾞ*/
	grClient = rectR;
	nRet = GDInceptClipRect(hDraw, &grClient, &grClipBak);
	if (nRet == FALSE) {
		return;
	}
#endif	/*#ifdef	DRAW_GRAPH_CLIP*/
	/*描画開始*/
	GDBeginDraw(hDraw);
	/*ｸﾞﾗﾌ背景塗潰し矩形描画*/
	GDSetPenColor(hDraw, getGraphBackColor());		/*ペン色を設定		*/
	GDSetBackColor(hDraw, getGraphBackColor());		/*背景色を設定		*/
	GDDrawRect(hDraw, &rectR);						/*矩形描画			*/
	/*読出済みﾁｪｯｸ	*/
	if (0 < getChannelDataCount()) {
		/*描画するｸﾞﾗﾌ本数取得*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			wGraphCount = getChannelGraphCount();
		}
		else {
			wGraphCount = (getChannelGraphCount() / 2);
		}
		/*ｸﾞﾗﾌ描画実施*/
		for (i = 0; i < wGraphCount; i++) {
			/*描画ﾁｪｯｸ*/
			if (i >= getChannelAddrCount()) {
				break;
			}
			/*線ﾊﾟﾀｰﾝ（実線）設定*/
			GDSetPenDash(hDraw, 0);
			/*線太さ（1）設定*/
			GDSetPenSize(hDraw, 1, 1);
			/*ﾍﾟﾝ色をｸﾞﾗﾌ色に設定*/
			GDSetPenColor(hDraw, getChannelGraphColor(i));
			/*ｸﾞﾗﾌ描画*/
			PanelDrawChannelGraph(hDraw, i);
		}
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間設定*/
		DrawSamplingTime();
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間単位表示	*/
		pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSampUnitCtrl);
		if (NULL != pStatic) {
			GStaticText_SetStringID(pStatic, gwPanelSampUnitStringID[getSamplingKind()]);
		}
		/*表示範囲最大値・最小値表示*/
		DrawChannelScaleMaxMin(
								getSampInfoCtrl(SAMP_IDX_VALMAX),	/*最大*/
								getSampInfoCtrl(SAMP_IDX_VALMIN)	/*最小*/
								);
	}
	/*描画終了*/
	GDEndDraw(hDraw);
#ifdef	DRAW_GRAPH_CLIP
	/*ｸﾘｯﾋﾟﾝｸﾞを元に戻す*/
	GDSetClipRect(hDraw, &grClipBak);
#endif	/*#ifdef	DRAW_GRAPH_CLIP*/
	/*描画領域戻す*/
	setGraphCtrlRect(rectSave);
}

static	void	PanelDrawChannelGraph(HGDRAW hDraw, WORD wIndex)
{
	WORD		i = 0;
	float		fXLen = 0, fYLen = 0;
	float		fXPoint = 0, fYPoint = 0.0;
	DWORD		dwVal = 0, dwBefVal = 0;
	WORD		*pwData = NULL;
	WORD		*pwDataH = NULL;
	/*ﾃﾞｰﾀﾊﾞｯﾌｧ取得*/
	if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
		pwData = getChannelTraceData(wIndex);
	}
	else {
		/*機種ﾁｪｯｸ*/
		if (PLC_MODEL_CJ2 == getHostModel()) {			/*CJ2*/
			pwDataH = getChannelTraceData(wIndex * 2);
			pwData = getChannelTraceData((wIndex * 2) + 1);
		}
		else {			/*CJ2以外*/
			pwData = getChannelTraceData(wIndex * 2);
			pwDataH = getChannelTraceData((wIndex * 2) + 1);
		}
	}
	if (NULL != pwData) {
		/*表示点数より、ｸﾞﾗﾌﾎﾟｲﾝﾄ間の幅を取得*/
		fXLen =  (float)(getGraphCtrlXLen()) / (float)(getGraphXPoint() - 1);
		/*Y軸1単位当たりの高さ取得*/
		fYLen = (float)((double)getGraphCtrlYLen() / (double)(getGraphYMaxScale() - getGraphYMinScale()));
		/*最初の値取得*/
		if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
			dwVal = (DWORD)pwData[getGraphPointTop()];
		}
		else {
			WORD	wHigh = pwDataH[getGraphPointTop()];
			WORD	wLow = pwData[getGraphPointTop()];
			dwVal = (DWORD)((wHigh << 16) | wLow);
		}
		/*ｸﾞﾗﾌ描画開始座標(OFF位置)取得*/
		fXPoint = (float)getGraphCtrlXmin();	/*X軸開始位置はｺﾝﾄﾛｰﾙのX座標*/
		fYPoint = (float)((double)getGraphCtrlYmax() -
						(double)((double)((double)dwVal - (double)getGraphYMinScale()) * (double)fYLen));
		/*座標を初期位置に移動*/
		GDMoveTo(hDraw, (short)fXPoint, (short)fYPoint);
		dwBefVal = dwVal;
		/*ｸﾞﾗﾌ描画開始*/
		for (i = 1; i < getGraphXPoint(); i++) {
			/*終了ﾁｪｯｸ*/
			if (getChannelDataCount() <= (getGraphPointTop() + i)) {
				break;
			}
			/*次の移動X座標取得*/
			fXPoint += fXLen;
			/*次の値取得*/
			if (GRAPHDATA_ONE == getChannelAddrUnit()) {	/*1WORD*/
				dwVal = (DWORD)pwData[getGraphPointTop() + i];
			}
			else {
				WORD	wHigh = pwDataH[getGraphPointTop() + i];
				WORD	wLow = pwData[getGraphPointTop() + i];
				dwVal = (DWORD)((wHigh << 16) | wLow);
			}
			/*次の移動Y座標取得*/
			fYPoint = (float)((double)getGraphCtrlYmax() -
							(double)((double)((double)dwVal - (double)getGraphYMinScale()) * (double)fYLen));
			if (
				(dwBefVal < getGraphYMinScale()) && (dwVal < getGraphYMinScale())	||
				(dwBefVal > getGraphYMaxScale()) && (dwVal > getGraphYMaxScale())
			) {
				/*範囲外は線を引かず、移動だけにする*/
				GDMoveTo(hDraw, (short)fXPoint, (short)fYPoint);
			}
			else {
				/*次の値までの線を描画*/
				GDLineTo(hDraw, (short)fXPoint, (short)fYPoint);
			}
			/*描画終了ﾁｪｯｸ*/
			if (fXPoint >= (float)getGraphCtrlXmax()) {
				break;
			}
			/*今回値を保存*/
			dwBefVal = dwVal;
		}
	}
}

/*表示書式ﾘｽﾄ設定*/
static	void	SetChannelFormatList(void *pSelf)
{
	WORD		i;
	GList		*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelFormatList);
	if (NULL != pList) {
		/*表示書式ﾘｽﾄ文字列設定*/
		for (i = 0; i < CHLADDR_FORMAT_MAX; i++) {
			/*ｱﾄﾞﾚｽ表示*/
			GList_AddString(pList, GRCLoadString(getChannelFormatStrID(i)));
		}
		/*ﾘｽﾄの初期表示位置保存*/
		GList_GetBounds(pList, &rectListOrg);
		/*ﾘｽﾄの非表示時の位置保存*/
		rectListMove.nXmin = rectListOrg.nXmin + 100;
		rectListMove.nXmax = rectListOrg.nXmax + 100;
		rectListMove.nYmin = rectListOrg.nYmin;
		rectListMove.nYmax = rectListOrg.nYmax;
		/*表示書式ﾘｽﾄ制御*/
		MoveFormatList(pSelf, FALSE);
	}
}

static	short	IndicateMessageByID(void *pSelf, WORD wMsgKind, WORD wMsgID)
{
	short	sRet = 0;
	/*定周期ﾀｲﾏ停止*/
	StopPanelTimer(pSelf);
	/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
	sRet = MessageBoxByID(wMsgKind, wMsgID);
	/*定周期ﾀｲﾏ開始*/
	StartPanelTimer(pSelf);

	return(sRet);
}

static	short	StartPanelTimer(void *pSelf)
{
	unsigned long	ulTimerInterval	= TIMER_ID_PANELTIMERPROC_INTERVAL; /*タイマ間隔*/
	unsigned short	usTimerID		= TIMER_ID_PANELTIMERPROC;
	/*ﾀｲﾏ起動*/
	GESetTimer(pSelf, usTimerID, ulTimerInterval);
}

static	short	StopPanelTimer(void *pSelf)
{
	/*ﾀｲﾏ停止*/
	GEKillTimer(pSelf, TIMER_ID_PANELTIMERPROC);
}

/***********************************************************
	ﾘｽﾄが非表示・入力不許可に関わらず、ﾀｯﾁをひらってしまい、
	ﾘｽﾄの下の部品が動作しないための対策として、
	ﾘｽﾄが非表示のときは画面外に出すようにする。
	GENにて対策がされれば不要な処理となる
***********************************************************/
static	void	MoveFormatList(void *pSelf, BOOL bStatus)
{
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	GList	*pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelFormatList);
	if (NULL != pList) {
		/*ﾘｽﾄのｽｸﾛｰﾙﾊﾞｰ非表示*/
		GList_SetVisibleScrollBarStatus(pList, FALSE);
		/*ﾘｽﾄ非表示*/
		GList_SetVisibleStatus(pList, bStatus);
		/*ﾘｽﾄ入力不許可*/
		GList_SetEnableStatus(pList, bStatus);
		/*ﾘｽﾄの表示位置設定*/
		if (bStatus) {
			GList_SetBounds(pList, &rectListOrg);		/*表示*/
		}
		else {
			GList_SetBounds(pList, &rectListMove);		/*非表示*/
		}
	}
}

#ifdef __cplusplus
};
#endif
