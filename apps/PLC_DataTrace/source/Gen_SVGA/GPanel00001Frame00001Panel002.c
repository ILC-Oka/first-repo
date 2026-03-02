#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GPanel00001Frame00001Panel002.h"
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

#include "CommonDataTrace.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00001Frame00001Panel002.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwPanelSTxtBitAddrKind	= IDX_GPANEL00001FRAME00001PANEL002_GSTATICTEXT00371;
static	WORD	gwPanelTxtBitAddr		= IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00366;
static	WORD	gwPanelTxtBitAddrBit	= IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00367;
static	WORD	gwPanelListBitCFAddr	= IDX_GPANEL00001FRAME00001PANEL002_GLIST00370;

static	WORD	gwAddrCtrlIDTable[][4]	=
{			/*選択ﾎﾞﾀﾝ、										変数種別、										ｱﾄﾞﾚｽ、											ﾋﾞｯﾄ位置*/
/*No. 1*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00296, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00297, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00298, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00299},
/*No. 2*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00304, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00321, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00322, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00323},
/*No. 3*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00305, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00324, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00325, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00326},
/*No. 4*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00306, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00327, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00328, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00329},
/*No. 5*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00307, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00330, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00331, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00332},
/*No. 6*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00308, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00333, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00334, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00335},
/*No. 7*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00309, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00336, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00337, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00338},
/*No. 8*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00310, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00339, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00340, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00341},
/*No. 9*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00300, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00301, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00302, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00303},
/*No.10*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00311, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00342, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00343, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00344},
/*No.11*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00312, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00345, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00346, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00347},
/*No.12*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00313, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00348, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00349, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00350},
/*No.13*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00314, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00351, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00352, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00353},
/*No.14*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00315, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00354, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00355, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00356},
/*No.15*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00316, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00357, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00358, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00359},
/*No.16*/	{IDX_GPANEL00001FRAME00001PANEL002_GBUTTON00317, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00360, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00361, IDX_GPANEL00001FRAME00001PANEL002_GTEXTBOX00362},
};

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
void Initialize_GPanel00001Frame00001Panel002(void *pSelf);
static void SetAddrKind(void *pSelf, WORD wKind);
static void GetTextAddrNo(void *pSelf);
static void GetTextBitPos(void *pSelf);
static void IndicateAddrNo(void *pSelf);
static void IndicateBitPos(void *pSelf);
static void IndicateAddrList(void *pSelf, WORD wIndex);
static void ClearAddrList(void *pSelf, WORD wIndex);
static void SetSelectMarker(void *pSelf, WORD wIndex, BYTE bState);
static void SetCFAddrList(void *pSelf);
static void SetSelectedAddrList(void *pSelf, WORD wIndex);
static void SetSelectedAddrInfo(void *pSelf, WORD wIndex);
static void SetInputAddr(void *pSelf);
static void DeleteInputAddr(void *pSelf);
static void CFAddrInputOnRelease(void *pSelf);
static void AddrInputOnRelease(void *pSelf);
static void BitInputOnRelease(void *pSelf);

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00001Frame00001Panel002_VMT, pSelf)


//{{FUNCTION_TABLE_TABLE
static const GPanel00001Frame00001Panel002_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001Frame00001Panel002_MessageProcedure,
	GPanel00001Frame00001Panel002_CallBackMessageProcedure,
	GPanel00001Frame00001Panel002_GetType,
	GPanel00001Frame00001Panel002_GetID,
	GPanel00001Frame00001Panel002_GetXPosition,
	GPanel00001Frame00001Panel002_GetYPosition,
	GPanel00001Frame00001Panel002_GetPosition,
	GPanel00001Frame00001Panel002_GetWidth,
	GPanel00001Frame00001Panel002_GetHeight,
	GPanel00001Frame00001Panel002_GetSize,
	GPanel00001Frame00001Panel002_SetBounds,
	GPanel00001Frame00001Panel002_GetBounds,
	GPanel00001Frame00001Panel002_CalcClientRect,
	GPanel00001Frame00001Panel002_GetClientRect,
	GPanel00001Frame00001Panel002_ClientToScreen,
	GPanel00001Frame00001Panel002_GetStyle,
	GPanel00001Frame00001Panel002_SetVisibleStatus,
	GPanel00001Frame00001Panel002_GetVisibleStatus,
	GPanel00001Frame00001Panel002_SetEnableStatus,
	GPanel00001Frame00001Panel002_GetEnableStatus,
	GPanel00001Frame00001Panel002_SetConsumableStatus,
	GPanel00001Frame00001Panel002_GetConsumableStatus,
	GPanel00001Frame00001Panel002_SetCaptionStatus,
	GPanel00001Frame00001Panel002_GetCaptionStatus,
	GPanel00001Frame00001Panel002_SetFocusStatus,
	GPanel00001Frame00001Panel002_GetFocusStatus,
	GPanel00001Frame00001Panel002_SetStyleStatus,
	GPanel00001Frame00001Panel002_GetStyleStatus,
	GPanel00001Frame00001Panel002_SetParent,
	GPanel00001Frame00001Panel002_GetParent,
	GPanel00001Frame00001Panel002_SetFocusInformation,
	GPanel00001Frame00001Panel002_GetFocusInformation,
	GPanel00001Frame00001Panel002_Create,
	GPanel00001Frame00001Panel002_Delete,
	GPanel00001Frame00001Panel002_ImportProperty,
	GPanel00001Frame00001Panel002_ExportProperty,
	GPanel00001Frame00001Panel002_Paint,
	GPanel00001Frame00001Panel002_OnDraw,
	GPanel00001Frame00001Panel002_OnNcDraw,
	GPanel00001Frame00001Panel002_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001Frame00001Panel002_MouseMove,
	GPanel00001Frame00001Panel002_OnMouseMove,
	GPanel00001Frame00001Panel002_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001Frame00001Panel002_LButtonPress,
	GPanel00001Frame00001Panel002_OnLButtonPress,
	GPanel00001Frame00001Panel002_OnNcLButtonPress,
	GPanel00001Frame00001Panel002_LButtonRelease,
	GPanel00001Frame00001Panel002_OnLButtonRelease,
	GPanel00001Frame00001Panel002_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001Frame00001Panel002_RButtonPress,
	GPanel00001Frame00001Panel002_OnRButtonPress,
	GPanel00001Frame00001Panel002_OnNcRButtonPress,
	GPanel00001Frame00001Panel002_RButtonRelease,
	GPanel00001Frame00001Panel002_OnRButtonRelease,
	GPanel00001Frame00001Panel002_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001Frame00001Panel002_KeyPress,
	GPanel00001Frame00001Panel002_KeyRelease,
	GPanel00001Frame00001Panel002_SetFocus,
	GPanel00001Frame00001Panel002_KillFocus,
	GPanel00001Frame00001Panel002_Timer,
	GPanel00001Frame00001Panel002_User,
	GPanel00001Frame00001Panel002_Char,
	GPanel00001Frame00001Panel002_Close,
	GPanel00001Frame00001Panel002_DeleteChild,
	GPanel00001Frame00001Panel002_SetMemorySpace,
	GPanel00001Frame00001Panel002_GetMemorySpace,
	GPanel00001Frame00001Panel002_SetDrawForceStatus,
	GPanel00001Frame00001Panel002_GetDrawForceStatus,
	GPanel00001Frame00001Panel002_SetRedrawStatus,
	GPanel00001Frame00001Panel002_GetRedrawStatus,
	GPanel00001Frame00001Panel002_ClearDrawStatus,
	GPanel00001Frame00001Panel002_AddDirtyRect,
	GPanel00001Frame00001Panel002_SetPrevTimerObject,
	GPanel00001Frame00001Panel002_GetPrevTimerObject,
	GPanel00001Frame00001Panel002_SetNextTimerObject,
	GPanel00001Frame00001Panel002_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001Frame00001Panel002_AddDirtyRectLayer,
	GPanel00001Frame00001Panel002_SetDrawForceStatusLayer,
	GPanel00001Frame00001Panel002_GetDrawForceStatusLayer,
	GPanel00001Frame00001Panel002_SetRedrawStatusLayer,
	GPanel00001Frame00001Panel002_GetRedrawStatusLayer,
	GPanel00001Frame00001Panel002_SetLayerID,
	GPanel00001Frame00001Panel002_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001Frame00001Panel002_HoldImageData,
	GPanel00001Frame00001Panel002_GetImageData,
	GPanel00001Frame00001Panel002_CleanImageData,
	GPanel00001Frame00001Panel002_Active,
	GPanel00001Frame00001Panel002_OnActive,
	GPanel00001Frame00001Panel002_SetActiveStatus,
	GPanel00001Frame00001Panel002_GetActiveStatus,

	GPanel00001Frame00001Panel002_OnCreate,
	GPanel00001Frame00001Panel002_PreDelete,
	GPanel00001Frame00001Panel002_PreKeyPress,
	GPanel00001Frame00001Panel002_PreKeyRelease,
	GPanel00001Frame00001Panel002_OnUser,
	GPanel00001Frame00001Panel002_PrePress,
	GPanel00001Frame00001Panel002_PreRelease,
	GPanel00001Frame00001Panel002_PrePaint,
	GPanel00001Frame00001Panel002_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001Frame00001Panel002_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001Frame00001Panel002_OnUpdateDB,
	GPanel00001Frame00001Panel002_IsMousePointInBounds,

	GPanel00001Frame00001Panel002_SetBackGroundDesign,
	GPanel00001Frame00001Panel002_GetBackGroundDesign,
	GPanel00001Frame00001Panel002_CreateChildren,
	GPanel00001Frame00001Panel002_AddChild,
	GPanel00001Frame00001Panel002_DeleteAllChildren,
	GPanel00001Frame00001Panel002_GetChild,
	GPanel00001Frame00001Panel002_GetChildList,
	GPanel00001Frame00001Panel002_DrawChildren,
	GPanel00001Frame00001Panel002_DrawBackGround,
	GPanel00001Frame00001Panel002_SetActiveChild,
	GPanel00001Frame00001Panel002_GetActiveChild,
	GPanel00001Frame00001Panel002_EndModal,
	GPanel00001Frame00001Panel002_AddBlinkControl,
	GPanel00001Frame00001Panel002_RemoveBlinkControl,
	GPanel00001Frame00001Panel002_AddScrollControl,
	GPanel00001Frame00001Panel002_RemoveScrollControl,
	GPanel00001Frame00001Panel002_SetPictureData,
	GPanel00001Frame00001Panel002_GetPictureData,
	GPanel00001Frame00001Panel002_GetPositionChild,
	GPanel00001Frame00001Panel002_SetNoResponseBaseArea,
	GPanel00001Frame00001Panel002_GetNoResponseBaseArea,
	GPanel00001Frame00001Panel002_SetReleaseType,
	GPanel00001Frame00001Panel002_GetReleaseType,
	GPanel00001Frame00001Panel002_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001Frame00001Panel002_VMT *GWGetGPanel00001Frame00001Panel002VMT( void )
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
 *	<Explanation>	:	GPanel00001Frame00001Panel002オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001Frame00001Panel002* GWNewGPanel00001Frame00001Panel002( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001Frame00001Panel002 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001Frame00001Panel002*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001Frame00001Panel002));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001Frame00001Panel002) );
	GWInitGPanel00001Frame00001Panel002( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel002* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00001Frame00001Panel002オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001Frame00001Panel002( GPanel00001Frame00001Panel002* pSelf )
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
GClassMP( GPanel00001Frame00001Panel002 )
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
GBaseWindow* GPanel00001Frame00001Panel002_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00001Frame00001Panel002*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel002 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00001Frame00001Panel002_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001Frame00001Panel002_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00001Frame00001Panel002*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期表示処理*/
	Initialize_GPanel00001Frame00001Panel002(pSelf);

	return TRUE;
}


long GPanel00001Frame00001Panel002_GButton00296OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00296OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00296OnRelease)

	SetSelectedAddrList(pSelf, 0);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00300OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00300OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00300OnRelease)

	SetSelectedAddrList(pSelf, 8);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00304OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00304OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00304OnRelease)

	SetSelectedAddrList(pSelf, 1);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00305OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00305OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00305OnRelease)

	SetSelectedAddrList(pSelf, 2);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00306OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00306OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00306OnRelease)

	SetSelectedAddrList(pSelf, 3);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00307OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00307OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00307OnRelease)

	SetSelectedAddrList(pSelf, 4);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00308OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00308OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00308OnRelease)

	SetSelectedAddrList(pSelf, 5);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00309OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00309OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00309OnRelease)

	SetSelectedAddrList(pSelf, 6);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00310OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00310OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00310OnRelease)

	SetSelectedAddrList(pSelf, 7);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00311OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00311OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00311OnRelease)

	SetSelectedAddrList(pSelf, 9);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00312OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00312OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00312OnRelease)

	SetSelectedAddrList(pSelf, 10);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00313OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00313OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00313OnRelease)

	SetSelectedAddrList(pSelf, 11);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00314OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00314OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00314OnRelease)

	SetSelectedAddrList(pSelf, 12);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00315OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00315OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00315OnRelease)

	SetSelectedAddrList(pSelf, 13);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00316OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00316OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00316OnRelease)

	SetSelectedAddrList(pSelf, 14);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00317OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00317OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00317OnRelease)

	SetSelectedAddrList(pSelf, 15);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00363OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00363OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00363OnRelease)

	SetAddrKind(pSelf, ADDR_DEC);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00364OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00364OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00364OnRelease)

	SetAddrKind(pSelf, ADDR_INC);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00368OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00368OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00368OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/
	SetInputAddr(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GButton00369OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00369OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GButton00369OnRelease)

	/*削除ﾎﾞﾀﾝ押下*/
	DeleteInputAddr(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GList00370OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GList00370OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GList00370OnRelease)

	CFAddrInputOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GTextBox00366OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GTextBox00366OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GTextBox00366OnRelease)

	AddrInputOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel002_GTextBox00367OnRelease(GPanel00001Frame00001Panel002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GTextBox00367OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel002_GTextBox00367OnRelease)

	BitInputOnRelease(pSelf);

	return TRUE;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

void Initialize_GPanel00001Frame00001Panel002(void *pSelf)
{
	WORD	i;
	/*ﾃﾞﾌｫﾙﾄに設定*/
	InitializeWorkAddr();
	/*ﾘｽﾄにCFｱﾄﾞﾚｽ設定*/
	SetCFAddrList(pSelf);
	/*表示ｸﾘｱ*/
	for (i = 0; i < getBitAddrMaxCount(); i++) {
		/*全ﾏｰｶｰOFF*/
		SetSelectMarker(pSelf, i, BIT_OFF);
		/*登録ｱﾄﾞﾚｽ表示ｸﾘｱ*/
		ClearAddrList(pSelf, i);
	}
	/*現在選択番号取得*/
	WORD	wSel = getSelectedBitAddr();
	/*初期化ﾁｪｯｸ*/
	if (getInitializeConfigData() || getReadConfigData() || (0 < getBitAddrCount())) {
		if (0 < getBitAddrCount()) {								/*登録ｱﾄﾞﾚｽあり	*/
			/*登録ｱﾄﾞﾚｽ表示*/
			for (i = 0; i < getBitAddrCount(); i++) {
				/*各ｱﾄﾞﾚｽ表示*/
				IndicateAddrList(pSelf, i);
			}
			/*ﾃﾞﾌｫﾙﾄに設定*/
			InitializeWorkAddr();
			/*登録数ﾁｪｯｸ*/
			if (getBitAddrMaxCount() == getBitAddrCount()) {	/*登録数が最大	*/
				if (getBitAddrMaxCount() == getSelectedBitAddr()) {
					setSelectedBitAddr(0);
				}
				/*選択されているｱﾄﾞﾚｽを設定*/
				CopySelectedBitAddr(getSelectedBitAddr());
				/*選択を戻す*/
				wSel = getSelectedBitAddr();
			}
			else {
				/*最初の空きを選択*/
				wSel = getBitAddrCount();
			}
		}
		else {
			wSel = 0;	/*選択は最初*/
		}
	}
	else {
		wSel = 0;	/*選択は最初*/
	}
	/*選択ﾏｰｶON*/
	SetSelectMarker(pSelf, wSel, BIT_ON);
	/*選択ｲﾝﾃﾞｯｸｽ保存*/
	setSelectedBitAddr(wSel);
	/*選択変数種別ﾁｪｯｸ*/
	if (!IsCFAddr()) {
		/*変数種別初期化*/
		SetAddrKind(pSelf, ADDR_NONE);
		/*ｱﾄﾞﾚｽ表示*/
		IndicateAddrNo(pSelf);
		if (!IsTUAddr() && !IsCUAddr()) {
			/*ﾋﾞｯﾄ位置表示*/
			IndicateBitPos(pSelf);
		}
	}
	else {
		SetSelectedAddrInfo(pSelf, wSel);
	}
}

static void SetAddrKind(void *pSelf, WORD wKind)
{
	GStaticText		*pSText	= NULL;
	GTextBox		*pTextA	= NULL,
					*pTextB	= NULL;
	GList			*pList	= NULL;
	/*引数ﾁｪｯｸ*/
	if (ADDR_INC == wKind) {
		/*ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
		IncBitAddrKind();
	}
	else if (ADDR_DEC == wKind) {
		/*ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
		DecBitAddrKind();
	}
	else {
		;	/*nop*/
	}
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtBitAddrKind);
	if (NULL != pSText) {
		/*ﾃｷｽﾄの表示文字列設定*/
		GStaticText_SetStringID(pSText, getAddrKindStrID());
	}
	/*ｱﾄﾞﾚｽｵﾌﾞｼﾞｪｸﾄ取得*/
	pTextA = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddr);
	/*ﾋﾞｯﾄ位置ｵﾌﾞｼﾞｪｸﾄ取得*/
	pTextB = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddrBit);
	/*CFｱﾄﾞﾚｽﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListBitCFAddr);
	if ((NULL != pTextA) && (NULL != pTextB) && (NULL != pList)) {
		if (IsCFAddr()) {
			/*CFならﾘｽﾄ表示*/
			GTextBox_SetVisibleStatus(pTextA, FALSE);
			GTextBox_SetEnableStatus(pTextA, FALSE);
			GTextBox_SetVisibleStatus(pTextB, FALSE);
			GTextBox_SetEnableStatus(pTextB, FALSE);
			GList_SetVisibleStatus(pList, TRUE);
			GList_SetEnableStatus(pList, TRUE);
			/*ﾘｽﾄの先頭をｱﾄﾞﾚｽに設定*/
			GList_SetCurrentSelect(pList, 0);
			/*選択行を先頭に設定*/
			GList_SetTopLine(pList, 0);
			setAddrNo(getCFAddr(0));
			setAddrBitPos(0);
		}
		else {
			BOOL	bSet	= TRUE;
			GTextBox_SetVisibleStatus(pTextA, TRUE);
			GTextBox_SetEnableStatus(pTextA, TRUE);
			if (IsTUAddr() || IsCUAddr()) {
				/*変数がTUまたはCUならﾋﾞｯﾄ位置非表示*/
				bSet = FALSE;
			}
			GTextBox_SetVisibleStatus(pTextB, bSet);
			GTextBox_SetEnableStatus(pTextB, bSet);
			GetTextAddrNo(pSelf);
			GList_SetVisibleStatus(pList, FALSE);
			GList_SetEnableStatus(pList, FALSE);
			GetTextBitPos(pSelf);
		}
	}
}

static void GetTextAddrNo(void *pSelf)
{
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox	*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddr);
	if (NULL != pText) {
		/*入力ﾃﾞｰﾀ取得*/
		GTextBox_GetString(pText, szTextBuf, sizeof(szTextBuf));
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, szTextBuf, -1, szWork, sizeof(szWork), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szWork, szTextBuf);
#endif	/*#ifdef _UNICODE*/
		setAddrNo(atoi(szWork));
	}
}

static void GetTextBitPos(void *pSelf)
{
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox	*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddrBit);
	if (NULL != pText) {
		/*入力ﾃﾞｰﾀ取得*/
		GTextBox_GetString(pText, szTextBuf, sizeof(szTextBuf));
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, szTextBuf, -1, szWork, sizeof(szWork), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szWork, szTextBuf);
#endif	/*#ifdef _UNICODE*/
		setAddrBitPos(atoi(szWork));
	}
}

static void IndicateAddrNo(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddr);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ文字列編集*/
		sprintf(szWork, DATATRACE_FORMAT_ADDRESS, getAddrNo());
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static void IndicateBitPos(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddrBit);
	if (NULL != pText) {
		/*ﾋﾞｯﾄ位置文字列編集*/
		sprintf(szWork, DATATRACE_FORMAT_BIT, getAddrBitPos());
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static void IndicateAddrList(void *pSelf, WORD wIndex)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ﾜｰｸﾊﾞｯﾌｧに指定ｲﾝﾃﾞｯｸｽの情報ｺﾋﾟｰ*/
	CopySelectedBitAddr(wIndex);
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_KIND]);
	if (NULL != pText) {
		/*変数種別表示*/
		GTextBox_SetString(pText, getAddrKindName());
	}
	/*ｱﾄﾞﾚｽｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_ADDR]);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ文字列編集*/
		sprintf(szWork, DATATRACE_FORMAT_ADDRESS, getAddrNo());
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
	/*ﾋﾞｯﾄ位置ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_BIT]);
	if (NULL != pText) {
		/*TU,CU,CFの場合は、ﾋﾞｯﾄ位置非表示*/
		if ((TRUE == IsTUAddr()) || (TRUE == IsCUAddr()) || (TRUE == IsCFAddr())) {
			/*ｺﾝﾄﾛｰﾙ非表示	*/
			GTextBox_SetVisibleStatus(pText, FALSE);
		}
		else {
			/*ｺﾝﾄﾛｰﾙ表示		*/
			GTextBox_SetVisibleStatus(pText, TRUE);
			/*ﾋﾞｯﾄ位置文字列編集*/
			sprintf(szWork, DATATRACE_FORMAT_BIT, getAddrBitPos());
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			/*ｱﾄﾞﾚｽ表示*/
			GTextBox_SetString(pText, szTextBuf);
		}
	}
}

static void ClearAddrList(void *pSelf, WORD wIndex)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GTextBox		*pText = NULL;
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_KIND]);
	if (NULL != pText) {
		/*変数種別表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
	/*ｱﾄﾞﾚｽｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_ADDR]);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
	/*ﾋﾞｯﾄ位置ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_BIT]);
	if (NULL != pText) {
		/*ｺﾝﾄﾛｰﾙ表示		*/
		GTextBox_SetVisibleStatus(pText, TRUE);
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

/*選択ﾏｰｶｰ表示設定*/
static void SetSelectMarker(void *pSelf, WORD wIndex, BYTE bState)
{
	GButton		*pBtn = NULL;
	/*指定ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
	pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_BTN]);
	if (NULL != pBtn) {
		GButton_SetStatus(pBtn, bState);
	}
}

/*CFｱﾄﾞﾚｽ設定*/
static void SetCFAddrList(void *pSelf)
{
	WORD		i;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GList		*pList	= NULL;
	/*CFｱﾄﾞﾚｽﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListBitCFAddr);
	if (NULL != pList) {
		GList_SetEnableStatus(pList, TRUE);
		GList_SetVisibleStatus(pList, TRUE);
		for (i = 0; i < getCFAddrCount(); i++) {
			/*CFｱﾄﾞﾚｽ編集*/
			sprintf(szWork, DATATRACE_FORMAT_ADDRESS, getCFAddr(i));
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			/*ｱﾄﾞﾚｽ表示*/
			GList_AddString(pList, szTextBuf);
		}
		GList_SetTopLine(pList, 0);
		GList_SetEnableStatus(pList, FALSE);
		GList_SetVisibleStatus(pList, FALSE);
	}
}

/*ｱﾄﾞﾚｽﾘｽﾄから選択*/
static void SetSelectedAddrList(void *pSelf, WORD wIndex)
{
	/*登録ｱﾄﾞﾚｽ数ﾁｪｯｸ*/
	if (0 < getBitAddrCount()) {
		/*現在選択番号取得*/
		WORD	wSel = getSelectedBitAddr();
		/*選択されていたﾏｰｶｰOFF*/
		SetSelectMarker(pSelf, wSel, BIT_OFF);
		/*空きを選択した場合は、最後のｱﾄﾞﾚｽの次のﾏｰｶをONするのみ*/
		if (wIndex >= getBitAddrCount()) {
			SetSelectMarker(pSelf, getBitAddrCount(), BIT_ON);
			setSelectedBitAddr(getBitAddrCount());
			return;
		}
		/*選択ﾏｰｶｰON*/
		SetSelectMarker(pSelf, wIndex, BIT_ON);
		/*選択番号保存*/
		setSelectedBitAddr(wIndex);
		/*選択ｱﾄﾞﾚｽを設定*/
		CopySelectedBitAddr(getSelectedBitAddr());
		/*選択ｱﾄﾞﾚｽ情報表示*/
		SetSelectedAddrInfo(pSelf, wIndex);
	}
	else {
		/*登録ｱﾄﾞﾚｽなしの場合は、先頭選択*/
		SetSelectMarker(pSelf, 0, BIT_ON);
	}
}

/*ｱﾄﾞﾚｽ情報表示*/
static void SetSelectedAddrInfo(void *pSelf, WORD wIndex)
{
	GStaticText		*pSText	= NULL;
	GTextBox		*pTextA	= NULL,
					*pTextB	= NULL;
	GList			*pList	= NULL;
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtBitAddrKind);
	if (NULL != pSText) {
		/*ﾃｷｽﾄの表示文字列設定*/
		GStaticText_SetStringID(pSText, getAddrKindStrID());
	}
	/*ｱﾄﾞﾚｽｵﾌﾞｼﾞｪｸﾄ取得*/
	pTextA = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddr);
	/*ﾋﾞｯﾄ位置ｵﾌﾞｼﾞｪｸﾄ取得*/
	pTextB = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddrBit);
	/*CFｱﾄﾞﾚｽﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListBitCFAddr);
	if ((NULL != pTextA) && (NULL != pTextB) && (NULL != pList)) {
		/*ｱﾄﾞﾚｽ表示*/
		if (IsCFAddr()) {
			/*ｱﾄﾞﾚｽ・ﾋﾞｯﾄ位置非表示*/
			GTextBox_SetVisibleStatus(pTextA, FALSE);
			GTextBox_SetEnableStatus(pTextA, FALSE);
			GTextBox_SetVisibleStatus(pTextB, FALSE);
			GTextBox_SetEnableStatus(pTextB, FALSE);
			/*CFﾘｽﾄEnable設定*/
			GList_SetEnableStatus(pList, TRUE);
			/*CFﾘｽﾄ表示*/
			GList_SetVisibleStatus(pList, TRUE);
			/*ｱﾄﾞﾚｽを選択*/
			WORD	widx = SearchCFAddr(getAddrNo());
			GList_SetCurrentSelect(pList, widx);
			/*ﾘｽﾄの全項目数取得*/
			long	lDataCount = (long)GList_GetLineCount(pList);
			/*ﾘｽﾄの表示行数取得*/
			long	lDispCount = GList_GetDispLines(pList);
			/*選択行が先頭にできるかﾁｪｯｸ*/
			long	lTop = 0;
			if (((long)widx + lDispCount) <= lDataCount) {
				/*選択行を先頭に設定*/
				lTop = (long)widx;
			}
			else {
				/*先頭に出来ない場合、先頭行を取得*/
				lTop = lDataCount - lDispCount;
			}
			GList_SetTopLine(pList, lTop);
		}
		else {
			BOOL	bSet	= TRUE;
			/*ｱﾄﾞﾚｽ番号表示*/
			GTextBox_SetVisibleStatus(pTextA, TRUE);
			GTextBox_SetEnableStatus(pTextA, TRUE);
			IndicateAddrNo(pSelf);
			/*ﾋﾞｯﾄ位置表示*/
			IndicateBitPos(pSelf);
			if (IsTUAddr() || IsCUAddr()) {
				/*変数がTUまたはCUならﾋﾞｯﾄ位置非表示*/
				bSet = FALSE;
			}
			GTextBox_SetVisibleStatus(pTextB, bSet);
			GTextBox_SetEnableStatus(pTextB, bSet);
			/*ﾘｽﾄ表示*/
			GList_SetVisibleStatus(pList, FALSE);
			GList_SetEnableStatus(pList, FALSE);
		}
	}
}

/*設定ﾎﾞﾀﾝ押下*/
static void SetInputAddr(void *pSelf)
{
	/*現在選択番号取得*/
	WORD	wSel = getSelectedBitAddr();
	/*登録数ﾁｪｯｸ*/
	if (wSel < getBitAddrMaxCount()) {
		/*入力ｱﾄﾞﾚｽを選択場所に反映*/
		SaveSelectedBitAddr(wSel);
		/*設定場所ﾁｪｯｸ*/
		if ((wSel + 1) > getBitAddrCount()) {
			/*追加の場合は登録数ｲﾝｸﾘﾒﾝﾄ*/
			setBitAddrCount((getBitAddrCount() + 1));
		}
		/*ｱﾄﾞﾚｽ表示*/
		IndicateAddrList(pSelf, wSel);
		/*ｱﾄﾞﾚｽ登録数ﾁｪｯｸ*/
		if (getBitAddrMaxCount() > getBitAddrCount()) {
			/*設定なしに選択移動*/
			SetSelectedAddrList(pSelf, getBitAddrCount());
		}
	}
}

/*削除ﾎﾞﾀﾝ押下*/
static void DeleteInputAddr(void *pSelf)
{
	WORD		i;
	/*現在選択番号取得*/
	WORD	wSel = getSelectedBitAddr();
	/*選択ｱﾄﾞﾚｽﾁｪｯｸ*/
	if (wSel < getBitAddrCount()) {
		if ((wSel + 1) <= getBitAddrCount()) {
			SlideBitAddrBuffer(wSel);
		}
		for (i = wSel; i < getBitAddrMaxCount(); i++) {
			if (i < getBitAddrCount()) {
				/*各ｱﾄﾞﾚｽ表示			*/
				IndicateAddrList(pSelf, i);
			}
			else {
				/*設定のないものはｸﾘｱ	*/
				ClearAddrList(pSelf, i);
			}
		}
		/*現在の選択が最終以上かﾁｪｯｸ*/
		if (wSel >= getBitAddrCount()) {
			/*選択を先頭にする*/
			wSel = 0;
		}
		/*登録ｱﾄﾞﾚｽ数ﾁｪｯｸ*/
		if (0 < getBitAddrCount	()) {			/*ｱﾄﾞﾚｽあり*/
			SetSelectedAddrList(pSelf, wSel);
		}
		else {									/*ｱﾄﾞﾚｽなし*/
			/*ﾃﾞﾌｫﾙﾄに設定*/
			InitializeWorkAddr();
			/*変数種別表示	*/
			SetSelectedAddrInfo(pSelf, wSel);
		}
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		MessageBoxByID(MB_OK, getErrStringID(ERRID_ADDR_DEL_SELECTED_ERR));
	}
}

static void CFAddrInputOnRelease(void *pSelf)
{
	/****************************/
	/*	CFｱﾄﾞﾚｽ選択				*/
	/****************************/
	long		lSelect = 0;
	GList		*pList = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListBitCFAddr);
	if (NULL != pList) {
		/*選択行設定*/
		lSelect = GList_GetCurrentSelect(pList);
		if (getCFAddr((WORD)lSelect) != getAddrNo()) {
			setAddrNo(getCFAddr((WORD)lSelect));
			setAddrBitPos(0);
		}
	}
}

static void AddrInputOnRelease(void *pSelf)
{
	/****************************/
	/*	ｱﾄﾞﾚｽ入力				*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddr);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存		*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*数値入力画面表示*/
	short	sRet = RET_CANCEL;
	sRet = Tenkey(
					INPUTTYPE_ADDR,				/*ﾀｲﾌﾟ設定*/
					(float)getAddrNo(),			/*現在値設定*/
					(float)ADDR_INPUT_MAX,		/*最大値設定*/
					(float)ADDR_INPUT_MIN		/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		WORD	wVal = (WORD)getNumInputVal();
		/*入力値をｱﾄﾞﾚｽに設定*/
		setAddrNo(wVal);
		/*ｱﾄﾞﾚｽ表示*/
		IndicateAddrNo(pSelf);
	}
}

static void BitInputOnRelease(void *pSelf)
{
	/****************************/
	/*	ｱﾄﾞﾚｽﾋﾞｯﾄ位置入力		*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtBitAddrBit);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存		*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*数値入力画面表示*/
	short	sRet = RET_CANCEL;
	sRet = Tenkey(
					INPUTTYPE_BIT,				/*ﾀｲﾌﾟ設定*/
					(float)getAddrBitPos(),		/*現在値設定*/
					(float)BIT_INPUT_MAX,		/*最大値設定*/
					(float)BIT_INPUT_MIN		/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		WORD	wVal = (WORD)getNumInputVal();
		/*入力値をｱﾄﾞﾚｽに設定*/
		setAddrBitPos(wVal);
		/*ﾋﾞｯﾄ位置表示*/
		IndicateBitPos(pSelf);
	}
}

#ifdef __cplusplus
};
#endif

