#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00010.h"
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

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"

#include "CommonDataTrace.h"
#include "DevMonCommon.h"

/**************************************************************************/
/***	関数宣言													***/
/**************************************************************************/
extern UF_DMON_CONF	*pDmonConf;			/* デバイスモニタ管理情報[NJｼﾘｰｽﾞ対応:adachi] */
static	void	Initialize_GWindow00010(void *pSelf);

static	void	InputHEXOnRelease(void *pSelf);
static	void	BitChangeOnRelease(void *pSelf, WORD wIndex);
static	void	KindChangeBtnOnRelease(void *pSelf, WORD wIndex);
static	void	WriteBtnOnRelease(void *pSelf);

static	void	SetChangeData(void *pSelf);
static	void	IndicateHost(void *pSelf);
static	void	IndicateMode(void *pSelf);
static	void	IndicateDev(void *pSelf);
static	void	IndicateAddr(void *pSelf);
static	void	IndicateHexValue(void *pSelf);
static	void	IndicateBitValue(void *pSelf);
static	void	IndicateModeChangeBtn(void *pSelf);
static	void	SetValInputCtrlStatus(void *pSelf);
static	void	SetBitInputCtrlStatus(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00010.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowTxtHost			= IDX_GWINDOW00010_GTEXTBOX00050;
static	WORD	gwWindowTxtMode			= IDX_GWINDOW00010_GTEXTBOX00051;
static	WORD	gwWindowTxtDev			= IDX_GWINDOW00010_GTEXTBOX00052;
static	WORD	gwWindowTxtAddr			= IDX_GWINDOW00010_GTEXTBOX00053;
static	WORD	gwWindowTxtInputValue	= IDX_GWINDOW00010_GTEXTBOX00054;

static	WORD	gwWindowBtnBitValue[] =
{
	IDX_GWINDOW00010_GBUTTON00015,	IDX_GWINDOW00010_GBUTTON00014,	IDX_GWINDOW00010_GBUTTON00013,	IDX_GWINDOW00010_GBUTTON00012,
	IDX_GWINDOW00010_GBUTTON00011,	IDX_GWINDOW00010_GBUTTON00010,	IDX_GWINDOW00010_GBUTTON00009,	IDX_GWINDOW00010_GBUTTON00008,
	IDX_GWINDOW00010_GBUTTON00007,	IDX_GWINDOW00010_GBUTTON00006,	IDX_GWINDOW00010_GBUTTON00005,	IDX_GWINDOW00010_GBUTTON00004,
	IDX_GWINDOW00010_GBUTTON00003,	IDX_GWINDOW00010_GBUTTON00002,	IDX_GWINDOW00010_GBUTTON00001,	IDX_GWINDOW00010_GBUTTON00000,
};

static	WORD	gwWindowChangeBtnValue[] =
{
	IDX_GWINDOW00010_GBUTTON00016,		/*ﾜｰﾄﾞ変更ﾎﾞﾀﾝ*/
	IDX_GWINDOW00010_GBUTTON00017,		/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ*/
	IDX_GWINDOW00010_GBUTTON00018,		/*強制SETﾎﾞﾀﾝ*/
	IDX_GWINDOW00010_GBUTTON00019,		/*強制RESETﾎﾞﾀﾝ*/
	IDX_GWINDOW00010_GBUTTON00020,		/*強制解除ﾎﾞﾀﾝ*/
};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00010_VMT, pSelf)

/**************************************************************************/
/***	定数															***/
/**************************************************************************/
const	WORD	gcnstBitNum4OneCH = 16;		/*1CH分のBIT数*/

//{{FUNCTION_TABLE_TABLE
static const GWindow00010_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00010_MessageProcedure,
	GWindow00010_CallBackMessageProcedure,
	GWindow00010_GetType,
	GWindow00010_GetID,
	GWindow00010_GetXPosition,
	GWindow00010_GetYPosition,
	GWindow00010_GetPosition,
	GWindow00010_GetWidth,
	GWindow00010_GetHeight,
	GWindow00010_GetSize,
	GWindow00010_SetBounds,
	GWindow00010_GetBounds,
	GWindow00010_CalcClientRect,
	GWindow00010_GetClientRect,
	GWindow00010_ClientToScreen,
	GWindow00010_GetStyle,
	GWindow00010_SetVisibleStatus,
	GWindow00010_GetVisibleStatus,
	GWindow00010_SetEnableStatus,
	GWindow00010_GetEnableStatus,
	GWindow00010_SetConsumableStatus,
	GWindow00010_GetConsumableStatus,
	GWindow00010_SetCaptionStatus,
	GWindow00010_GetCaptionStatus,
	GWindow00010_SetFocusStatus,
	GWindow00010_GetFocusStatus,
	GWindow00010_SetStyleStatus,
	GWindow00010_GetStyleStatus,
	GWindow00010_SetParent,
	GWindow00010_GetParent,
	GWindow00010_SetFocusInformation,
	GWindow00010_GetFocusInformation,
	GWindow00010_Create,
	GWindow00010_Delete,
	GWindow00010_ImportProperty,
	GWindow00010_ExportProperty,
	GWindow00010_Paint,
	GWindow00010_OnDraw,
	GWindow00010_OnNcDraw,
	GWindow00010_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00010_MouseMove,
	GWindow00010_OnMouseMove,
	GWindow00010_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00010_LButtonPress,
	GWindow00010_OnLButtonPress,
	GWindow00010_OnNcLButtonPress,
	GWindow00010_LButtonRelease,
	GWindow00010_OnLButtonRelease,
	GWindow00010_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00010_RButtonPress,
	GWindow00010_OnRButtonPress,
	GWindow00010_OnNcRButtonPress,
	GWindow00010_RButtonRelease,
	GWindow00010_OnRButtonRelease,
	GWindow00010_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00010_KeyPress,
	GWindow00010_KeyRelease,
	GWindow00010_SetFocus,
	GWindow00010_KillFocus,
	GWindow00010_Timer,
	GWindow00010_User,
	GWindow00010_Char,
	GWindow00010_Close,
	GWindow00010_DeleteChild,
	GWindow00010_SetMemorySpace,
	GWindow00010_GetMemorySpace,
	GWindow00010_SetDrawForceStatus,
	GWindow00010_GetDrawForceStatus,
	GWindow00010_SetRedrawStatus,
	GWindow00010_GetRedrawStatus,
	GWindow00010_ClearDrawStatus,
	GWindow00010_AddDirtyRect,
	GWindow00010_SetPrevTimerObject,
	GWindow00010_GetPrevTimerObject,
	GWindow00010_SetNextTimerObject,
	GWindow00010_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00010_AddDirtyRectLayer,
	GWindow00010_SetDrawForceStatusLayer,
	GWindow00010_GetDrawForceStatusLayer,
	GWindow00010_SetRedrawStatusLayer,
	GWindow00010_GetRedrawStatusLayer,
	GWindow00010_SetLayerID,
	GWindow00010_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00010_HoldImageData,
	GWindow00010_GetImageData,
	GWindow00010_CleanImageData,
	GWindow00010_Active,
	GWindow00010_OnActive,
	GWindow00010_SetActiveStatus,
	GWindow00010_GetActiveStatus,

	GWindow00010_OnCreate,
	GWindow00010_PreDelete,
	GWindow00010_PreKeyPress,
	GWindow00010_PreKeyRelease,
	GWindow00010_OnUser,
	GWindow00010_PrePress,
	GWindow00010_PreRelease,
	GWindow00010_PrePaint,
	GWindow00010_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00010_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00010_OnUpdateDB,
	GWindow00010_IsMousePointInBounds,

	GWindow00010_SetBackGroundDesign,
	GWindow00010_GetBackGroundDesign,
	GWindow00010_CreateChildren,
	GWindow00010_AddChild,
	GWindow00010_DeleteAllChildren,
	GWindow00010_GetChild,
	GWindow00010_GetChildList,
	GWindow00010_DrawChildren,
	GWindow00010_DrawBackGround,
	GWindow00010_SetActiveChild,
	GWindow00010_GetActiveChild,
	GWindow00010_EndModal,
	GWindow00010_AddBlinkControl,
	GWindow00010_RemoveBlinkControl,
	GWindow00010_AddScrollControl,
	GWindow00010_RemoveScrollControl,
	GWindow00010_SetPictureData,
	GWindow00010_GetPictureData,
	GWindow00010_GetPositionChild,
	GWindow00010_SetNoResponseBaseArea,
	GWindow00010_GetNoResponseBaseArea,
	GWindow00010_SetReleaseType,
	GWindow00010_GetReleaseType,
	GWindow00010_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00010_VMT *GWGetGWindow00010VMT( void )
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
 *	<Explanation>	:	GWindow00010オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00010* GWNewGWindow00010( void )
{
	unsigned char ucType,ucPlane;
	GWindow00010 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00010*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00010));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00010) );
	GWInitGWindow00010( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00010* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00010オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00010( GWindow00010* pSelf )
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
GClassMP( GWindow00010 )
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
GBaseWindow* GWindow00010_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00010*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00010 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00010_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00010_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00010*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00010(pSelf);

	return TRUE;
}


long GWindow00010_GButton00000OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00000OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 15ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 15);

	return TRUE;
}

long GWindow00010_GButton00001OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00001OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 14ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 14);

	return TRUE;
}

long GWindow00010_GButton00002OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00002OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00002OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 13ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 13);

	return TRUE;
}

long GWindow00010_GButton00003OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00003OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00003OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 12ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 12);

	return TRUE;
}

long GWindow00010_GButton00004OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00004OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 11ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 11);

	return TRUE;
}

long GWindow00010_GButton00005OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00005OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 10ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 10);

	return TRUE;
}

long GWindow00010_GButton00006OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00006OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 9ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 9);

	return TRUE;
}

long GWindow00010_GButton00007OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00007OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 8ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 8);

	return TRUE;
}

long GWindow00010_GButton00008OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00008OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 7ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 7);

	return TRUE;
}

long GWindow00010_GButton00009OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00009OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 6ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 6);

	return TRUE;
}

long GWindow00010_GButton00010OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00010OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 5ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 5);

	return TRUE;
}

long GWindow00010_GButton00011OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00011OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 4ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 4);

	return TRUE;
}

long GWindow00010_GButton00012OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00012OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00012OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 3ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 3);

	return TRUE;
}

long GWindow00010_GButton00013OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00013OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 2ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 2);

	return TRUE;
}

long GWindow00010_GButton00014OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00014OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00014OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 1ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 1);

	return TRUE;
}

long GWindow00010_GButton00015OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00015OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00015OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下 → 0ﾋﾞｯﾄ*/
	BitChangeOnRelease(pSelf, 0);

	return TRUE;
}

long GWindow00010_GButton00016OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00016OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00016OnRelease)

	/*ﾜｰﾄﾞ変更ﾎﾞﾀﾝ押下*/
	KindChangeBtnOnRelease(pSelf, 0);

	return TRUE;
}

long GWindow00010_GButton00017OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00017OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00017OnRelease)

	/*ﾋﾞｯﾄ変更ﾎﾞﾀﾝ押下*/
	KindChangeBtnOnRelease(pSelf, 1);

	return TRUE;
}

long GWindow00010_GButton00018OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00018OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00018OnRelease)

	/*強制SETﾎﾞﾀﾝ押下*/
	KindChangeBtnOnRelease(pSelf, 2);

	return TRUE;
}

long GWindow00010_GButton00019OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00019OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00019OnRelease)

	/*強制RESETﾎﾞﾀﾝ押下*/
	KindChangeBtnOnRelease(pSelf, 3);

	return TRUE;
}

long GWindow00010_GButton00020OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00020OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00020OnRelease)

	/*強制解除ﾎﾞﾀﾝ押下*/
	KindChangeBtnOnRelease(pSelf, 4);

	return TRUE;
}

long GWindow00010_GButton00021OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00021OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00021OnRelease)

	/*書き込みﾎﾞﾀﾝ押下*/
	WriteBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00010_GButton00022OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00022OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00022OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00010_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00010_GButton00023OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00023OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00023OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00010_GButton00024OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00024OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GButton00024OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00010_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00010_GTextBox00054OnRelease(GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GTextBox00054OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_GTextBox00054OnRelease)

	/*設定値入力欄押下*/
	InputHEXOnRelease(pSelf);

	return TRUE;
}

void GWindow00010_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_OnCreate)
	
	/* NJｼﾘｰｽﾞ対応 START[2011.04.22 adachi] */
	GButton*	pBtnSet = NULL;
	GButton*	pBtnReset = NULL;
	GButton*	pBtnCancel = NULL;
	PUF_DMON_INFO 	pDmInf;		/* ﾓﾆﾀ情報ﾎﾟｲﾝﾀ */
	
	/* ﾎｽﾄ情報の取得 */
	pDmInf = pDmonConf->uf_wk;
	/* ﾎｽﾄがNJの場合、MONITORﾎﾞﾀﾝを禁止（非表示＆不許可）する。 */	
	if ( pDmInf->nPlcType == OMPLC_NJ1 ){
		pBtnSet = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowChangeBtnValue[2]);			/*強制SETﾎﾞﾀﾝ*/
		pBtnReset = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowChangeBtnValue[3]);		/*強制RESETﾎﾞﾀﾝ*/
		pBtnCancel = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowChangeBtnValue[4]);		/*強制解除ﾎﾞﾀﾝ*/
		
		if( (NULL != pBtnSet) && (NULL != pBtnReset) && (NULL != pBtnCancel) ){
			/* ボタン制御不可に設定 */
			GButton_SetEnableStatus(pBtnSet, FALSE);
			GButton_SetEnableStatus(pBtnReset, FALSE);
			GButton_SetEnableStatus(pBtnCancel, FALSE);
		}
	}
	/* NJｼﾘｰｽﾞ対応 END[2011.04.22 adachi] */

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00010_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00010_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00010(void *pSelf)
{
	/*各ﾃﾞｰﾀ表示*/
	SetChangeData(pSelf);
}

static	void	InputHEXOnRelease(void *pSelf)
{
	/****************************/
	/*	設定値入力				*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtInputValue);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*現在値取得*/
	WORD	wVal = 0;
	/*設定値取得*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wVal);
	/*数値入力(HEX)画面表示*/
	short	sRet = RET_CANCEL;
	sRet = TenkeyHEX(
						INPUTTYPE_WORD,					/*ﾀｲﾌﾟ設定*/
						(float)wVal,					/*現在値設定*/
						(float)DEVMON_WORD_VALUE_MAX,	/*最大値設定*/
						(float)DEVMON_WORD_VALUE_MIN	/*最小値設定*/
						);
	if (RET_OK == sRet) {
		/*設定値取得*/
		WORD	wVal = (WORD)getNumInputVal();
		/*設定値保存*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wVal);
		/*設定値表示*/
		IndicateHexValue(pSelf);
	}
}

static	void	BitChangeOnRelease(void *pSelf, WORD wIndex)
{
	DMONFUNCOnEvent((unsigned long)(DMN_DCHG0 + wIndex));
	/*各ﾃﾞｰﾀ表示更新*/
	SetChangeData(pSelf);
}

static	void	KindChangeBtnOnRelease(void *pSelf, WORD wIndex)
{
	if (0 != DMONFUNCOnEvent((unsigned long)(DMN_DCHGWM1 + wIndex))) {
		/*各ﾃﾞｰﾀ表示更新*/
		SetChangeData(pSelf);
		/*ﾓｰﾄﾞ保存*/
		WORD	wVal = wIndex;
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGMFLG, 1, (short*)&wVal);
		/*表示更新*/
		IndicateModeChangeBtn(pSelf);
	}
}

static	void	WriteBtnOnRelease(void *pSelf)
{
	short		nrc = 0;
	/*書込実行*/
	nrc = DMONFUNCOnEvent((unsigned long)DMN_DCHGWRT);
	nrc = DMONFUNCOffEvent((unsigned long)DMN_DCHGWRT);
	/*処理成功/失敗ﾁｪｯｸ*/
	if (0 != nrc) {
		/*成功なら画面を閉じる*/
		GWGetVmt(GWindow00010_VMT, pSelf)->EndModal(pSelf, RET_OK);
	}
}


static	void	SetChangeData(void *pSelf)
{
	IndicateHost(pSelf);
	IndicateMode(pSelf);
	IndicateDev(pSelf);
	IndicateAddr(pSelf);
	IndicateHexValue(pSelf);
	IndicateBitValue(pSelf);
	IndicateModeChangeBtn(pSelf);
}

static	void	IndicateHost(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtHost);
	if (NULL != pText) {
		/*設定値取得*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGHOST, 8, (short *)szWork );
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	IndicateMode(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtMode);
	if (NULL != pText) {
		/*設定値取得*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGMODE, 4, (short *)szWork );
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	IndicateDev(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtDev);
	if (NULL != pText) {
		/*設定値取得*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGTYPE, 2, (short *)szWork );
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	IndicateAddr(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtAddr);
	if (NULL != pText) {
		WORD	wVal = 0;
		/*設定値取得*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGADR, 1, (short *)&wVal);
		sprintf(szWork, "%d", wVal);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	IndicateHexValue(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtInputValue);
	if (NULL != pText) {
		WORD	wVal = 0;
		/*設定値取得*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wVal);
		/*ﾋﾞｯﾄ位置文字列編集*/
		sprintf(szWork, "%X", wVal);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	IndicateBitValue(void *pSelf)
{
	WORD		i = 0;
	GButton		*pBtn = NULL;
	BYTE		bVal[32] = {0};
	WORD		wStrID = 0;
	/*設定値取得*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGBITDAT, gcnstBitNum4OneCH, (short *)bVal);
	/*表示*/
	for (i = 0; i < gcnstBitNum4OneCH; i++) {
		/*設定値から表示文字列のﾘｿｰｽID取得*/
		WORD	wStrID = ConvFlgStr2StrID(bVal[i * 2]);
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowBtnBitValue[i]);
		if (NULL != pBtn) {
			/*ﾃﾞｰﾀ表示*/
			GButton_SetStringID(pBtn, wStrID);
		}
	}
}

static	void	IndicateModeChangeBtn(void *pSelf)
{
	GButton		*pBtn = NULL;
	/*ﾓｰﾄﾞ取得*/
	WORD	wMode = 0;
	VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGMFLG, 1, (short*)&wMode);
	/*ﾓｰﾄﾞにより各ﾎﾞﾀﾝの色設定*/
	for (WORD i = 0; i < (sizeof(gwWindowChangeBtnValue)/sizeof(WORD)); i++) {
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowChangeBtnValue[i]);
		if (NULL != pBtn) {
			BOOL	bState = FALSE;
			if (wMode == i) {
				bState = TRUE;
			}
			else {
				bState = FALSE;
			}
			/*表示*/
			GButton_SetStatus((GButton*)pBtn, bState);
		}
	}
	SetValInputCtrlStatus(pSelf);
	SetBitInputCtrlStatus(pSelf);
}

static	void	SetValInputCtrlStatus(void *pSelf)
{
	/*値入力欄制御ﾌﾗｸﾞ読込*/
	WORD	wFlg = 0;
	VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGWFLG, 1, (short *)&wFlg);
	/*状態設定*/
	BOOL	bState = (0 != wFlg) ? TRUE : FALSE;
	/*値入力欄制御*/
	GTextBox		*pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowTxtInputValue);
	if (NULL != pText) {
		GTextBox_SetEnableStatus(pText, bState);
	}
}

static	void	SetBitInputCtrlStatus(void *pSelf)
{
	/*BIT設定ﾎﾞﾀﾝ制御ﾌﾗｸﾞ読込*/
	WORD	wFlg = 0;
	VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGBFLG, 1, (short *)&wFlg);
	/*状態設定*/
	BOOL	bState = (0 != wFlg) ? TRUE : FALSE;
	/*各入力ﾎﾞﾀﾝ制御*/
	GButton		*pBtn = NULL;
	for (WORD i = 0; i < gcnstBitNum4OneCH; i++) {
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowBtnBitValue[i]);
		if (NULL != pBtn) {
			/*ﾃﾞｰﾀ表示*/
			GButton_SetEnableStatus(pBtn, bState);
		}
	}
}

#ifdef __cplusplus
};
#endif

