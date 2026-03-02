#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GPanel00001Frame00001Panel003.h"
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

#include "CommonDataTrace.h"

/**************************************************************************/
/***	別ﾓｼﾞｭｰﾙ関数													***/
/**************************************************************************/
/*VLAmsg.cpp*/
bool	VLA_isEipHost(int hostNo);


#ifdef __cplusplus
extern "C" {
#endif


#include "GPanel00001Frame00001Panel003.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwHostCtrlIDTable[][5] =
{			/*選択ﾎﾞﾀﾝ、										No.、											ﾎｽﾄ名称、											Net、											Node*/
/*No. 1*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00248, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00249, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00250, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00251, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00252},
/*No. 2*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00253, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00254, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00255, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00256, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00257},
/*No. 3*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00258, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00259, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00260, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00261, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00262},
/*No. 4*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00263, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00264, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00265, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00266, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00267},
/*No. 5*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00268, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00269, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00270, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00271, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00272},
/*No. 6*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00273, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00274, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00275, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00276, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00277},
/*No. 7*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00278, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00279, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00280, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00281, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00282},
/*No. 8*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00283, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00284, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00285, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00286, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00287},
/*No. 9*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00391, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00392, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00393, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00394, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00395},
/*No.10*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00396, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00397, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00398, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00399, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00400},
/*No.11*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00401, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00402, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00403, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00404, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00405},
/*No.12*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00406, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00407, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00408, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00409, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00410},
/*No.13*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00411, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00412, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00413, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00414, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00415},
/*No.14*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00416, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00417, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00418, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00419, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00410},
/*No.15*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00421, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00422, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00423, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00424, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00425},
/*No.16*/	{IDX_GPANEL00001FRAME00001PANEL003_GBUTTON00426, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00427, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00428, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00429, IDX_GPANEL00001FRAME00001PANEL003_GTEXTBOX00430},
};

/**************************************************************************/
/***	変数															***/
/**************************************************************************/
static	WORD	gwSelectedHostMarkerNo	= 0;

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
void Initialize_GPanel00001Frame00001Panel003(void *pSelf);
static void IndicateHostList(void *pSelf);
static void IndicateHostData(void *pSelf, WORD wIndex);
static void ClearHostData(void *pSelf, WORD wIndex);
static void SetSelectMarker(void *pSelf, WORD wIndex, BYTE bState);
static void SetSelectedHostList(void *pSelf, WORD wIndex);
static void UpBtnOnRelease(void *pSelf);
static void DownBtnOnRelease(void *pSelf);

static WORD	getSelectedHostMarker()				{return(gwSelectedHostMarkerNo);	};
static void	setSelectedHostMarker(WORD wVal)	{gwSelectedHostMarkerNo = wVal;		};

//{{FUNCTION_TABLE_TABLE
static const GPanel00001Frame00001Panel003_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001Frame00001Panel003_MessageProcedure,
	GPanel00001Frame00001Panel003_CallBackMessageProcedure,
	GPanel00001Frame00001Panel003_GetType,
	GPanel00001Frame00001Panel003_GetID,
	GPanel00001Frame00001Panel003_GetXPosition,
	GPanel00001Frame00001Panel003_GetYPosition,
	GPanel00001Frame00001Panel003_GetPosition,
	GPanel00001Frame00001Panel003_GetWidth,
	GPanel00001Frame00001Panel003_GetHeight,
	GPanel00001Frame00001Panel003_GetSize,
	GPanel00001Frame00001Panel003_SetBounds,
	GPanel00001Frame00001Panel003_GetBounds,
	GPanel00001Frame00001Panel003_CalcClientRect,
	GPanel00001Frame00001Panel003_GetClientRect,
	GPanel00001Frame00001Panel003_ClientToScreen,
	GPanel00001Frame00001Panel003_GetStyle,
	GPanel00001Frame00001Panel003_SetVisibleStatus,
	GPanel00001Frame00001Panel003_GetVisibleStatus,
	GPanel00001Frame00001Panel003_SetEnableStatus,
	GPanel00001Frame00001Panel003_GetEnableStatus,
	GPanel00001Frame00001Panel003_SetConsumableStatus,
	GPanel00001Frame00001Panel003_GetConsumableStatus,
	GPanel00001Frame00001Panel003_SetCaptionStatus,
	GPanel00001Frame00001Panel003_GetCaptionStatus,
	GPanel00001Frame00001Panel003_SetFocusStatus,
	GPanel00001Frame00001Panel003_GetFocusStatus,
	GPanel00001Frame00001Panel003_SetStyleStatus,
	GPanel00001Frame00001Panel003_GetStyleStatus,
	GPanel00001Frame00001Panel003_SetParent,
	GPanel00001Frame00001Panel003_GetParent,
	GPanel00001Frame00001Panel003_SetFocusInformation,
	GPanel00001Frame00001Panel003_GetFocusInformation,
	GPanel00001Frame00001Panel003_Create,
	GPanel00001Frame00001Panel003_Delete,
	GPanel00001Frame00001Panel003_ImportProperty,
	GPanel00001Frame00001Panel003_ExportProperty,
	GPanel00001Frame00001Panel003_Paint,
	GPanel00001Frame00001Panel003_OnDraw,
	GPanel00001Frame00001Panel003_OnNcDraw,
	GPanel00001Frame00001Panel003_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001Frame00001Panel003_MouseMove,
	GPanel00001Frame00001Panel003_OnMouseMove,
	GPanel00001Frame00001Panel003_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001Frame00001Panel003_LButtonPress,
	GPanel00001Frame00001Panel003_OnLButtonPress,
	GPanel00001Frame00001Panel003_OnNcLButtonPress,
	GPanel00001Frame00001Panel003_LButtonRelease,
	GPanel00001Frame00001Panel003_OnLButtonRelease,
	GPanel00001Frame00001Panel003_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001Frame00001Panel003_RButtonPress,
	GPanel00001Frame00001Panel003_OnRButtonPress,
	GPanel00001Frame00001Panel003_OnNcRButtonPress,
	GPanel00001Frame00001Panel003_RButtonRelease,
	GPanel00001Frame00001Panel003_OnRButtonRelease,
	GPanel00001Frame00001Panel003_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001Frame00001Panel003_KeyPress,
	GPanel00001Frame00001Panel003_KeyRelease,
	GPanel00001Frame00001Panel003_SetFocus,
	GPanel00001Frame00001Panel003_KillFocus,
	GPanel00001Frame00001Panel003_Timer,
	GPanel00001Frame00001Panel003_User,
	GPanel00001Frame00001Panel003_Char,
	GPanel00001Frame00001Panel003_Close,
	GPanel00001Frame00001Panel003_DeleteChild,
	GPanel00001Frame00001Panel003_SetMemorySpace,
	GPanel00001Frame00001Panel003_GetMemorySpace,
	GPanel00001Frame00001Panel003_SetDrawForceStatus,
	GPanel00001Frame00001Panel003_GetDrawForceStatus,
	GPanel00001Frame00001Panel003_SetRedrawStatus,
	GPanel00001Frame00001Panel003_GetRedrawStatus,
	GPanel00001Frame00001Panel003_ClearDrawStatus,
	GPanel00001Frame00001Panel003_AddDirtyRect,
	GPanel00001Frame00001Panel003_SetPrevTimerObject,
	GPanel00001Frame00001Panel003_GetPrevTimerObject,
	GPanel00001Frame00001Panel003_SetNextTimerObject,
	GPanel00001Frame00001Panel003_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001Frame00001Panel003_AddDirtyRectLayer,
	GPanel00001Frame00001Panel003_SetDrawForceStatusLayer,
	GPanel00001Frame00001Panel003_GetDrawForceStatusLayer,
	GPanel00001Frame00001Panel003_SetRedrawStatusLayer,
	GPanel00001Frame00001Panel003_GetRedrawStatusLayer,
	GPanel00001Frame00001Panel003_SetLayerID,
	GPanel00001Frame00001Panel003_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001Frame00001Panel003_HoldImageData,
	GPanel00001Frame00001Panel003_GetImageData,
	GPanel00001Frame00001Panel003_CleanImageData,
	GPanel00001Frame00001Panel003_Active,
	GPanel00001Frame00001Panel003_OnActive,
	GPanel00001Frame00001Panel003_SetActiveStatus,
	GPanel00001Frame00001Panel003_GetActiveStatus,

	GPanel00001Frame00001Panel003_OnCreate,
	GPanel00001Frame00001Panel003_PreDelete,
	GPanel00001Frame00001Panel003_PreKeyPress,
	GPanel00001Frame00001Panel003_PreKeyRelease,
	GPanel00001Frame00001Panel003_OnUser,
	GPanel00001Frame00001Panel003_PrePress,
	GPanel00001Frame00001Panel003_PreRelease,
	GPanel00001Frame00001Panel003_PrePaint,
	GPanel00001Frame00001Panel003_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001Frame00001Panel003_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001Frame00001Panel003_OnUpdateDB,
	GPanel00001Frame00001Panel003_IsMousePointInBounds,

	GPanel00001Frame00001Panel003_SetBackGroundDesign,
	GPanel00001Frame00001Panel003_GetBackGroundDesign,
	GPanel00001Frame00001Panel003_CreateChildren,
	GPanel00001Frame00001Panel003_AddChild,
	GPanel00001Frame00001Panel003_DeleteAllChildren,
	GPanel00001Frame00001Panel003_GetChild,
	GPanel00001Frame00001Panel003_GetChildList,
	GPanel00001Frame00001Panel003_DrawChildren,
	GPanel00001Frame00001Panel003_DrawBackGround,
	GPanel00001Frame00001Panel003_SetActiveChild,
	GPanel00001Frame00001Panel003_GetActiveChild,
	GPanel00001Frame00001Panel003_EndModal,
	GPanel00001Frame00001Panel003_AddBlinkControl,
	GPanel00001Frame00001Panel003_RemoveBlinkControl,
	GPanel00001Frame00001Panel003_AddScrollControl,
	GPanel00001Frame00001Panel003_RemoveScrollControl,
	GPanel00001Frame00001Panel003_SetPictureData,
	GPanel00001Frame00001Panel003_GetPictureData,
	GPanel00001Frame00001Panel003_GetPositionChild,
	GPanel00001Frame00001Panel003_SetNoResponseBaseArea,
	GPanel00001Frame00001Panel003_GetNoResponseBaseArea,
	GPanel00001Frame00001Panel003_SetReleaseType,
	GPanel00001Frame00001Panel003_GetReleaseType,
	GPanel00001Frame00001Panel003_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001Frame00001Panel003_VMT *GWGetGPanel00001Frame00001Panel003VMT( void )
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
 *	<Explanation>	:	GPanel00001Frame00001Panel003オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001Frame00001Panel003* GWNewGPanel00001Frame00001Panel003( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001Frame00001Panel003 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001Frame00001Panel003*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001Frame00001Panel003));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001Frame00001Panel003) );
	GWInitGPanel00001Frame00001Panel003( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel003* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00001Frame00001Panel003オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001Frame00001Panel003( GPanel00001Frame00001Panel003* pSelf )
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
GClassMP( GPanel00001Frame00001Panel003 )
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
GBaseWindow* GPanel00001Frame00001Panel003_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00001Frame00001Panel003*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel003 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00001Frame00001Panel003_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001Frame00001Panel003_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00001Frame00001Panel003*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期表示処理*/
	Initialize_GPanel00001Frame00001Panel003(pSelf);

	return TRUE;
}


long GPanel00001Frame00001Panel003_GButton00248OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00248OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00248OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.1）選択*/
	SetSelectedHostList(pSelf, 0);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00253OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00253OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00253OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.2）選択*/
	SetSelectedHostList(pSelf, 1);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00258OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00258OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00258OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.3）選択*/
	SetSelectedHostList(pSelf, 2);
	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00263OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00263OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00263OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.4）選択*/
	SetSelectedHostList(pSelf, 3);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00268OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00268OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00268OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.5）選択*/
	SetSelectedHostList(pSelf, 4);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00273OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00273OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00273OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.6）選択*/
	SetSelectedHostList(pSelf, 5);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00278OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00278OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00278OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.7）選択*/
	SetSelectedHostList(pSelf, 6);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00283OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00283OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00283OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.8）選択*/
	SetSelectedHostList(pSelf, 7);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00289OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00289OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00289OnRelease)

	UpBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00290OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00290OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00290OnRelease)

	DownBtnOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00391OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00391OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00391OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.9）選択*/
	SetSelectedHostList(pSelf, 8);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00396OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00396OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00396OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.10）選択*/
	SetSelectedHostList(pSelf, 9);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00401OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00401OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00401OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.11）選択*/
	SetSelectedHostList(pSelf, 10);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00406OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00406OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00406OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.12）選択*/
	SetSelectedHostList(pSelf, 11);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00411OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00411OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00411OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.13）選択*/
	SetSelectedHostList(pSelf, 12);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00416OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00416OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00416OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.14）選択*/
	SetSelectedHostList(pSelf, 13);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00421OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00421OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00421OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.15）選択*/
	SetSelectedHostList(pSelf, 14);

	return TRUE;
}

long GPanel00001Frame00001Panel003_GButton00426OnRelease(GPanel00001Frame00001Panel003 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00426OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel003_GButton00426OnRelease)

	/*ﾎｽﾄﾘｽﾄ（No.16）選択*/
	SetSelectedHostList(pSelf, 15);

	return TRUE;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

void Initialize_GPanel00001Frame00001Panel003(void *pSelf)
{
	/*登録ﾎｽﾄ表示*/
	WORD	wHostCnt = getHostCount();
	if (0 < wHostCnt) {
		/*選択番号保存*/
		WORD	wSel = getSelectedHostNo();
		/*1ﾍﾟｰｼﾞ目かﾁｪｯｸ*/
		if (wSel < getMaxHostCountOfPage()) {	/*1ﾍﾟｰｼﾞ目*/
			/*先頭は初期値*/
			setTopHostNo(0);
		}
		else {									/*2ﾍﾟｰｼﾞ目以降*/
			/*選択行が先頭にできるかﾁｪｯｸ*/
			if ((wSel + getMaxHostCountOfPage()) <= wHostCnt) {
				/*選択行を先頭に設定*/
				setTopHostNo(wSel);
				/*ﾏｰｶｲﾝﾃﾞｯｸｽ取得*/
				wSel = 0;
			}
			else {
				/*先頭に出来ない場合、先頭行を取得*/
				setTopHostNo((wHostCnt - getMaxHostCountOfPage()));
				/*ﾏｰｶｲﾝﾃﾞｯｸｽ取得*/
				wSel = wSel - getTopHostNo();
			}
		}
		/*ﾎｽﾄﾘｽﾄ表示*/
		IndicateHostList(pSelf);
		/*選択ﾏｰｶｰ表示*/
		SetSelectMarker(pSelf, wSel, BIT_ON);
	}
}

static void IndicateHostList(void *pSelf)
{
	WORD		i;
	/*登録ﾎｽﾄ表示*/
	if (0 < getHostCount()) {
		/*ﾎｽﾄﾘｽﾄ表示*/
		for (i = 0; i < getMaxHostCountOfPage(); i++) {
			if (getHostCount() < (getTopHostNo() + i + 1)) {
				/*表示領域ｸﾘｱ*/
				ClearHostData(pSelf, i);
			}
			else {
				/*各ﾎｽﾄ表示*/
				IndicateHostData(pSelf, i);
			}
		}
	}
}

static void IndicateHostData(void *pSelf, WORD wIndex)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;

char *pName;
WORD wTemp;

	/*指定ｲﾝﾃﾞｯｸｽﾁｪｯｸ*/
	if (getHostCount() < (getTopHostNo() + wIndex + 1)) {
		return;
	}
	/*Noｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NO]);
	if (NULL != pText) {
		sprintf(szWork, "%d", getHostID(getTopHostNo() + wIndex));
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		GTextBox_SetString(pText, szTextBuf);
	}
	/*ﾎｽﾄ名ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NAME]);
	if (NULL != pText) {
		GTextBox_SetString(pText, getHostName(getTopHostNo() + wIndex));
	}
	/*NETｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NET]);
	if (NULL != pText) {
		if (VLA_isEipHost(getHostID(getTopHostNo() + wIndex))) {
			/*EIP通信の場合、空白にする*/
			memset(szTextBuf, '\0', (sizeof(szTextBuf) / sizeof(szTextBuf[0])));
		}
		else {
			/*EIP通信以外*/
			sprintf(szWork, "%d", getHostNet(getTopHostNo() + wIndex));
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		GTextBox_SetString(pText, szTextBuf);
	}
	/*NODEｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NODE]);
	if (NULL != pText) {
		if (VLA_isEipHost(getHostID(getTopHostNo() + wIndex))) {
			/*EIP通信の場合、空白にする*/
			memset(szTextBuf, '\0', (sizeof(szTextBuf) / sizeof(szTextBuf[0])));
		}
		else {
			/*EIP通信以外*/
			sprintf(szWork, "%d", getHostNode(getTopHostNo() + wIndex));
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		GTextBox_SetString(pText, szTextBuf);
	}
}

static void ClearHostData(void *pSelf, WORD wIndex)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GTextBox		*pText = NULL;
	/*指定ｲﾝﾃﾞｯｸｽﾁｪｯｸ*/
	if (getMaxHostCountOfPage() < (wIndex + 1)) {
		return;
	}
	/*Noｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NO]);
	if (NULL != pText) {
		GTextBox_SetString(pText, szTextBuf);
	}
	/*ﾎｽﾄ名ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NAME]);
	if (NULL != pText) {
		GTextBox_SetString(pText, szTextBuf);
	}
	/*NETｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NET]);
	if (NULL != pText) {
		GTextBox_SetString(pText, szTextBuf);
	}
	/*NODEｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_NODE]);
	if (NULL != pText) {
		GTextBox_SetString(pText, szTextBuf);
	}
}

/*選択ﾏｰｶｰ表示設定*/
static void SetSelectMarker(void *pSelf, WORD wIndex, BYTE bState)
{
	GButton		*pBtn = NULL;
	/*指定ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
	pBtn = (GButton*)GWGetVmt(GPanel00001Frame00001Panel003_VMT, pSelf)->
								GetChildAt(pSelf, gwHostCtrlIDTable[wIndex][TBLIDX_HOST_BTN]);
	if (NULL != pBtn) {
		GButton_SetStatus(pBtn, bState);
		/*ﾏｰｶ位置保存	*/
		if (BIT_ON == bState) {
			setSelectedHostMarker(wIndex);
		}
	}
}

/*ﾎｽﾄﾘｽﾄから選択*/
static void SetSelectedHostList(void *pSelf, WORD wIndex)
{
	if (0 < getHostCount()) {
		/*指定ｲﾝﾃﾞｯｸｽﾁｪｯｸ*/
		if (getHostCount() < (getTopHostNo() + wIndex + 1)) {
			return;
		}
		/*現在選択番号取得*/
		WORD	wSel = getSelectedHostNo();
		/*同じものなら終了	*/
		if (wSel == (getTopHostNo() + wIndex)) {
			/*ﾏｰｶをONして終了	*/
			SetSelectMarker(pSelf, wIndex, BIT_ON);
			return;
		}
		/*表示ﾃﾞｰﾀ内に選択ﾃﾞｰﾀがあるか*/
		if (
			(wSel >= getTopHostNo()) &&
			(wSel < (getTopHostNo() + getMaxHostCountOfPage()))
		) {
			/*選択されていたﾏｰｶｰOFF*/
			SetSelectMarker(pSelf, (wSel - getTopHostNo()), BIT_OFF);
		}
		/*空きを選択した場合は表示を元に戻して終了*/
		if ((wIndex + 1) > getHostCount()) {
			SetSelectMarker(pSelf, wIndex, BIT_OFF);
			return;
		}
		/*選択ﾏｰｶｰON*/
		SetSelectMarker(pSelf, wIndex, BIT_ON);
		/*選択番号保存*/
		setSelectedHostNo((getTopHostNo() + wIndex));
		/*ﾍﾞｰｽ画面下にﾎｽﾄ名表示	*/
		if (NULL != getConfigHostNameCtrl()) {
			GTextBox_SetString(getConfigHostNameCtrl(), getHostName(getSelectedHostNo()));
		}
	}
}

static void UpBtnOnRelease(void *pSelf)
{
	/*ﾎｽﾄﾘｽﾄの先頭ﾃﾞｸﾘﾒﾝﾄ*/
	if (TRUE == DecPageTopHost()) {
		WORD	i;
		/*まずｸﾘｱ*/
		for (i = 0; i < getMaxHostCountOfPage(); i++) {
			/*表示領域ｸﾘｱ*/
			ClearHostData(pSelf, i);
			/*選択ﾏｰｶｰOFF*/
			SetSelectMarker(pSelf, i, BIT_OFF);
		}
		/*先頭変更なら表示更新*/
		IndicateHostList(pSelf);
		/*表示ﾃﾞｰﾀ内に選択ﾃﾞｰﾀがあるか*/
		if (
			(getSelectedHostNo() >= getTopHostNo()) &&
			(getSelectedHostNo() < (getTopHostNo() + getMaxHostCountOfPage()))
		) {
			/*選択ﾏｰｶｰON*/
			SetSelectMarker(pSelf, (getSelectedHostNo() - getTopHostNo()), BIT_ON);
			/*選択番号保存*/
			setSelectedHostNo((getTopHostNo() + getSelectedHostMarker()));
		}
	}
}

static void DownBtnOnRelease(void *pSelf)
{
	/*ﾎｽﾄﾘｽﾄの先頭ｲﾝｸﾘﾒﾝﾄ*/
	if (TRUE == IncPageTopHost()) {
		WORD	i;
		/*まずｸﾘｱ*/
		for (i = 0; i < getMaxHostCountOfPage(); i++) {
			/*表示領域ｸﾘｱ*/
			ClearHostData(pSelf, i);
			/*選択ﾏｰｶｰOFF*/
			SetSelectMarker(pSelf, i, BIT_OFF);
		}
		/*先頭変更なら表示更新*/
		IndicateHostList(pSelf);
		/*表示ﾃﾞｰﾀ内に選択ﾃﾞｰﾀがあるか*/
		if (
			(getSelectedHostNo() >= getTopHostNo()) &&
			(getSelectedHostNo() < (getTopHostNo() + getMaxHostCountOfPage()))
		) {
			/*選択ﾏｰｶｰON*/
			SetSelectMarker(pSelf, (getSelectedHostNo() - getTopHostNo()), BIT_ON);
			/*選択番号保存*/
			setSelectedHostNo((getTopHostNo() + getSelectedHostMarker()));
		}
	}
}

#ifdef __cplusplus
};
#endif

