#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00012.h"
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
static	void	Initialize_GWindow00012(void *pSelf);
static	void	SetModeColor(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00012.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowBtnID[DEVMON_MODE_MAX] =
												{
													IDX_GWINDOW00012_GBUTTON00005,
													IDX_GWINDOW00012_GBUTTON00006,
													IDX_GWINDOW00012_GBUTTON00007,
												};
#define	DEVMON_RUN_BUTTON_INDEX			(0)
#define	DEVMON_MONITOR_BUTTON_INDEX		(1)
#define	DEVMON_PROGRAM_BUTTON_INDEX		(2)

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00012_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00012_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00012_MessageProcedure,
	GWindow00012_CallBackMessageProcedure,
	GWindow00012_GetType,
	GWindow00012_GetID,
	GWindow00012_GetXPosition,
	GWindow00012_GetYPosition,
	GWindow00012_GetPosition,
	GWindow00012_GetWidth,
	GWindow00012_GetHeight,
	GWindow00012_GetSize,
	GWindow00012_SetBounds,
	GWindow00012_GetBounds,
	GWindow00012_CalcClientRect,
	GWindow00012_GetClientRect,
	GWindow00012_ClientToScreen,
	GWindow00012_GetStyle,
	GWindow00012_SetVisibleStatus,
	GWindow00012_GetVisibleStatus,
	GWindow00012_SetEnableStatus,
	GWindow00012_GetEnableStatus,
	GWindow00012_SetConsumableStatus,
	GWindow00012_GetConsumableStatus,
	GWindow00012_SetCaptionStatus,
	GWindow00012_GetCaptionStatus,
	GWindow00012_SetFocusStatus,
	GWindow00012_GetFocusStatus,
	GWindow00012_SetStyleStatus,
	GWindow00012_GetStyleStatus,
	GWindow00012_SetParent,
	GWindow00012_GetParent,
	GWindow00012_SetFocusInformation,
	GWindow00012_GetFocusInformation,
	GWindow00012_Create,
	GWindow00012_Delete,
	GWindow00012_ImportProperty,
	GWindow00012_ExportProperty,
	GWindow00012_Paint,
	GWindow00012_OnDraw,
	GWindow00012_OnNcDraw,
	GWindow00012_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00012_MouseMove,
	GWindow00012_OnMouseMove,
	GWindow00012_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00012_LButtonPress,
	GWindow00012_OnLButtonPress,
	GWindow00012_OnNcLButtonPress,
	GWindow00012_LButtonRelease,
	GWindow00012_OnLButtonRelease,
	GWindow00012_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00012_RButtonPress,
	GWindow00012_OnRButtonPress,
	GWindow00012_OnNcRButtonPress,
	GWindow00012_RButtonRelease,
	GWindow00012_OnRButtonRelease,
	GWindow00012_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00012_KeyPress,
	GWindow00012_KeyRelease,
	GWindow00012_SetFocus,
	GWindow00012_KillFocus,
	GWindow00012_Timer,
	GWindow00012_User,
	GWindow00012_Char,
	GWindow00012_Close,
	GWindow00012_DeleteChild,
	GWindow00012_SetMemorySpace,
	GWindow00012_GetMemorySpace,
	GWindow00012_SetDrawForceStatus,
	GWindow00012_GetDrawForceStatus,
	GWindow00012_SetRedrawStatus,
	GWindow00012_GetRedrawStatus,
	GWindow00012_ClearDrawStatus,
	GWindow00012_AddDirtyRect,
	GWindow00012_SetPrevTimerObject,
	GWindow00012_GetPrevTimerObject,
	GWindow00012_SetNextTimerObject,
	GWindow00012_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00012_AddDirtyRectLayer,
	GWindow00012_SetDrawForceStatusLayer,
	GWindow00012_GetDrawForceStatusLayer,
	GWindow00012_SetRedrawStatusLayer,
	GWindow00012_GetRedrawStatusLayer,
	GWindow00012_SetLayerID,
	GWindow00012_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00012_HoldImageData,
	GWindow00012_GetImageData,
	GWindow00012_CleanImageData,
	GWindow00012_Active,
	GWindow00012_OnActive,
	GWindow00012_SetActiveStatus,
	GWindow00012_GetActiveStatus,

	GWindow00012_OnCreate,
	GWindow00012_PreDelete,
	GWindow00012_PreKeyPress,
	GWindow00012_PreKeyRelease,
	GWindow00012_OnUser,
	GWindow00012_PrePress,
	GWindow00012_PreRelease,
	GWindow00012_PrePaint,
	GWindow00012_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00012_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00012_OnUpdateDB,
	GWindow00012_IsMousePointInBounds,

	GWindow00012_SetBackGroundDesign,
	GWindow00012_GetBackGroundDesign,
	GWindow00012_CreateChildren,
	GWindow00012_AddChild,
	GWindow00012_DeleteAllChildren,
	GWindow00012_GetChild,
	GWindow00012_GetChildList,
	GWindow00012_DrawChildren,
	GWindow00012_DrawBackGround,
	GWindow00012_SetActiveChild,
	GWindow00012_GetActiveChild,
	GWindow00012_EndModal,
	GWindow00012_AddBlinkControl,
	GWindow00012_RemoveBlinkControl,
	GWindow00012_AddScrollControl,
	GWindow00012_RemoveScrollControl,
	GWindow00012_SetPictureData,
	GWindow00012_GetPictureData,
	GWindow00012_GetPositionChild,
	GWindow00012_SetNoResponseBaseArea,
	GWindow00012_GetNoResponseBaseArea,
	GWindow00012_SetReleaseType,
	GWindow00012_GetReleaseType,
	GWindow00012_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00012_VMT *GWGetGWindow00012VMT( void )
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
 *	<Explanation>	:	GWindow00012オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00012* GWNewGWindow00012( void )
{
	unsigned char ucType,ucPlane;
	GWindow00012 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00012*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00012));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00012) );
	GWInitGWindow00012( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00012* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00012オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00012( GWindow00012* pSelf )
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
GClassMP( GWindow00012 )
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
GBaseWindow* GWindow00012_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00012*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00012 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00012_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00012_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00012*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00012(pSelf);

	return TRUE;
}


long GWindow00012_GButton00000OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00012_GButton00001OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00012_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00012_GButton00004OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00004OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00012_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00012_GButton00005OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00005OnRelease)

	/*RUNﾎﾞﾀﾝ押下*/
	ModeChangeBtnOnRelease(pSelf, DEVMON_MODE_RUN);
	/*状態表示更新*/
	SetModeColor(pSelf);

	return TRUE;
}

long GWindow00012_GButton00006OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00006OnRelease)

	/*MONITORﾎﾞﾀﾝ押下*/
	ModeChangeBtnOnRelease(pSelf, DEVMON_MODE_MONITOR);
	/*状態表示更新*/
	SetModeColor(pSelf);

	return TRUE;
}

long GWindow00012_GButton00007OnRelease(GWindow00012 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_GButton00007OnRelease)

	/*PROGRAMﾎﾞﾀﾝ押下*/
	ModeChangeBtnOnRelease(pSelf, DEVMON_MODE_PROGRAM);
	/*状態表示更新*/
	SetModeColor(pSelf);

	return TRUE;
}

void GWindow00012_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_OnCreate)

	WORD		wMode = 0;
	GButton*	pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf;		/* ﾓﾆﾀ情報ﾎﾟｲﾝﾀ */
	
	/* NJｼﾘｰｽﾞ対応 START[2010.02.23 adachi] */
	/* ﾎｽﾄ情報の取得 */
	pDmInf = pDmonConf->uf_wk;
	/* ﾎｽﾄがNJの場合、MONITORﾎﾞﾀﾝを禁止（非表示＆不許可）する。 */	
	if ( pDmInf->nPlcType == OMPLC_NJ1 ){
		pCtrl = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowBtnID[DEVMON_MONITOR_BUTTON_INDEX]);
		if (NULL != pCtrl) {
			/* 表示設定 */
			GButton_SetVisibleStatus(pCtrl, FALSE);
			/* 許可設定 */
			GButton_SetEnableStatus(pCtrl, FALSE);
		}
	}
	/* NJｼﾘｰｽﾞ対応 END[2010.02.23 adachi] */
	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00012_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00012_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00012(void *pSelf)
{
	SetModeColor(pSelf);
}

static	void	SetModeColor(void *pSelf)
{
	WORD		wMode = 0;
	GButton*	pCtrl = NULL;
	/*ﾒﾓﾘから、設定ﾓｰﾄﾞの値取得*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMPLCMODE, 1, (short *)&wMode);
	/*ﾎﾞﾀﾝ状態設定*/
	for (WORD i = 0; i < DEVMON_MODE_MAX; i++) {
		/*ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = (GButton*)GetMyVmt->GetChildAt(pSelf, gwWindowBtnID[i]);
		if (NULL != pCtrl) {
			/*状態決定*/
			BOOL	bState = FALSE;	/*初期表示色:OFF*/
			if (wMode == i) {
				bState = TRUE;		/*現在ﾓｰﾄﾞ:ON*/
			}
			/*色設定*/
			GButton_SetStatus(pCtrl, bState);
		}
	}
}

#ifdef __cplusplus
};
#endif

