#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GPanel00001Frame00001Panel001.h"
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

#include "GPanel00001Frame00001Panel001.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwPanelSTxtChannelAddrKind		= IDX_GPANEL00001FRAME00001PANEL001_GSTATICTEXT00247;
static	WORD	gwPanelTxtChannelAddr			= IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00163;
static	WORD	gwPanelBtnChannelAddrSet		= IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00165;
static	WORD	gwPanelBtnChannelAddrDel		= IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00166;

static	WORD	gwPanelBtnChannelAddrUnit1		= IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00383;
static	WORD	gwPanelBtnChannelAddrUnit2		= IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00384;

static	WORD	gwAddrCtrlIDTable[][3] =
{			/*選択ﾎﾞﾀﾝ、										変数種別、										ｱﾄﾞﾚｽ	*/
/*No. 1*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00028, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00037, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00038},
/*No. 2*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00100, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00117, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00118},
/*No. 3*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00101, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00120, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00121},
/*No. 4*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00102, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00123, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00124},
/*No. 5*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00103, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00126, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00127},
/*No. 6*/	{IDX_GPANEL00001FRAME00001PANEL001_GBUTTON00104, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00129, IDX_GPANEL00001FRAME00001PANEL001_GTEXTBOX00130},
};

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
void Initialize_GPanel00001Frame00001Panel001(void *pSelf);
static void SetAddrKind(void *pSelf, WORD wKind);
static void IndicateAddrNo(void *pSelf);
static void IndicateBitPos(void *pSelf);
static void IndicateAddrList(void *pSelf, WORD wIndex);
static void ClearAddrList(void *pSelf, WORD wIndex);
static void SetSelectMarker(void *pSelf, WORD wIndex, BYTE bState);
static void SetSelectedAddrList(void *pSelf, WORD wIndex);
static void SetInputAddr(void *pSelf);
static void DeleteInputAddr(void *pSelf);
static void SetAddrUnit(void *pSelf, WORD wUnit);
static void AddrInputOnRelease(void *pSelf);

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00001Frame00001Panel001_VMT, pSelf)



//{{FUNCTION_TABLE_TABLE
static const GPanel00001Frame00001Panel001_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001Frame00001Panel001_MessageProcedure,
	GPanel00001Frame00001Panel001_CallBackMessageProcedure,
	GPanel00001Frame00001Panel001_GetType,
	GPanel00001Frame00001Panel001_GetID,
	GPanel00001Frame00001Panel001_GetXPosition,
	GPanel00001Frame00001Panel001_GetYPosition,
	GPanel00001Frame00001Panel001_GetPosition,
	GPanel00001Frame00001Panel001_GetWidth,
	GPanel00001Frame00001Panel001_GetHeight,
	GPanel00001Frame00001Panel001_GetSize,
	GPanel00001Frame00001Panel001_SetBounds,
	GPanel00001Frame00001Panel001_GetBounds,
	GPanel00001Frame00001Panel001_CalcClientRect,
	GPanel00001Frame00001Panel001_GetClientRect,
	GPanel00001Frame00001Panel001_ClientToScreen,
	GPanel00001Frame00001Panel001_GetStyle,
	GPanel00001Frame00001Panel001_SetVisibleStatus,
	GPanel00001Frame00001Panel001_GetVisibleStatus,
	GPanel00001Frame00001Panel001_SetEnableStatus,
	GPanel00001Frame00001Panel001_GetEnableStatus,
	GPanel00001Frame00001Panel001_SetConsumableStatus,
	GPanel00001Frame00001Panel001_GetConsumableStatus,
	GPanel00001Frame00001Panel001_SetCaptionStatus,
	GPanel00001Frame00001Panel001_GetCaptionStatus,
	GPanel00001Frame00001Panel001_SetFocusStatus,
	GPanel00001Frame00001Panel001_GetFocusStatus,
	GPanel00001Frame00001Panel001_SetStyleStatus,
	GPanel00001Frame00001Panel001_GetStyleStatus,
	GPanel00001Frame00001Panel001_SetParent,
	GPanel00001Frame00001Panel001_GetParent,
	GPanel00001Frame00001Panel001_SetFocusInformation,
	GPanel00001Frame00001Panel001_GetFocusInformation,
	GPanel00001Frame00001Panel001_Create,
	GPanel00001Frame00001Panel001_Delete,
	GPanel00001Frame00001Panel001_ImportProperty,
	GPanel00001Frame00001Panel001_ExportProperty,
	GPanel00001Frame00001Panel001_Paint,
	GPanel00001Frame00001Panel001_OnDraw,
	GPanel00001Frame00001Panel001_OnNcDraw,
	GPanel00001Frame00001Panel001_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001Frame00001Panel001_MouseMove,
	GPanel00001Frame00001Panel001_OnMouseMove,
	GPanel00001Frame00001Panel001_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001Frame00001Panel001_LButtonPress,
	GPanel00001Frame00001Panel001_OnLButtonPress,
	GPanel00001Frame00001Panel001_OnNcLButtonPress,
	GPanel00001Frame00001Panel001_LButtonRelease,
	GPanel00001Frame00001Panel001_OnLButtonRelease,
	GPanel00001Frame00001Panel001_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001Frame00001Panel001_RButtonPress,
	GPanel00001Frame00001Panel001_OnRButtonPress,
	GPanel00001Frame00001Panel001_OnNcRButtonPress,
	GPanel00001Frame00001Panel001_RButtonRelease,
	GPanel00001Frame00001Panel001_OnRButtonRelease,
	GPanel00001Frame00001Panel001_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001Frame00001Panel001_KeyPress,
	GPanel00001Frame00001Panel001_KeyRelease,
	GPanel00001Frame00001Panel001_SetFocus,
	GPanel00001Frame00001Panel001_KillFocus,
	GPanel00001Frame00001Panel001_Timer,
	GPanel00001Frame00001Panel001_User,
	GPanel00001Frame00001Panel001_Char,
	GPanel00001Frame00001Panel001_Close,
	GPanel00001Frame00001Panel001_DeleteChild,
	GPanel00001Frame00001Panel001_SetMemorySpace,
	GPanel00001Frame00001Panel001_GetMemorySpace,
	GPanel00001Frame00001Panel001_SetDrawForceStatus,
	GPanel00001Frame00001Panel001_GetDrawForceStatus,
	GPanel00001Frame00001Panel001_SetRedrawStatus,
	GPanel00001Frame00001Panel001_GetRedrawStatus,
	GPanel00001Frame00001Panel001_ClearDrawStatus,
	GPanel00001Frame00001Panel001_AddDirtyRect,
	GPanel00001Frame00001Panel001_SetPrevTimerObject,
	GPanel00001Frame00001Panel001_GetPrevTimerObject,
	GPanel00001Frame00001Panel001_SetNextTimerObject,
	GPanel00001Frame00001Panel001_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001Frame00001Panel001_AddDirtyRectLayer,
	GPanel00001Frame00001Panel001_SetDrawForceStatusLayer,
	GPanel00001Frame00001Panel001_GetDrawForceStatusLayer,
	GPanel00001Frame00001Panel001_SetRedrawStatusLayer,
	GPanel00001Frame00001Panel001_GetRedrawStatusLayer,
	GPanel00001Frame00001Panel001_SetLayerID,
	GPanel00001Frame00001Panel001_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001Frame00001Panel001_HoldImageData,
	GPanel00001Frame00001Panel001_GetImageData,
	GPanel00001Frame00001Panel001_CleanImageData,
	GPanel00001Frame00001Panel001_Active,
	GPanel00001Frame00001Panel001_OnActive,
	GPanel00001Frame00001Panel001_SetActiveStatus,
	GPanel00001Frame00001Panel001_GetActiveStatus,

	GPanel00001Frame00001Panel001_OnCreate,
	GPanel00001Frame00001Panel001_PreDelete,
	GPanel00001Frame00001Panel001_PreKeyPress,
	GPanel00001Frame00001Panel001_PreKeyRelease,
	GPanel00001Frame00001Panel001_OnUser,
	GPanel00001Frame00001Panel001_PrePress,
	GPanel00001Frame00001Panel001_PreRelease,
	GPanel00001Frame00001Panel001_PrePaint,
	GPanel00001Frame00001Panel001_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001Frame00001Panel001_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001Frame00001Panel001_OnUpdateDB,
	GPanel00001Frame00001Panel001_IsMousePointInBounds,

	GPanel00001Frame00001Panel001_SetBackGroundDesign,
	GPanel00001Frame00001Panel001_GetBackGroundDesign,
	GPanel00001Frame00001Panel001_CreateChildren,
	GPanel00001Frame00001Panel001_AddChild,
	GPanel00001Frame00001Panel001_DeleteAllChildren,
	GPanel00001Frame00001Panel001_GetChild,
	GPanel00001Frame00001Panel001_GetChildList,
	GPanel00001Frame00001Panel001_DrawChildren,
	GPanel00001Frame00001Panel001_DrawBackGround,
	GPanel00001Frame00001Panel001_SetActiveChild,
	GPanel00001Frame00001Panel001_GetActiveChild,
	GPanel00001Frame00001Panel001_EndModal,
	GPanel00001Frame00001Panel001_AddBlinkControl,
	GPanel00001Frame00001Panel001_RemoveBlinkControl,
	GPanel00001Frame00001Panel001_AddScrollControl,
	GPanel00001Frame00001Panel001_RemoveScrollControl,
	GPanel00001Frame00001Panel001_SetPictureData,
	GPanel00001Frame00001Panel001_GetPictureData,
	GPanel00001Frame00001Panel001_GetPositionChild,
	GPanel00001Frame00001Panel001_SetNoResponseBaseArea,
	GPanel00001Frame00001Panel001_GetNoResponseBaseArea,
	GPanel00001Frame00001Panel001_SetReleaseType,
	GPanel00001Frame00001Panel001_GetReleaseType,
	GPanel00001Frame00001Panel001_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001Frame00001Panel001_VMT *GWGetGPanel00001Frame00001Panel001VMT( void )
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
 *	<Explanation>	:	GPanel00001Frame00001Panel001オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001Frame00001Panel001* GWNewGPanel00001Frame00001Panel001( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001Frame00001Panel001 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001Frame00001Panel001*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001Frame00001Panel001));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001Frame00001Panel001) );
	GWInitGPanel00001Frame00001Panel001( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel001* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00001Frame00001Panel001オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001Frame00001Panel001( GPanel00001Frame00001Panel001* pSelf )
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
GClassMP( GPanel00001Frame00001Panel001 )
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
GBaseWindow* GPanel00001Frame00001Panel001_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00001Frame00001Panel001*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel001 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00001Frame00001Panel001_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001Frame00001Panel001_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00001Frame00001Panel001*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期表示処理*/
	Initialize_GPanel00001Frame00001Panel001(pSelf);

	return TRUE;
}


long GPanel00001Frame00001Panel001_GButton00028OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00028OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00028OnRelease)

	/*No.1ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 0);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00100OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00100OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00100OnRelease)

	/*No.2ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 1);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00101OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00101OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00101OnRelease)

	/*No.3ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 2);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00102OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00102OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00102OnRelease)

	/*No.4ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 3);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00103OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00103OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00103OnRelease)

	/*No.5ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 4);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00104OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00104OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00104OnRelease)

	/*No.6ﾎﾞﾀﾝ押下*/
	SetSelectedAddrList(pSelf, 5);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00160OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00160OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00160OnRelease)

	SetAddrKind(pSelf, ADDR_DEC);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00161OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00161OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00161OnRelease)

	SetAddrKind(pSelf, ADDR_INC);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00165OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00165OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00165OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/
	SetInputAddr(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00166OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00166OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00166OnRelease)

	/*削除ﾎﾞﾀﾝ押下*/
	DeleteInputAddr(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00383OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00383OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00383OnRelease)

	/*1WORD*/
	SetAddrUnit(pSelf, GRAPHDATA_ONE);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GButton00384OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00384OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GButton00384OnRelease)

	/*2WORD*/
	SetAddrUnit(pSelf, GRAPHDATA_DOUBLE);

	return TRUE;
}

long GPanel00001Frame00001Panel001_GTextBox00163OnRelease(GPanel00001Frame00001Panel001 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GTextBox00163OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel001_GTextBox00163OnRelease)

	AddrInputOnRelease(pSelf);

	return TRUE;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

void Initialize_GPanel00001Frame00001Panel001(void *pSelf)
{
	WORD		i;
	/*ﾃﾞﾌｫﾙﾄに設定*/
	InitializeWorkAddr();
	/*表示ｸﾘｱ*/
	for (i = 0; i < getChannelAddrMaxCount(); i++) {
		/*全ﾏｰｶｰOFF*/
		SetSelectMarker(pSelf, i, BIT_OFF);
		/*登録ｱﾄﾞﾚｽ表示ｸﾘｱ*/
		ClearAddrList(pSelf, i);
	}
	/*現在選択番号取得*/
	WORD	wSel = getSelectedChannelAddr();
	/*初期化ﾁｪｯｸ*/
	if (getInitializeConfigData() || getReadConfigData() || (0 < getChannelAddrCount())) {
		if (0 < getChannelAddrCount()) {								/*登録ｱﾄﾞﾚｽあり	*/
			/*登録ｱﾄﾞﾚｽ表示*/
			for (i = 0; i < getChannelAddrCount(); i++) {
				/*各ｱﾄﾞﾚｽ表示*/
				IndicateAddrList(pSelf, i);
			}
			/*ﾃﾞﾌｫﾙﾄに設定*/
			InitializeWorkAddr();
			/*ｱﾄﾞﾚｽ登録最大数取得ﾁｪｯｸ*/
			WORD	wCnt = 0;
			if (GRAPHDATA_ONE == getChannelAddrUnit()) {
				wCnt = getChannelAddrMaxCount();
			}
			else {
				wCnt = (getChannelAddrMaxCount() / 2);
			}
			/*登録数ﾁｪｯｸ*/
			if (wCnt == getChannelAddrCount()) {	/*登録数が最大	*/
				if (wCnt == getSelectedChannelAddr()) {
					setSelectedChannelAddr(0);
				}
				/*選択されているｱﾄﾞﾚｽを設定*/
				CopySelectedChannelAddr(getSelectedChannelAddr());
				/*選択を戻す*/
				wSel = getSelectedChannelAddr();
			}
			else {
				/*最初の空きを選択*/
				wSel = getChannelAddrCount();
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
	setSelectedChannelAddr(wSel);
	/*変数種別初期化*/
	SetAddrKind(pSelf, ADDR_NONE);
	/*ｱﾄﾞﾚｽ表示*/
	IndicateAddrNo(pSelf);
	/*WORD単位に初期値(1WORD)設定*/
	SetAddrUnit(pSelf, getChannelAddrUnit());
}

static void SetAddrKind(void *pSelf, WORD wKind)
{
	GStaticText		*pSText	= NULL;
	/*引数ﾁｪｯｸ*/
	if (ADDR_INC == wKind) {
		/*ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
		IncChannelAddrKind();
	}
	else if (ADDR_DEC == wKind) {
		/*ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
		DecChannelAddrKind();
	}
	else {
		;	/*nop*/
	}
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtChannelAddrKind);
	if (NULL != pSText) {
		/*ﾃｷｽﾄの表示文字列設定*/
		GStaticText_SetStringID(pSText, getAddrKindStrID());
	}
}

static void IndicateAddrNo(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtChannelAddr);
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

static void IndicateAddrList(void *pSelf, WORD wIndex)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ﾜｰｸﾊﾞｯﾌｧに指定ｲﾝﾃﾞｯｸｽの情報ｺﾋﾟｰ*/
	CopySelectedChannelAddr(wIndex);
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
}

static void ClearAddrList(void *pSelf, WORD wIndex)
{
	WORD			wCnt = 0;
	BOOL			bState = TRUE;
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GTextBox		*pText = NULL;
	GButton			*pBtn = NULL;
	/*ｱﾄﾞﾚｽ登録最大数取得*/
	if (GRAPHDATA_ONE == getChannelAddrUnit()) {
		wCnt = getChannelAddrMaxCount();
	}
	else {
		wCnt = (getChannelAddrMaxCount() / 2);
	}
	if (wCnt <= wIndex) {
		bState = FALSE;
	}
	/*変数種別ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_KIND]);
	if (NULL != pText) {
		/*変数種別表示*/
		GTextBox_SetString(pText, szTextBuf);
		GTextBox_SetVisibleStatus(pText, bState);
		GTextBox_SetEnableStatus(pText, bState);
	}
	/*ｱﾄﾞﾚｽｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_ADDR]);
	if (NULL != pText) {
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
		GTextBox_SetVisibleStatus(pText, bState);
		GTextBox_SetEnableStatus(pText, bState);
	}
	/*選択ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
	pBtn = (GButton*)GetMyVmt->GetChildAt(pSelf, gwAddrCtrlIDTable[wIndex][TBLIDX_BTN]);
	if (NULL != pBtn) {
		/*選択ﾎﾞﾀﾝ*/
		GButton_SetVisibleStatus(pBtn, bState);
		GButton_SetEnableStatus(pBtn, bState);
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

/*ｱﾄﾞﾚｽﾘｽﾄから選択*/
static void SetSelectedAddrList(void *pSelf, WORD wIndex)
{
	if (0 < getChannelAddrCount()) {
		/*現在選択番号取得*/
		WORD	wSel = getSelectedChannelAddr();
		/*選択されていたﾏｰｶｰOFF*/
		SetSelectMarker(pSelf, wSel, BIT_OFF);
		/*空きを選択した場合は、最後のｱﾄﾞﾚｽの次のﾏｰｶをONするのみ*/
		if (wIndex >= getChannelAddrCount()) {
			SetSelectMarker(pSelf, getChannelAddrCount(), BIT_ON);
			setSelectedChannelAddr(getChannelAddrCount());
			return;
		}
		/*選択ﾏｰｶｰON*/
		SetSelectMarker(pSelf, wIndex, BIT_ON);
		/*選択番号保存*/
		setSelectedChannelAddr(wIndex);
		/*選択ｱﾄﾞﾚｽを設定*/
		CopySelectedChannelAddr(getSelectedChannelAddr());
		/*変数種別表示	*/
		SetAddrKind(pSelf, ADDR_NONE);
		/*ｱﾄﾞﾚｽ番号表示*/
		IndicateAddrNo(pSelf);
	}
	else {
		/*登録ｱﾄﾞﾚｽなしの場合は、先頭選択*/
		SetSelectMarker(pSelf, 0, BIT_ON);
	}
}

/*設定ﾎﾞﾀﾝ押下*/
static void SetInputAddr(void *pSelf)
{
	WORD	wAddrMax = 0;
	/*ﾁｬﾈﾙｻｲｽﾞより、登録最大ｱﾄﾞﾚｽ数取得*/
	if (GRAPHDATA_ONE == getChannelAddrUnit()) {
		wAddrMax = getChannelAddrMaxCount();		/*1WORD*/
	}
	else {
		wAddrMax = (getChannelAddrMaxCount() / 2);	/*2WORD*/
	}
	/*現在選択番号取得*/
	WORD	wSel = getSelectedChannelAddr();
	/*登録数ﾁｪｯｸ*/
	if (wSel < wAddrMax) {
		/*入力ｱﾄﾞﾚｽを選択場所に反映*/
		SaveSelectedChannelAddr(wSel);
		/*設定場所ﾁｪｯｸ*/
		if ((wSel + 1) > getChannelAddrCount()) {
			/*追加の場合は登録数ｲﾝｸﾘﾒﾝﾄ*/
			setChannelAddrCount((getChannelAddrCount() + 1));
		}
		/*ｱﾄﾞﾚｽ表示*/
		IndicateAddrList(pSelf, wSel);
		/*ｱﾄﾞﾚｽ登録数ﾁｪｯｸ*/
		if (wAddrMax > getChannelAddrCount()) {
			/*設定なしに選択移動*/
			SetSelectedAddrList(pSelf, getChannelAddrCount());
		}
	}
}

/*削除ﾎﾞﾀﾝ押下*/
static void DeleteInputAddr(void *pSelf)
{
	WORD		i;
	/*現在選択番号取得*/
	WORD	wSel = getSelectedChannelAddr();
	/*選択ｱﾄﾞﾚｽﾁｪｯｸ*/
	if (wSel < getChannelAddrCount()) {
		if ((wSel + 1) <= getChannelAddrCount()) {
			SlideChannelAddrBuffer(wSel);
		}
		for (i = wSel; i < getChannelAddrMaxCount(); i++) {
			/*各ｱﾄﾞﾚｽ表示*/
			if (i < getChannelAddrCount()) {
				IndicateAddrList(pSelf, i);
			}
			else {
				/*設定のないものはｸﾘｱ	*/
				ClearAddrList(pSelf, i);
			}
		}
		/*現在の選択が最終以上かﾁｪｯｸ*/
		if (wSel >= getChannelAddrCount()) {
			/*選択を先頭にする*/
			wSel = 0;
		}
		/*登録ｱﾄﾞﾚｽ数ﾁｪｯｸ*/
		if (0 < getChannelAddrCount()) {		/*ｱﾄﾞﾚｽあり*/
			SetSelectedAddrList(pSelf, wSel);
		}
		else {									/*ｱﾄﾞﾚｽなし*/
			/*ﾃﾞﾌｫﾙﾄに設定*/
			InitializeWorkAddr();
			/*変数種別表示	*/
			SetAddrKind(pSelf, ADDR_NONE);
			/*ｱﾄﾞﾚｽ番号表示*/
			IndicateAddrNo(pSelf);
		}
	}
	else {
		/*ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示*/
		MessageBoxByID(MB_OK, getErrStringID(ERRID_ADDR_DEL_SELECTED_ERR));
	}
}

static void SetAddrUnit(void *pSelf, WORD wUnit)
{
	WORD		i;
	GButton		*pBtn1 = NULL, *pBtn2 = NULL;
	BOOL		bState1 = BIT_OFF, bState2 = BIT_OFF;
	/*設定ﾁｪｯｸ*/
	if (wUnit != getChannelAddrUnit()) {
		/*単位設定保存*/
		setChannelAddrUnit(wUnit);
		/*今の表示をｸﾘｱ*/
		for (i = 0; i < getChannelAddrMaxCount(); i++) {
			/*全ﾏｰｶｰOFF*/
			SetSelectMarker(pSelf, i, BIT_OFF);
			/*登録ｱﾄﾞﾚｽ表示ｸﾘｱ*/
			ClearAddrList(pSelf, i);
			/*ﾁｬﾈﾙｱﾄﾞﾚｽ設定ｸﾘｱ*/
			InitializeChannelAddr(i);
		}
		/*先頭ﾏｰｶON*/
		SetSelectMarker(pSelf, 0, BIT_ON);
		/*ﾁｬﾈﾙｱﾄﾞﾚｽ設定ｸﾘｱ*/
		setChannelAddrCount(0);
		setSelectedChannelAddr(0);
	}
	/*選択により、ﾎﾞﾀﾝ状態設定*/
	if (GRAPHDATA_ONE == wUnit) {
		bState1 = BIT_ON;
	}
	else {
		bState2 = BIT_ON;
	}
	/*ﾎﾞﾀﾝｵﾌﾞｼﾞｪｸﾄ取得*/
	pBtn1 = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnChannelAddrUnit1);
	if (NULL != pBtn1) {
		GButton_SetStatus(pBtn1, bState1);
	}
	pBtn2 = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnChannelAddrUnit2);
	if (NULL != pBtn2) {
		GButton_SetStatus(pBtn2, bState2);
	}
}

static void AddrInputOnRelease(void *pSelf)
{
	/****************************/
	/*	ｱﾄﾞﾚｽ入力				*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtChannelAddr);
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

#ifdef __cplusplus
};
#endif
