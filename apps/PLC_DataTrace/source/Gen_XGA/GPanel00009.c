#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00009.h"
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
static	void	Initialize_GPanel00009(void *pSelf);
static	void	Terminate_GPanel00009(void *pSelf);

static	void	SetInitData(void *pSelf);
static	void	SetData(void *pSelf);
static	void	IndicateSWBoxFile(void *pSelf);
static	void	IndicateSWBoxGroup(void *pSelf);
static	void	IndicateSWBoxHost(void *pSelf);
static	void	IndicateSWBoxType(void *pSelf);

static	void	IndicateSWBoxMode(void *pSelf);
static	void	IndicateSWBoxDev(void *pSelf, WORD wIndex);
static	void	IndicateSWBoxComment(void *pSelf, WORD wIndex);
static	void	IndicateSWBoxVal(void *pSelf, WORD wIndex);
static	void	IndicateSWBoxList(void *pSelf, WORD wIndex);


#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00009.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwPanelSWBoxItemID[DEVMON_SWBOX_ITEM_MAX] =
{
	IDX_GPANEL00009_GTEXTBOX00010,		/*ﾌｧｲﾙ名称*/
	IDX_GPANEL00009_GTEXTBOX00011,		/*ｸﾞﾙｰﾌﾟ名称*/
	IDX_GPANEL00009_GTEXTBOX00012,		/*ﾎｽﾄ名称*/
	IDX_GPANEL00009_GTEXTBOX00013		/*ﾓｰﾄﾞ*/
};

static WORD	gwPanelSWBoxTypeID[DEVMON_SWBOX_TYPE_MAX] =
{
	IDX_GPANEL00009_GTEXTBOX00096,		/*表示ﾀｲﾌﾟ*/
	IDX_GPANEL00009_GTEXTBOX00097,		/*現在ﾍﾟｰｼﾞ*/
	IDX_GPANEL00009_GTEXTBOX00098,		/*全ﾍﾟｰｼﾞ数*/
};

static	SWBOX_DATA_ID_TABLE		gwPanelSWBoxDataID[] =
{
	{
		IDX_GPANEL00009_GTEXTBOX00017,
		IDX_GPANEL00009_GTEXTBOX00018,
		IDX_GPANEL00009_GTEXTBOX00019,
		{
			IDX_GPANEL00009_GTEXTBOX00026,
			IDX_GPANEL00009_GTEXTBOX00027,
			IDX_GPANEL00009_GTEXTBOX00028,
			IDX_GPANEL00009_GTEXTBOX00029,
			IDX_GPANEL00009_GTEXTBOX00034,
			IDX_GPANEL00009_GTEXTBOX00035,
			IDX_GPANEL00009_GTEXTBOX00036,
			IDX_GPANEL00009_GTEXTBOX00037,
			IDX_GPANEL00009_GTEXTBOX00042,
			IDX_GPANEL00009_GTEXTBOX00043,
			IDX_GPANEL00009_GTEXTBOX00044,
			IDX_GPANEL00009_GTEXTBOX00045,
			IDX_GPANEL00009_GTEXTBOX00050,
			IDX_GPANEL00009_GTEXTBOX00051,
			IDX_GPANEL00009_GTEXTBOX00052,
			IDX_GPANEL00009_GTEXTBOX00053,
		},
		{
			IDX_GPANEL00009_GTEXTBOX00030,
			IDX_GPANEL00009_GTEXTBOX00031,
			IDX_GPANEL00009_GTEXTBOX00032,
			IDX_GPANEL00009_GTEXTBOX00033,
			IDX_GPANEL00009_GTEXTBOX00038,
			IDX_GPANEL00009_GTEXTBOX00039,
			IDX_GPANEL00009_GTEXTBOX00040,
			IDX_GPANEL00009_GTEXTBOX00041,
			IDX_GPANEL00009_GTEXTBOX00046,
			IDX_GPANEL00009_GTEXTBOX00047,
			IDX_GPANEL00009_GTEXTBOX00048,
			IDX_GPANEL00009_GTEXTBOX00049,
			IDX_GPANEL00009_GTEXTBOX00054,
			IDX_GPANEL00009_GTEXTBOX00055,
			IDX_GPANEL00009_GTEXTBOX00056,
			IDX_GPANEL00009_GTEXTBOX00057,
		},
	},
	{
		IDX_GPANEL00009_GTEXTBOX00023,
		IDX_GPANEL00009_GTEXTBOX00024,
		IDX_GPANEL00009_GTEXTBOX00025,
		{
			IDX_GPANEL00009_GTEXTBOX00058,
			IDX_GPANEL00009_GTEXTBOX00059,
			IDX_GPANEL00009_GTEXTBOX00060,
			IDX_GPANEL00009_GTEXTBOX00061,
			IDX_GPANEL00009_GTEXTBOX00066,
			IDX_GPANEL00009_GTEXTBOX00067,
			IDX_GPANEL00009_GTEXTBOX00068,
			IDX_GPANEL00009_GTEXTBOX00069,
			IDX_GPANEL00009_GTEXTBOX00074,
			IDX_GPANEL00009_GTEXTBOX00075,
			IDX_GPANEL00009_GTEXTBOX00076,
			IDX_GPANEL00009_GTEXTBOX00077,
			IDX_GPANEL00009_GTEXTBOX00082,
			IDX_GPANEL00009_GTEXTBOX00083,
			IDX_GPANEL00009_GTEXTBOX00084,
			IDX_GPANEL00009_GTEXTBOX00085,
		},
		{
			IDX_GPANEL00009_GTEXTBOX00062,
			IDX_GPANEL00009_GTEXTBOX00063,
			IDX_GPANEL00009_GTEXTBOX00064,
			IDX_GPANEL00009_GTEXTBOX00065,
			IDX_GPANEL00009_GTEXTBOX00070,
			IDX_GPANEL00009_GTEXTBOX00071,
			IDX_GPANEL00009_GTEXTBOX00072,
			IDX_GPANEL00009_GTEXTBOX00073,
			IDX_GPANEL00009_GTEXTBOX00078,
			IDX_GPANEL00009_GTEXTBOX00079,
			IDX_GPANEL00009_GTEXTBOX00080,
			IDX_GPANEL00009_GTEXTBOX00081,
			IDX_GPANEL00009_GTEXTBOX00086,
			IDX_GPANEL00009_GTEXTBOX00087,
			IDX_GPANEL00009_GTEXTBOX00088,
			IDX_GPANEL00009_GTEXTBOX00089,
		},
	},
};

static	ULONG	gulSWBoxItemReadNum[] = {16, 20, 8, 4};
static	ULONG	gulSWBoxTypeReadNum[] = {14, 1, 1};
static	ULONG	gulSWBoxDataReadNum[] = {8, 1, 22, 8, 22, 1};

/**************************************************************************/
/***	定数															***/
/**************************************************************************/
const	WORD	gcnstwSWBoxColorW = 15;		/*色指定：白*/
const	WORD	gcnstwSWBoxColorY = 14;		/*色指定：黄*/

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00009_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GPanel00009_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00009_MessageProcedure,
	GPanel00009_CallBackMessageProcedure,
	GPanel00009_GetType,
	GPanel00009_GetID,
	GPanel00009_GetXPosition,
	GPanel00009_GetYPosition,
	GPanel00009_GetPosition,
	GPanel00009_GetWidth,
	GPanel00009_GetHeight,
	GPanel00009_GetSize,
	GPanel00009_SetBounds,
	GPanel00009_GetBounds,
	GPanel00009_CalcClientRect,
	GPanel00009_GetClientRect,
	GPanel00009_ClientToScreen,
	GPanel00009_GetStyle,
	GPanel00009_SetVisibleStatus,
	GPanel00009_GetVisibleStatus,
	GPanel00009_SetEnableStatus,
	GPanel00009_GetEnableStatus,
	GPanel00009_SetConsumableStatus,
	GPanel00009_GetConsumableStatus,
	GPanel00009_SetCaptionStatus,
	GPanel00009_GetCaptionStatus,
	GPanel00009_SetFocusStatus,
	GPanel00009_GetFocusStatus,
	GPanel00009_SetStyleStatus,
	GPanel00009_GetStyleStatus,
	GPanel00009_SetParent,
	GPanel00009_GetParent,
	GPanel00009_SetFocusInformation,
	GPanel00009_GetFocusInformation,
	GPanel00009_Create,
	GPanel00009_Delete,
	GPanel00009_ImportProperty,
	GPanel00009_ExportProperty,
	GPanel00009_Paint,
	GPanel00009_OnDraw,
	GPanel00009_OnNcDraw,
	GPanel00009_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00009_MouseMove,
	GPanel00009_OnMouseMove,
	GPanel00009_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00009_LButtonPress,
	GPanel00009_OnLButtonPress,
	GPanel00009_OnNcLButtonPress,
	GPanel00009_LButtonRelease,
	GPanel00009_OnLButtonRelease,
	GPanel00009_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00009_RButtonPress,
	GPanel00009_OnRButtonPress,
	GPanel00009_OnNcRButtonPress,
	GPanel00009_RButtonRelease,
	GPanel00009_OnRButtonRelease,
	GPanel00009_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00009_KeyPress,
	GPanel00009_KeyRelease,
	GPanel00009_SetFocus,
	GPanel00009_KillFocus,
	GPanel00009_Timer,
	GPanel00009_User,
	GPanel00009_Char,
	GPanel00009_Close,
	GPanel00009_DeleteChild,
	GPanel00009_SetMemorySpace,
	GPanel00009_GetMemorySpace,
	GPanel00009_SetDrawForceStatus,
	GPanel00009_GetDrawForceStatus,
	GPanel00009_SetRedrawStatus,
	GPanel00009_GetRedrawStatus,
	GPanel00009_ClearDrawStatus,
	GPanel00009_AddDirtyRect,
	GPanel00009_SetPrevTimerObject,
	GPanel00009_GetPrevTimerObject,
	GPanel00009_SetNextTimerObject,
	GPanel00009_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00009_AddDirtyRectLayer,
	GPanel00009_SetDrawForceStatusLayer,
	GPanel00009_GetDrawForceStatusLayer,
	GPanel00009_SetRedrawStatusLayer,
	GPanel00009_GetRedrawStatusLayer,
	GPanel00009_SetLayerID,
	GPanel00009_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00009_HoldImageData,
	GPanel00009_GetImageData,
	GPanel00009_CleanImageData,
	GPanel00009_Active,
	GPanel00009_OnActive,
	GPanel00009_SetActiveStatus,
	GPanel00009_GetActiveStatus,

	GPanel00009_OnCreate,
	GPanel00009_PreDelete,
	GPanel00009_PreKeyPress,
	GPanel00009_PreKeyRelease,
	GPanel00009_OnUser,
	GPanel00009_PrePress,
	GPanel00009_PreRelease,
	GPanel00009_PrePaint,
	GPanel00009_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00009_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00009_OnUpdateDB,
	GPanel00009_IsMousePointInBounds,

	GPanel00009_SetBackGroundDesign,
	GPanel00009_GetBackGroundDesign,
	GPanel00009_CreateChildren,
	GPanel00009_AddChild,
	GPanel00009_DeleteAllChildren,
	GPanel00009_GetChild,
	GPanel00009_GetChildList,
	GPanel00009_DrawChildren,
	GPanel00009_DrawBackGround,
	GPanel00009_SetActiveChild,
	GPanel00009_GetActiveChild,
	GPanel00009_EndModal,
	GPanel00009_AddBlinkControl,
	GPanel00009_RemoveBlinkControl,
	GPanel00009_AddScrollControl,
	GPanel00009_RemoveScrollControl,
	GPanel00009_SetPictureData,
	GPanel00009_GetPictureData,
	GPanel00009_GetPositionChild,
	GPanel00009_SetNoResponseBaseArea,
	GPanel00009_GetNoResponseBaseArea,
	GPanel00009_SetReleaseType,
	GPanel00009_GetReleaseType,
	GPanel00009_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00009_VMT *GWGetGPanel00009VMT( void )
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
 *	<Explanation>	:	GPanel00009オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00009* GWNewGPanel00009( void )
{
	unsigned char ucType,ucPlane;
	GPanel00009 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00009*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00009));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00009) );
	GWInitGPanel00009( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00009* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00009オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00009( GPanel00009* pSelf )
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
GClassMP( GPanel00009 )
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
GBaseWindow* GPanel00009_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00009*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00009 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00009_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00009_VMT,pSelf )->AddChild( pSelf, pChild );
		((GPanel00009*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GPanel00009(pSelf);

	return TRUE;
}


long GPanel00009_GButton00000OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00000OnRelease)

	/*登録ﾓﾆﾀﾎﾞﾀﾝ押下*/
	RegistMonBtnOnRelease(pSelf, GPanel00009_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00009_ScrNo);
	/*後始末*/
	Terminate_GPanel00009(pSelf);

	return TRUE;
}

long GPanel00009_GButton00001OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00001OnRelease)

	/*連続ﾓﾆﾀﾎﾞﾀﾝ押下*/
	ContMonBtnOnRelease(pSelf, GPanel00009_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00009_ScrNo);
	/*後始末*/
	Terminate_GPanel00009(pSelf);

	return TRUE;
}

long GPanel00009_GButton00002OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00002OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00002OnRelease)

	/*故障情報ﾎﾞﾀﾝ押下*/
	ErrorInfoBtnOnRelease(pSelf, GPanel00009_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00009_ScrNo);
	/*後始末*/
	Terminate_GPanel00009(pSelf);

	return TRUE;
}

long GPanel00009_GButton00004OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00004OnRelease)

	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下*/
	EndDevMonBtnOnRelease(pSelf, GPanel00009_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00009_ScrNo);
	/*後始末*/
	Terminate_GPanel00009(pSelf);

	return TRUE;
}

long GPanel00009_GButton00005OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00005OnRelease)

	/*ﾓﾆﾀ切替ﾎﾞﾀﾝ押下*/
	SBXChangeMonitorTypeOnRelease(pSelf);
	/*表示更新*/
	IndicateSWBoxType(pSelf);

	return TRUE;
}

long GPanel00009_GButton00006OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00006OnRelease)

	/*ﾌｧｲﾙ名称欄押下*/
	SBXFileListOnRelease(pSelf, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GButton00007OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00007OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, 0, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GButton00008OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00008OnRelease)

	/*ｸﾞﾙｰﾌﾟ名称欄押下*/
	SBXGroupListOnRelease(pSelf, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GButton00009OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00009OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, 0, GPanel00009_ScrNo);

	return TRUE;
}

long GPanel00009_GButton00090OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00090OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00090OnRelease)

	/*値変更ﾎﾞﾀﾝ（左）押下*/
	SBXChangeValueOnRelease(pSelf, 0, GPanel00009_ScrNo);

	return TRUE;
}

long GPanel00009_GButton00091OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00091OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00091OnRelease)

	/*値変更ﾎﾞﾀﾝ（右）押下*/
	SBXChangeValueOnRelease(pSelf, 1, GPanel00009_ScrNo);

	return TRUE;
}

long GPanel00009_GButton00092OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00092OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00092OnRelease)

	/*ｸﾞﾙｰﾌﾟｺﾒﾝﾄﾎﾞﾀﾝ押下*/
	SBXGroupCommentOnRelease(pSelf, GPanel00009_ScrNo);

	return TRUE;
}

long GPanel00009_GButton00093OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00093OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00093OnRelease)

	/*左ｽｸﾛｰﾙﾎﾞﾀﾝ（＜）押下*/
	SBXScrollLeftOnRelease(pSelf);
	/*表示更新*/
	IndicateSWBoxType(pSelf);

	return TRUE;
}

long GPanel00009_GButton00094OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00094OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GButton00094OnRelease)

	/*右ｽｸﾛｰﾙﾎﾞﾀﾝ（＞）押下*/
	SBXScrollRightOnRelease(pSelf);
	/*表示更新*/
	IndicateSWBoxType(pSelf);

	return TRUE;
}

long GPanel00009_GTextBox00010OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00010OnRelease)

	/*ﾌｧｲﾙ名称欄押下*/
	SBXFileListOnRelease(pSelf, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GTextBox00011OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00011OnRelease)

	/*ｸﾞﾙｰﾌﾟ名称欄押下*/
	SBXGroupListOnRelease(pSelf, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GTextBox00012OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00012OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00012OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, 0, GPanel00009_ScrNo);
	/*表示更新*/
	SetInitData(pSelf);

	return TRUE;
}

long GPanel00009_GTextBox00013OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00013OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, 0, GPanel00009_ScrNo);

	return TRUE;
}

long GPanel00009_GTextBox00026OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00026OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00026OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 0);

	return TRUE;
}

long GPanel00009_GTextBox00027OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00027OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00027OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 1);

	return TRUE;
}

long GPanel00009_GTextBox00028OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00028OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00028OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 2);

	return TRUE;
}

long GPanel00009_GTextBox00029OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00029OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00029OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 3);

}

long GPanel00009_GTextBox00034OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00034OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00034OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 4);

	return TRUE;
}

long GPanel00009_GTextBox00035OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00035OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00035OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 5);

	return TRUE;
}

long GPanel00009_GTextBox00036OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00036OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00036OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 6);

	return TRUE;
}

long GPanel00009_GTextBox00037OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00037OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00037OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 7);

	return TRUE;
}

long GPanel00009_GTextBox00042OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00042OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00042OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 8);

	return TRUE;
}

long GPanel00009_GTextBox00043OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00043OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00043OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 9);

	return TRUE;
}

long GPanel00009_GTextBox00044OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00044OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00044OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 10);

	return TRUE;
}

long GPanel00009_GTextBox00045OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00045OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00045OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 11);

	return TRUE;
}

long GPanel00009_GTextBox00050OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00050OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00050OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 12);

	return TRUE;
}

long GPanel00009_GTextBox00051OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00051OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00051OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 13);

	return TRUE;
}

long GPanel00009_GTextBox00052OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00052OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00052OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 14);

	return TRUE;
}

long GPanel00009_GTextBox00053OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00053OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00053OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 15);

	return TRUE;
}

long GPanel00009_GTextBox00058OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00058OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00058OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 16);

	return TRUE;
}

long GPanel00009_GTextBox00059OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00059OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00059OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 17);

	return TRUE;
}

long GPanel00009_GTextBox00060OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00060OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00060OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 18);

	return TRUE;
}

long GPanel00009_GTextBox00061OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00061OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00061OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 19);

	return TRUE;
}

long GPanel00009_GTextBox00066OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00066OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00066OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 20);

	return TRUE;
}

long GPanel00009_GTextBox00067OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00067OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00067OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 21);

	return TRUE;
}

long GPanel00009_GTextBox00068OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00068OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00068OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 22);

	return TRUE;
}

long GPanel00009_GTextBox00069OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00069OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00069OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 23);

	return TRUE;
}

long GPanel00009_GTextBox00074OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00074OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00074OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 24);

	return TRUE;
}

long GPanel00009_GTextBox00075OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00075OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00075OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 25);

	return TRUE;
}

long GPanel00009_GTextBox00076OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00076OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00076OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 26);

	return TRUE;
}

long GPanel00009_GTextBox00077OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00077OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00077OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 27);

	return TRUE;
}

long GPanel00009_GTextBox00082OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00082OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00082OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 28);

	return TRUE;
}

long GPanel00009_GTextBox00083OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00083OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00083OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 29);

	return TRUE;
}

long GPanel00009_GTextBox00084OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00084OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00084OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 30);

	return TRUE;
}

long GPanel00009_GTextBox00085OnRelease(GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00085OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_GTextBox00085OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽ-状態変更欄押下ﾊﾝﾄﾞﾗ*/
	SBXChangeStateOnRelease(pSelf, 31);

	return TRUE;
}


void GPanel00009_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_OnCreate)

	/*OnCreateﾊﾝﾄﾞﾗ*/
	OnCreateDevMonProc(pSelf, GPanel00009_ScrNo);

	return;
}

void GPanel00009_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00009_ScrNo);

	return;
}

void GPanel00009_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00009_OnTimer)

	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00009_ScrNo);
	/*OnTimerﾊﾝﾄﾞﾗ*/
	OnTimerDevMonProc(pSelf, usTimerID);
	/*表示更新*/
	SetInitData(pSelf);
	SetData(pSelf);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00009_ScrNo);
	/*再描画	*/
	GPanel_AddRefreshRect(pSelf, NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GPanel00009(void *pSelf)
{
	WORD		i, j;
	void		*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00009_ScrNo);
	/*ﾓﾆﾀ数保存*/
	saveSWBoxMonCnt();
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < DEVMON_SWBOX_ITEM_MAX; i++) {
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxItemID[i]);
		setSWBoxItemPtr(pCtrl, i);
	}
	for (i = 0; i < DEVMON_SWBOX_TYPE_MAX; i++) {
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxTypeID[i]);
		setSWBoxTypePtr(pCtrl, i);
	}
	for (i = 0; i < DMON_SBOX_X; i++) {
		/*CH*/
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxDataID[i].wCH);
		setSWBoxCHPtr(pCtrl, i);
		/*値*/
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxDataID[i].wVal);
		setSWBoxValPtr(pCtrl, i);
		/*ｺﾒﾝﾄ*/
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxDataID[i].wComm);
		setSWBoxCommPtr(pCtrl, i);
		/*ｱﾄﾞﾚｽ*/
		for (j = 0; j < MAX_WATCHMON; j++) {
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxDataID[i].wState[j]);
			setSWBoxListAddrPtr(pCtrl, i, j);
		}
		/*ｺﾒﾝﾄ*/
		for (j = 0; j < MAX_WATCHMON; j++) {
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelSWBoxDataID[i].wData[j]);
			setSWBoxListCommPtr(pCtrl, i, j);
		}
	}
	/*初期化処理*/
	InitializePanel(pSelf);
}

static	void	Terminate_GPanel00009(void *pSelf)
{
	WORD		i, j;
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < DEVMON_SWBOX_ITEM_MAX; i++) {
		setSWBoxItemPtr(NULL, i);
	}
	for (i = 0; i < DEVMON_SWBOX_TYPE_MAX; i++) {
		setSWBoxTypePtr(NULL, i);
	}
	for (i = 0; i < DMON_SBOX_X; i++) {
		/*CH*/
		setSWBoxCHPtr(NULL, i);
		/*値*/
		setSWBoxValPtr(NULL, i);
		/*ｺﾒﾝﾄ*/
		setSWBoxCommPtr(NULL, i);
		/*状態*/
		for (j = 0; j < MAX_WATCHMON; j++) {
			setSWBoxListAddrPtr(NULL, i, j);
		}
		/*ﾃﾞｰﾀ*/
		for (j = 0; j < MAX_WATCHMON; j++) {
			setSWBoxListCommPtr(NULL, i, j);
		}
	}
}

static	void	SetInitData(void *pSelf)
{
	IndicateSWBoxFile(pSelf);
	IndicateSWBoxGroup(pSelf);
	IndicateSWBoxHost(pSelf);
	IndicateSWBoxType(pSelf);
}

static	void	SetData(void *pSelf)
{
	IndicateSWBoxMode(pSelf);
	for (WORD i = 0; i < getSWBoxMonCnt(); i++) {
		IndicateSWBoxDev(pSelf, i);
		IndicateSWBoxVal(pSelf, i);
		IndicateSWBoxComment(pSelf, i);
		IndicateSWBoxList(pSelf, i);
	}
}

static	void	IndicateSWBoxFile(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxItemPtr(DEVMON_SWBOX_ITEM_FILE);
	if (NULL != pCtrl) {
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*共有ﾒﾓﾘより設定値取得*/
		VLA_EvntRead(
						SMEM_OM_SYS,
						AD_SBXSBTFILE,
						gulSWBoxItemReadNum[DEVMON_SWBOX_ITEM_FILE],
						(short*)szWork
						);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateSWBoxGroup(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxItemPtr(DEVMON_SWBOX_ITEM_GROUP);
	if (NULL != pCtrl) {
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*共有ﾒﾓﾘより設定値取得*/
		VLA_EvntRead(
						SMEM_OM_SYS,
						AD_SBXGROUP,
						gulSWBoxItemReadNum[DEVMON_SWBOX_ITEM_GROUP],
						(short*)szWork
						);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateSWBoxHost(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxItemPtr(DEVMON_SWBOX_ITEM_HOST);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmSwitchBox;
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXHOST,
							gulSWBoxItemReadNum[DEVMON_SWBOX_ITEM_HOST],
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

static	void	IndicateSWBoxType(void *pSelf)
{
	PUF_DMON_INFO 	pDmInf = NULL;
	void			*pCtrl = NULL;
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmSwitchBox;
	/*ﾀｲﾌﾟ名表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxTypePtr(DEVMON_SWBOX_TYPE_NAME);
	if (NULL != pCtrl) {
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXDISPTYPE,
							gulSWBoxTypeReadNum[DEVMON_SWBOX_TYPE_NAME],
							(short*)szTextBuf
							);
		}
		/*ﾃﾞｰﾀ表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*ﾍﾟｰｼﾞ数表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxTypePtr(DEVMON_SWBOX_TYPE_PAGE);
	if (NULL != pCtrl) {
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		WORD			wVal = 0;
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXPAGENOW,
							gulSWBoxTypeReadNum[DEVMON_SWBOX_TYPE_PAGE],
							(short*)&wVal
							);
			sprintf(szWork, "%X", wVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*ﾃﾞｰﾀ表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
	/*全ﾍﾟｰｼﾞ数表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxTypePtr(DEVMON_SWBOX_TYPE_ALL);
	if (NULL != pCtrl) {
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		WORD			wVal = 0;
		/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXPAGEALL,
							gulSWBoxTypeReadNum[DEVMON_SWBOX_TYPE_ALL],
							(short*)&wVal
							);
			sprintf(szWork, "%X", wVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*ﾃﾞｰﾀ表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateSWBoxMode(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxItemPtr(DEVMON_SWBOX_ITEM_MODE);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmSwitchBox;
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXMODE,
							gulSWBoxItemReadNum[DEVMON_SWBOX_ITEM_MODE],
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

static	void	IndicateSWBoxDev(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxCHPtr(wIndex);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmSwitchBox;
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXCHADR1 + (OFF_SBXCH * wIndex),
							gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_DEV],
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

static	void	IndicateSWBoxComment(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxCommPtr(wIndex);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmSwitchBox;
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXCHCMNT1 + (OFF_SBXCH * wIndex),
							gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_COMM],
							(short*)szTextBuf
							);
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	IndicateSWBoxVal(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getSWBoxValPtr(wIndex);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		WORD			wVal = 0;
		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmSwitchBox;
		/*ﾎｽﾄ選択済みなら表示する*/
		if (pDmInf->nFlg) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							AD_SBXCHMON1 + (OFF_SBXCH * wIndex),
							gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_VAL],
							(short*)&wVal
							);
			sprintf(szWork, "%X", wVal);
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

static	void	IndicateSWBoxList(void *pSelf, WORD wIndex)
{
	void			*pCtrl = NULL;
	WORD			i;
	ULONG			ulAddrStart = 0,
					ulCommStart = 0,
					ulColorStart = 0;
	PUF_DMON_INFO 	pDmInf = NULL;
	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmSwitchBox;
	/*読み込み開始位置取得*/
	if (0 == wIndex) {
		ulAddrStart		= AD_SBXLSTADR1;
		ulCommStart		= AD_SBXLSTCMNT1;
		ulColorStart	= AD_SBXLSTCOL1;
	}
	else {
		ulAddrStart		= AD_SBXLSTADR2;
		ulCommStart		= AD_SBXLSTCMNT2;
		ulColorStart	= AD_SBXLSTCOL2;
	}
	/*ｱﾄﾞﾚｽ表示*/
	for(i = 0; i < SWBOX_ITEM_LINE_NUM_MAX; i++) {
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getSWBoxListAddrPtr(wIndex, i);
		if (NULL != pCtrl) {
			WORD			wVal = gcnstwSWBoxColorW;	/*背景色：初期値=白*/
			GColor			gcNColor = (GColor)gcnstwSWBoxColorW;
			GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
			char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
			/*ﾎｽﾄ選択済みなら表示する*/
			if (pDmInf->nFlg) {
				/*共有ﾒﾓﾘより設定値取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								ulAddrStart + (OFF_SBXADR * i),
								gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_LIST_ADDR],
								(short*)szWork
								);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				/*共有ﾒﾓﾘより指定背景色取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								ulColorStart + (OFF_SBXCOL * i),
								gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_LIST_COLOR],
								(short*)&wVal
								);
			}
			/*設定値表示*/
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
			/*指定背景色設定*/
			gcNColor = (GColor)wVal;
			GTextBox_SetNormalColor((GTextBox*)pCtrl, gcNColor);
			GTextBox_SetFocusColor((GTextBox*)pCtrl, gcNColor);
		}
	}
	/*ｺﾒﾝﾄ表示*/
	for(i = 0; i < SWBOX_ITEM_LINE_NUM_MAX; i++) {
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getSWBoxListCommPtr(wIndex, i);
		if (NULL != pCtrl) {
			GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
			/*ﾎｽﾄ選択済みなら表示する*/
			if (pDmInf->nFlg) {
				/*共有ﾒﾓﾘより設定値取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								ulCommStart + (OFF_SBXCMNT * i),
								gulSWBoxDataReadNum[DEVMON_SWBOX_DATA_LIST_COMM],
								(short*)szTextBuf
								);
			}
			/*設定値表示*/
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
	}
}

#ifdef __cplusplus
};
#endif
