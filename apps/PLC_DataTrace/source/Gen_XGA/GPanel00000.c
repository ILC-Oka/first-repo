#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00000.h"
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
#include "gsline.h"
#include "gspoly.h"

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

#include "GPanel00000.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwPanelBtnCtrlIDTbl[CTRL_BTN_MAX] =
{
	IDX_GPANEL00000_GBTNEXEC,		/*実行ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNSTOP,		/*停止ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNTRIGGER,	/*ﾄﾘｶﾞﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNREAD,		/*読出ﾎﾞﾀﾝ		*/
};

static WORD	gwPanelConfigReadCtrlIDTbl[CONFIGREAD_CTRL_MAX] =
{
	IDX_GPANEL00000_GBTNHL,			/*ｸﾞﾗﾌ表示移動制御ﾎﾞﾀﾝ	*/
	IDX_GPANEL00000_GBTNHPAGEL,
	IDX_GPANEL00000_GBTNHPAGER,
	IDX_GPANEL00000_GBTNHR,
	IDX_GPANEL00000_GBTNCURHL,		/*ｶｰｿﾙ移動制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNCURHPAGEL,
	IDX_GPANEL00000_GBTNCURHPAGER,
	IDX_GPANEL00000_GBTNCURHR,
	IDX_GPANEL00000_GBTNUP,			/*表示ｱﾄﾞﾚｽ制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNDOWN,
	IDX_GPANEL00000_GBTNINIT,		/*表示点数制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GBTNZOOM,
	IDX_GPANEL00000_GBTNFAR,
	IDX_GPANEL00000_GBTNDISP,		/*接点表示方法制御ﾎﾞﾀﾝ		*/
	IDX_GPANEL00000_GTXTTIME,		/*ｶｰｿﾙ現在位置時間表示ﾃｷｽﾄ	*/
};

static WORD	gwPanelSampCtrlIDTbl[SAMP_IDX_MAX] =
{
	IDX_GPANEL00000_GTXTTIMEVAL1,	/*ｻﾝﾌﾟﾘﾝｸﾞ時間目盛	*/
	IDX_GPANEL00000_GTXTTIMEVAL2,
	IDX_GPANEL00000_GTXTTIMEVAL3,
	IDX_GPANEL00000_GTXTTIMEVAL4,
	IDX_GPANEL00000_GTXTTIMEVAL5,
	IDX_GPANEL00000_GSTXTTIMEUNIT,	/*ｻﾝﾌﾟﾘﾝｸﾞ単位		*/
	GRAPH_DISP_CTRLID_TERMINATOR,
	GRAPH_DISP_CTRLID_TERMINATOR,
};

static WORD	gwPanelStaticTextCtrl	= IDX_GPANEL00000_GSTXTSTATE;
static WORD	gwPanelGraphCtrl		= IDX_GPANEL00000_GBASICCONTROL00102;

static WORD	gwPanelAddrCtrlIDTbl[][CTRL_IDX_MAX] =
{	/*変数種別						ｱﾄﾞﾚｽ						ｶｰｿﾙ位置値*/
	{IDX_GPANEL00000_GTXTITEM1_1,	IDX_GPANEL00000_GTXTITEM1_2,	IDX_GPANEL00000_GSTEXTVAL1,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM2_1,	IDX_GPANEL00000_GTXTITEM2_2,	IDX_GPANEL00000_GSTEXTVAL2,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM3_1,	IDX_GPANEL00000_GTXTITEM3_2,	IDX_GPANEL00000_GSTEXTVAL3,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM4_1,	IDX_GPANEL00000_GTXTITEM4_2,	IDX_GPANEL00000_GSTEXTVAL4,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM5_1,	IDX_GPANEL00000_GTXTITEM5_2,	IDX_GPANEL00000_GSTEXTVAL5,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM6_1,	IDX_GPANEL00000_GTXTITEM6_2,	IDX_GPANEL00000_GSTEXTVAL6,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM7_1,	IDX_GPANEL00000_GTXTITEM7_2,	IDX_GPANEL00000_GSTEXTVAL7,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM8_1,	IDX_GPANEL00000_GTXTITEM8_2,	IDX_GPANEL00000_GSTEXTVAL8,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM9_1,	IDX_GPANEL00000_GTXTITEM9_2,	IDX_GPANEL00000_GSTEXTVAL9,		GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM10_1,	IDX_GPANEL00000_GTXTITEM10_2,	IDX_GPANEL00000_GSTEXTVAL10,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM11_1,	IDX_GPANEL00000_GTXTITEM11_2,	IDX_GPANEL00000_GSTEXTVAL11,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{IDX_GPANEL00000_GTXTITEM12_1,	IDX_GPANEL00000_GTXTITEM12_2,	IDX_GPANEL00000_GSTEXTVAL12,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
	{GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR,	GRAPH_DISP_CTRLID_TERMINATOR},
};

static WORD	gwPanelCurCtrlIDTbl[CUR_IDX_MAX] =
{
	IDX_GPANEL00000_GSPOLY00095,	/*多角形	*/
	IDX_GPANEL00000_GSLINE00097		/*直線		*/
};

static WORD	gwPanelHostCtrl	= IDX_GPANEL00000_GTXTHOST;				/*ﾎｽﾄ名称	*/
static WORD	gwPanelCPUCtrl	= IDX_GPANEL00000_GTXTCPU;				/*機種名	*/
static WORD	gwPanelModeCtrl	= IDX_GPANEL00000_GSTXTCPUSTATE;		/*ﾓｰﾄﾞ		*/
static WORD	gwPanelModeStringID[]	=
{
	ID_STRING00052A,	/*ｵﾌﾗｲﾝ（PROGRAMとする）*/
	ID_STRING00052A,	/*PROGRAM				*/
	ID_STRING00053,		/*MONITOR				*/
	ID_STRING00054		/*RUN					*/
};

static WORD	gwPanelSampUnitStringID[]	=
{
	ID_STRING00051,	/*秒	*/
	ID_STRING00050,	/*ｻﾝﾌﾟﾙ	*/
};

static WORD	gwPanelCursorTime	= IDX_GPANEL00000_GTXTTIME;			/*ｶｰｿﾙ位置時間		*/
static WORD	gwPanelBtnChannel	= IDX_GPANEL00000_GBTNCHANNEL;		/*ﾁｬﾈﾙ表示ﾎﾞﾀﾝ*/

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00000_VMT, pSelf)

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
static	void	Initialize_GPanel00000(void *pSelf);
static	void	Terminate_GPanel00000(void *pSelf);
static	void	ExecBtnOnRelease(void *pSelf);
static	void	StopBtnOnRelease(void *pSelf);
static	void	TriggerBtnOnRelease(void *pSelf);
static	void	ReadBtnOnRelease(void *pSelf);
static	void	InitBtnOnRelease(void *pSelf);
static	void	ZoomBtnOnRelease(void *pSelf);
static	void	FarBtnOnRelease(void *pSelf);
static	void	GraphBasicCtrlOnDraw(void *pSelf, unsigned short usMessage, long lLParam, long lUParam);
static	void	DispBtnOnRelease(void *pSelf);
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
static	void	TxtTimeOnRelease(void *pSelf);
static	void	CaptureBtnOnRelease(void *pSelf);
static	void	SaveCSVBtnOnRelease(void *pSelf);

static	void	OnCreateProc(void *pSelf);
static	void	PreDeleteProc(void *pSelf);
static	void	OnTimerProc(void *pSelf, unsigned short usTimerID);

static	void	ReadDataTrace(void *pSelf);
static	void	PanelTimerProc(void *pSelf);

static	void	PanelDrawBitDataTraceGraph(void *pSelf, HGDRAW hDraw);
static	void	PanelDrawBitGraph(HGDRAW hDraw, WORD wIndex);

static	short	IndicateMessageByID(void *pSelf, WORD wMsgKind, WORD wMsgID);
static	short	StartPanelTimer(void *pSelf);
static	short	StopPanelTimer(void *pSelf);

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
static const GPanel00000_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00000_MessageProcedure,
	GPanel00000_CallBackMessageProcedure,
	GPanel00000_GetType,
	GPanel00000_GetID,
	GPanel00000_GetXPosition,
	GPanel00000_GetYPosition,
	GPanel00000_GetPosition,
	GPanel00000_GetWidth,
	GPanel00000_GetHeight,
	GPanel00000_GetSize,
	GPanel00000_SetBounds,
	GPanel00000_GetBounds,
	GPanel00000_CalcClientRect,
	GPanel00000_GetClientRect,
	GPanel00000_ClientToScreen,
	GPanel00000_GetStyle,
	GPanel00000_SetVisibleStatus,
	GPanel00000_GetVisibleStatus,
	GPanel00000_SetEnableStatus,
	GPanel00000_GetEnableStatus,
	GPanel00000_SetConsumableStatus,
	GPanel00000_GetConsumableStatus,
	GPanel00000_SetCaptionStatus,
	GPanel00000_GetCaptionStatus,
	GPanel00000_SetFocusStatus,
	GPanel00000_GetFocusStatus,
	GPanel00000_SetStyleStatus,
	GPanel00000_GetStyleStatus,
	GPanel00000_SetParent,
	GPanel00000_GetParent,
	GPanel00000_SetFocusInformation,
	GPanel00000_GetFocusInformation,
	GPanel00000_Create,
	GPanel00000_Delete,
	GPanel00000_ImportProperty,
	GPanel00000_ExportProperty,
	GPanel00000_Paint,
	GPanel00000_OnDraw,
	GPanel00000_OnNcDraw,
	GPanel00000_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00000_MouseMove,
	GPanel00000_OnMouseMove,
	GPanel00000_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00000_LButtonPress,
	GPanel00000_OnLButtonPress,
	GPanel00000_OnNcLButtonPress,
	GPanel00000_LButtonRelease,
	GPanel00000_OnLButtonRelease,
	GPanel00000_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00000_RButtonPress,
	GPanel00000_OnRButtonPress,
	GPanel00000_OnNcRButtonPress,
	GPanel00000_RButtonRelease,
	GPanel00000_OnRButtonRelease,
	GPanel00000_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00000_KeyPress,
	GPanel00000_KeyRelease,
	GPanel00000_SetFocus,
	GPanel00000_KillFocus,
	GPanel00000_Timer,
	GPanel00000_User,
	GPanel00000_Char,
	GPanel00000_Close,
	GPanel00000_DeleteChild,
	GPanel00000_SetMemorySpace,
	GPanel00000_GetMemorySpace,
	GPanel00000_SetDrawForceStatus,
	GPanel00000_GetDrawForceStatus,
	GPanel00000_SetRedrawStatus,
	GPanel00000_GetRedrawStatus,
	GPanel00000_ClearDrawStatus,
	GPanel00000_AddDirtyRect,
	GPanel00000_SetPrevTimerObject,
	GPanel00000_GetPrevTimerObject,
	GPanel00000_SetNextTimerObject,
	GPanel00000_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00000_AddDirtyRectLayer,
	GPanel00000_SetDrawForceStatusLayer,
	GPanel00000_GetDrawForceStatusLayer,
	GPanel00000_SetRedrawStatusLayer,
	GPanel00000_GetRedrawStatusLayer,
	GPanel00000_SetLayerID,
	GPanel00000_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00000_HoldImageData,
	GPanel00000_GetImageData,
	GPanel00000_CleanImageData,
	GPanel00000_Active,
	GPanel00000_OnActive,
	GPanel00000_SetActiveStatus,
	GPanel00000_GetActiveStatus,

	GPanel00000_OnCreate,
	GPanel00000_PreDelete,
	GPanel00000_PreKeyPress,
	GPanel00000_PreKeyRelease,
	GPanel00000_OnUser,
	GPanel00000_PrePress,
	GPanel00000_PreRelease,
	GPanel00000_PrePaint,
	GPanel00000_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00000_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00000_OnUpdateDB,
	GPanel00000_IsMousePointInBounds,

	GPanel00000_SetBackGroundDesign,
	GPanel00000_GetBackGroundDesign,
	GPanel00000_CreateChildren,
	GPanel00000_AddChild,
	GPanel00000_DeleteAllChildren,
	GPanel00000_GetChild,
	GPanel00000_GetChildList,
	GPanel00000_DrawChildren,
	GPanel00000_DrawBackGround,
	GPanel00000_SetActiveChild,
	GPanel00000_GetActiveChild,
	GPanel00000_EndModal,
	GPanel00000_AddBlinkControl,
	GPanel00000_RemoveBlinkControl,
	GPanel00000_AddScrollControl,
	GPanel00000_RemoveScrollControl,
	GPanel00000_SetPictureData,
	GPanel00000_GetPictureData,
	GPanel00000_GetPositionChild,
	GPanel00000_SetNoResponseBaseArea,
	GPanel00000_GetNoResponseBaseArea,
	GPanel00000_SetReleaseType,
	GPanel00000_GetReleaseType,
	GPanel00000_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00000_VMT *GWGetGPanel00000VMT( void )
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
 *	<Explanation>	:	GPanel00000オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00000* GWNewGPanel00000( void )
{
	unsigned char ucType,ucPlane;
	GPanel00000 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00000*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00000));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00000) );
	GWInitGPanel00000( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00000* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00000オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00000( GPanel00000* pSelf )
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
GClassMP( GPanel00000 )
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
GBaseWindow* GPanel00000_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00000*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00000 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00000_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00000_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild,(GBaseWindow*)pSelf );
		((GPanel00000*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期処理*/
	Initialize_GPanel00000(pSelf);

	return TRUE;
}


long GPanel00000_GBasicControl00102OnDraw(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBasicControl00102OnDraw)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBasicControl00102OnDraw)

	/*ｸﾞﾗﾌ描画*/
	GraphBasicCtrlOnDraw(pSelf, usMessage, lLParam, lUParam);

	return TRUE;
}

long GPanel00000_GBtnBackOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnBackOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnBackOnRelease)

	/*終了*/
	GESetEvent(GECreateEventMessage(GM_QUIT, NULL,  0, 0 ) , FALSE);

	return TRUE;
}

long GPanel00000_GBtnCapturOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCapturOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCapturOnRelease)

	/*ｷｬﾌﾟﾁｬﾎﾞﾀﾝ押下	*/
	CaptureBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnChannelOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnChannelOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnChannelOnRelease)

	/*ﾁｬﾈﾙ表示ﾎﾞﾀﾝ押下	*/
	/*遷移先画面ﾁｪｯｸ*/
	long	lScrNo = chgScreenNo(GPanel00005_ScrNo);
	if (GPanel00005_ScrNo == lScrNo || !getInitializeConfigData()) {
		GESetEvent( GECreateEventMessage( GM_SHOWPANEL, NULL,  GPanel00005_ScrNo, 0 ) , FALSE );
	}
	return TRUE;
}

long GPanel00000_GBtnCommentOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCommentOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCommentOnRelease)

	/*IOｺﾒﾝﾄﾎﾞﾀﾝ押下	*/

	return TRUE;
}

long GPanel00000_GBtnCurHLOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHLOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHLOnRelease)

	/*ｶｰｿﾙ左移動ﾎﾞﾀﾝ押下	*/
	CurHLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnCurHPageLOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHPageLOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHPageLOnRelease)

	/*ｶｰｿﾙ左ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下	*/
	CurHPageLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnCurHPageROnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHPageROnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHPageROnRelease)

	/*ｶｰｿﾙ右ﾍﾟｰｼﾞ移動ﾎﾞﾀﾝ押下	*/
	CurHPageRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnCurHROnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHROnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnCurHROnRelease)

	/*ｶｰｿﾙ右移動ﾎﾞﾀﾝ押下	*/
	CurHRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnDispOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnDispOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnDispOnRelease)

	/*接点表示方法ﾎﾞﾀﾝ押下*/
	DispBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnDownOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnDownOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnDownOnRelease)

	/*接点表示ﾀﾞｳﾝﾎﾞﾀﾝ押下	*/
	DownBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnExecOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnExecOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnExecOnRelease)

	/*実行ﾎﾞﾀﾝ押下	*/
	ExecBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnFarOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnFarOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnFarOnRelease)

	/*縮小ﾎﾞﾀﾝ押下*/
	FarBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnGraphOnDraw(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnGraphOnDraw)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnGraphOnDraw)
	return TRUE;
}

long GPanel00000_GBtnGraphOnUser(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnGraphOnUser)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnGraphOnUser)
	return TRUE;
}

long GPanel00000_GBtnHLOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHLOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHLOnRelease)

	/*時間左移動ﾎﾞﾀﾝ押下*/
	HLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnHPageLOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHPageLOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHPageLOnRelease)

	/*時間ﾍﾟｰｼﾞ左移動ﾎﾞﾀﾝ押下*/
	HPageLBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnHPageROnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHPageROnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHPageROnRelease)

	/*時間ﾍﾟｰｼﾞ右移動ﾎﾞﾀﾝ押下*/
	HPageRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnHROnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHROnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnHROnRelease)

	/*時間右移動ﾎﾞﾀﾝ押下*/
	HRBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnInitOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnInitOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnInitOnRelease)

	/*倍率初期値ﾎﾞﾀﾝ押下	*/
	InitBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnReadOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnReadOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnReadOnRelease)

	/*読出ﾎﾞﾀﾝ押下	*/
	ReadBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnSaveOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnSaveOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnSaveOnRelease)

	/*CSV保存ﾎﾞﾀﾝ押下	*/
	SaveCSVBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnSetOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnSetOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnSetOnRelease)

	/*設定ボタン押下	*/
	GESetEvent( GECreateEventMessage( GM_SHOWPANEL, NULL,  1, 0 ) , FALSE );

	return TRUE;
}

long GPanel00000_GBtnStopOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnStopOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnStopOnRelease)

	/*停止ﾎﾞﾀﾝ押下	*/
	StopBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnTriggerOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnTriggerOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnTriggerOnRelease)

	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下	*/
	TriggerBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnUpOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnUpOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnUpOnRelease)

	/*接点表示ｱｯﾌﾟﾎﾞﾀﾝ押下	*/
	UpBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GBtnZoomOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnZoomOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GBtnZoomOnRelease)

	/*拡大ﾎﾞﾀﾝ押下*/
	ZoomBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00000_GButton00103OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GButton00103OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GButton00103OnRelease)

	/*IOｺﾒﾝﾄ設定ﾎﾞﾀﾝ押下*/

	return TRUE;
}

long GPanel00000_GTxtItem10_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem10_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem10_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem10_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem10_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem10_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem11_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem11_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem11_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem11_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem11_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem11_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem12_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem12_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem12_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem12_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem12_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem12_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem1_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem1_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem1_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem1_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem1_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem1_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem2_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem2_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem2_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem2_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem2_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem2_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem3_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem3_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem3_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem3_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem3_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem3_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem4_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem4_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem4_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem4_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem4_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem4_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem5_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem5_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem5_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem5_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem5_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem5_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem6_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem6_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem6_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem6_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem6_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem6_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem7_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem7_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem7_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem7_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem7_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem7_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem8_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem8_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem8_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem8_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem8_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem8_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem9_1OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem9_1OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem9_1OnRelease)
	return TRUE;
}

long GPanel00000_GTxtItem9_2OnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem9_2OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtItem9_2OnRelease)
	return TRUE;
}

long GPanel00000_GTxtTimeOnRelease(GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtTimeOnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_GTxtTimeOnRelease)

	/*ｶｰｿﾙ位置時間表示押下*/
	TxtTimeOnRelease(pSelf);

	return TRUE;
}


void GPanel00000_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnCreate)

	/*OnCretaeﾊﾝﾄﾞﾗ	*/
	OnCreateProc(pSelf);

	return;
}

void GPanel00000_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ	*/
	PreDeleteProc(pSelf);

	return;
}

void GPanel00000_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnUser)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnUser)
	return;
}

void GPanel00000_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00000_OnTimer)

	/*OnTimerﾊﾝﾄﾞﾗ	*/
	OnTimerProc(pSelf, usTimerID);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

static	void	Initialize_GPanel00000(void *pSelf)
{
	WORD			i, j;
	char			szBuffer[DATATRACE_MAX_BUFF] = {0};
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GButton			*pBtn		= NULL;
	GTextBox		*pText		= NULL;
	GStaticText		*pStatic	= NULL;
	GRect			rectR		= {0};
	GSPoly			*pPoly		= NULL;
	GSLine			*pLine		= NULL;
	GBasicControl	*pBasic		= NULL;
	void			*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00000_ScrNo);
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
	for (i = 0; i < CONFIGREAD_CTRL_MAX; i++) {
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelConfigReadCtrlIDTbl[i]);
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ保存*/
		setConfigReadCtrl(pCtrl, i);
	}
	/*ﾃﾞｰﾀﾄﾚｰｽ状態表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelStaticTextCtrl);
	/*ﾃﾞｰﾀﾄﾚｰｽ状態表示ｽﾀﾃｨｯｸﾃｷｽﾄｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	setCtrlStatic(pStatic);

	/*ｱﾄﾞﾚｽ情報表示用ｺﾝﾄﾛｰﾙ設定*/
	for (i = 0; i < getGraphMaxCount(); i++) {
		if (i >= getBitGraphCount()) {
			for (j = 0; j < CTRL_IDX_MAX; j++) {
				setBitAddrInfoCtrl(i, j, NULL);
			}
			continue;
		}
		/*変数種別*/
		pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_KIND]);
		setBitAddrInfoCtrl(i, CTRL_IDX_KIND, (void*)pText);
		/*ｱﾄﾞﾚｽ*/
		pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_ADDR]);
		setBitAddrInfoCtrl(i, CTRL_IDX_ADDR, (void*)pText);
		/*ｶｰｿﾙ位置値*/
		pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelAddrCtrlIDTbl[i][CTRL_IDX_VALUE]);
		setBitAddrInfoCtrl(i, CTRL_IDX_VALUE, (void*)pStatic);
		/*他*/
		setBitAddrInfoCtrl(i, CTRL_IDX_COLOR_1, NULL);
		setBitAddrInfoCtrl(i, CTRL_IDX_COLOR_2, NULL);
	}
	/*ｻﾝﾌﾟﾘﾝｸﾞ時間・単位表示用ｺﾝﾄﾛｰﾙ設定	*/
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
		DrawBitDataTrace((DATATRACE_DRAW_KIND | DATATRACE_DRAW_ADDR));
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
			pStatic = (GStaticText*)getSampInfoCtrl(SAMP_IDX_UNIT);
			if (NULL != pStatic) {
				GStaticText_SetStringID(pStatic, gwPanelSampUnitStringID[getSamplingKind()]);
			}
		}
		/*接点⇔ﾁｬﾈﾙ画面遷移制御*/
		if (0 >= getChannelAddrCount()) {
			/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
			pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnChannel);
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
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間、ｶｰｿﾙ位置値表示を非表示*/
		SetConfigReadVisCtrl(FALSE);
		/*ｱﾄﾞﾚｽ表示を非表示*/
		SetConfigReadItemVisCtrl(FALSE);
	}
	/*読出済みﾁｪｯｸ	*/
	if (0 < getBitDataCount()) {
//		/*ｸﾞﾗﾌ表示初期化	*/
//		setDrawDefaultSetting();
		/*ｸﾞﾗﾌ描画			*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動	*/
		MoveCursor();
	}
	/*保存しているPLCﾓｰﾄﾞを初期化*/
	setCurrentCPUState(0xFFFF);
#if		(GUISTATE_USE != 0)
	/*現在状態に基づいた表示に変更*/
	SetCtrlStatus(wNowState);
#endif/*(GUISTATE_USE != 0)*/
}

static	void	Terminate_GPanel00000(void *pSelf)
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
	for (i = 0; i < CONFIGREAD_CTRL_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ初期化	*/
		setConfigReadCtrl(NULL, i);
	}
	/*ｸﾞﾛｰﾊﾞﾙの制御ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < CONFIGREAD_VISCTRL_MAX; i++) {
		/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ初期化	*/
		setConfigReadVisCtrl(NULL, i);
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
		/*ﾒｯｾｰｼﾞ表示*/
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動	*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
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

static	void	InitBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 倍率初期値ﾎﾞﾀﾝ押下		***/
	/******************************/
	if (getGraphXPoint() != getDefaultGraphXPoint()) {
		/*ﾃﾞﾌｫﾙﾄ点数設定	*/
		setDefaultGraphXPoint();
		/*ｸﾞﾗﾌ描画			*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	ZoomBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 拡大ﾎﾞﾀﾝ押下			***/
	/******************************/
	if (!IsMaxZoomXScale()) {
		/*ｸﾞﾗﾌ拡大			*/
		ZoomGraphXScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	FarBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 縮小ﾎﾞﾀﾝ押下			***/
	/******************************/
	if (!IsMaxFarXScale()) {
		/*ｸﾞﾗﾌ縮小			*/
		FarGraphXScale();
		/*ｸﾞﾗﾌ描画			*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
	PanelDrawBitDataTraceGraph(pSelf, hDraw);
	setChangeGraphDraw(FALSE);
}

static	void	DispBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 接点表示方法ﾎﾞﾀﾝ押下	***/
	/******************************/
	/*現在の表示方法取得	*/
	WORD	wFmt = getBitAddrValFmt();
	/*取得した表示方法を反転*/
	if (wFmt)	{wFmt = 0;	}
	else 		{wFmt = 1;	}
	/*反転した値を設定		*/
	setBitAddrValFmt(wFmt);
	/*ｸﾞﾗﾌ描画			*/
	DrawBitDataTrace(DATATRACE_DRAW_ALL);
	/*再描画	*/
	GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*ｶｰｿﾙ移動			*/
		MoveCursor();
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
	/*** 接点表示ｱｯﾌﾟﾎﾞﾀﾝ押下	***/
	/******************************/
	if (!IsMinGraphDataTop()) {
		/*表示接点ﾃﾞｸﾘﾒﾝﾄ	*/
		DecGraphDataTop();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*再描画登録*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
		/*再描画ﾌﾗｸﾞON	*/
		setChangeGraphDraw(TRUE);
	}
}

static	void	DownBtnOnRelease(void *pSelf)
{
	/******************************/
	/*** 接点表示ﾀﾞｳﾝﾎﾞﾀﾝ押下	***/
	/******************************/
	if (!IsMaxGraphDataTop()) {
		/*表示接点ﾃﾞｸﾘﾒﾝﾄ	*/
		IncGraphDataTop();
		/*ｸﾞﾗﾌ表示更新		*/
		DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
	/*数値入力情報設定*/
	short	sRet = RET_CANCEL;
	WORD	wPos = 0;
	/*数値入力画面表示*/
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
			DrawBitDataTrace(DATATRACE_DRAW_ALL);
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
static	void	ReadDataTrace(void *pSelf)
{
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
//		/*ｸﾞﾗﾌ描画			*/
//		DrawBitDataTrace(DATATRACE_DRAW_ALL);
		/*再描画	*/
		GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);
	}
#if		(GUISTATE_USE != 0)
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		IndicateMessageByID(pSelf, MB_OK, getErrStringID((WORD)nRet));
		/*ｵﾌﾗｲﾝｲﾍﾞﾝﾄ送信	*/
		GESetEvent(CreateStateEventMsg(ID_MAIN_EVENT_OFFLINE, ID_DTCTRL, NULL, 0, 0) , FALSE);
	}
#endif/*(GUISTATE_USE != 0)*/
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
			ReadDataTrace(pSelf);
			/*ｶｰｿﾙ位置値再描画*/
			DrawBitDataTrace(DATATRACE_DRAW_ALL);
			/*ｶｰｿﾙ移動*/
			MoveCursor();
			/*読出し実行ﾌﾗｸﾞOFF*/
			setExecReadFlg(FALSE);
			/*現在状態に基づいた表示に変更*/
			SetCtrlStatus(wStatus);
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
								DrawBitDataTrace(DATATRACE_DRAW_ALL);
								/*ｶｰｿﾙ移動*/
								MoveCursor();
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


static	void	PanelDrawBitDataTraceGraph(void *pSelf, HGDRAW hDraw)
{
	WORD			i;
	GRect			rectR = {0},
					rectSave = {0};
	GStaticText		*pStatic	= NULL;
	GBasicControl	*pBasic = NULL;
	short			sLen = 0;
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
	/*描画開始*/
	GDBeginDraw(hDraw);
	/*ｸﾞﾗﾌ背景塗潰し矩形描画*/
	GDSetPenColor(hDraw, getGraphBackColor());		/*ペン色を設定		*/
	GDSetBackColor(hDraw, getGraphBackColor());		/*背景色を設定		*/
	GDDrawRect(hDraw, &rectR);						/*矩形描画			*/
	/*読出済みﾁｪｯｸ	*/
	if (0 < getBitDataCount()) {
		/*ｸﾞﾗﾌ描画実施*/
		for (i = 0; i < getBitGraphCount(); i++) {
			/*描画ﾁｪｯｸ*/
			if ((getGraphDataTop() + i) >= getBitAddrCount()) {
				break;
			}
			/*線ﾊﾟﾀｰﾝ（実線）設定*/
			GDSetPenDash(hDraw, 0);
			/*線太さ（1）設定*/
			GDSetPenSize(hDraw, 1, 1);
			/*ﾍﾟﾝ色をｸﾞﾗﾌ色に設定*/
			GDSetPenColor(hDraw, getGraphColor());
			/*ｸﾞﾗﾌ描画*/
			PanelDrawBitGraph(hDraw, i);
		}
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間設定*/
		DrawSamplingTime();
		/*ｻﾝﾌﾟﾘﾝｸﾞ時間単位表示	*/
		pStatic = (GStaticText*)getSampInfoCtrl(SAMP_IDX_UNIT);
		if (NULL != pStatic) {
			GStaticText_SetStringID(pStatic, gwPanelSampUnitStringID[getSamplingKind()]);
		}
	}
	/*描画終了*/
	GDEndDraw(hDraw);
	/*描画領域戻す*/
	setGraphCtrlRect(rectSave);
}

static	void	PanelDrawBitGraph(HGDRAW hDraw, WORD wIndex)
{
	WORD		wIdx = 0,
				i;
	float		fXLen = 0.0, fYLen = 0.0;
	float		fXPoint = 0.0, fYPoint = 0.0;
	float		fXNext = 0.0, fYNext = 0.0;
	BYTE		*pbData = NULL;
	/*指定されている接点ﾃﾞｰﾀのｲﾝﾃﾞｯｸｽ取得*/
	wIdx = getGraphDataTop() + wIndex;
	/*ﾃﾞｰﾀﾊﾞｯﾌｧ取得*/
	pbData = getBitTraceData(wIdx);
	if (NULL != pbData) {
		/*表示点数より、ｸﾞﾗﾌﾎﾟｲﾝﾄ間の大きさを取得*/
		fXLen =  (float)(getGraphCtrlXLen()) / (float)(getGraphXPoint() - 1);
		/*ON・OFF表示間の大きさを取得*/
		fYLen = (float)((float)(getGraphCtrlYLen()) / (float)(getBitGraphCount()))
					- (float)(getGraphTBMargin() * 2);
		/*ｸﾞﾗﾌ描画開始座標(OFF位置)取得*/
		fXPoint = (float)getGraphCtrlXmin();	/*X軸開始位置はｺﾝﾄﾛｰﾙのX座標*/
		fYPoint = (float)getGraphCtrlYmin()
					+ (float)((float)((float)getGraphCtrlYLen() / (float)getBitGraphCount()) * (float)(wIndex + 1))
					- (float)getGraphTBMargin();
		/*最初がONの場合、開始位置をずらす*/
		if (BIT_ON == pbData[getGraphPointTop()]) {
			fYPoint -= fYLen;
		}
		/*座標を初期位置に移動*/
		GDMoveTo(hDraw, (short)fXPoint, (short)fYPoint);
		/*ｸﾞﾗﾌ描画開始*/
		for (i = 1; i < getGraphXPoint(); i++) {
			/*終了ﾁｪｯｸ*/
			if (getBitDataCount() <= (getGraphPointTop() + i)) {
				break;
			}
			/*次の移動X座標取得*/
			fXPoint += fXLen;
			/*範囲内ﾁｪｯｸ*/
			if (fXPoint > (float)getGraphCtrlXmax()) {
				fXPoint = (float)getGraphCtrlXmax();
			}
			/*次の値までの線を描画*/
			GDLineTo(hDraw, (short)fXPoint, (short)fYPoint);
			/*描画終了ﾁｪｯｸ*/
			if (fXPoint >= (float)getGraphCtrlXmax()) {
				break;
			}
			/*前回と今回の値ﾁｪｯｸ*/
			if ((pbData[getGraphPointTop() + i - 1]) != (pbData[getGraphPointTop() + i])) {
				/*X座標は同じ*/
				/*立上り、立下りﾁｪｯｸ*/
				if (BIT_ON == pbData[getGraphPointTop() + i]) {
					/*立上り*/
					fYPoint -= fYLen;
				}
				else {
					/*立下り*/
					fYPoint += fYLen;
				}
				/*立上りor立上り描画*/
				GDLineTo(hDraw, (short)fXPoint, (short)fYPoint);
			}
		}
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

#ifdef __cplusplus
};
#endif
