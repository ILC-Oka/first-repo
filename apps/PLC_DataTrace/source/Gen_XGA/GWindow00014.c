#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00014.h"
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
/***	変数定義														***/
/**************************************************************************/
static	WORD	gwDevAddr = 0;
static	WORD	gwMaxAddr = 0;

/**************************************************************************/
/***	関数宣言														***/
/**************************************************************************/
static	void	Initialize_GWindow00014(void *pSelf);
static	void	IncJumpVal(void *pSelf);
static	void	DecJumpVal(void *pSelf);
static	void	SetJumpVal(void *pSelf);
static	void	JumpInputOnRelease(void *pSelf);

static	void	setDevAddr(WORD wVal)					{gwDevAddr = wVal;};
static	WORD	getDevAddr()							{return(gwDevAddr);};
static	void	setMaxAddr(WORD wVal)					{gwMaxAddr = wVal;};
static	WORD	getMaxAddr()							{return(gwMaxAddr);};

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00014.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowJumpValueID = IDX_GWINDOW00014_GTEXTBOX00009;

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00014_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00014_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00014_MessageProcedure,
	GWindow00014_CallBackMessageProcedure,
	GWindow00014_GetType,
	GWindow00014_GetID,
	GWindow00014_GetXPosition,
	GWindow00014_GetYPosition,
	GWindow00014_GetPosition,
	GWindow00014_GetWidth,
	GWindow00014_GetHeight,
	GWindow00014_GetSize,
	GWindow00014_SetBounds,
	GWindow00014_GetBounds,
	GWindow00014_CalcClientRect,
	GWindow00014_GetClientRect,
	GWindow00014_ClientToScreen,
	GWindow00014_GetStyle,
	GWindow00014_SetVisibleStatus,
	GWindow00014_GetVisibleStatus,
	GWindow00014_SetEnableStatus,
	GWindow00014_GetEnableStatus,
	GWindow00014_SetConsumableStatus,
	GWindow00014_GetConsumableStatus,
	GWindow00014_SetCaptionStatus,
	GWindow00014_GetCaptionStatus,
	GWindow00014_SetFocusStatus,
	GWindow00014_GetFocusStatus,
	GWindow00014_SetStyleStatus,
	GWindow00014_GetStyleStatus,
	GWindow00014_SetParent,
	GWindow00014_GetParent,
	GWindow00014_SetFocusInformation,
	GWindow00014_GetFocusInformation,
	GWindow00014_Create,
	GWindow00014_Delete,
	GWindow00014_ImportProperty,
	GWindow00014_ExportProperty,
	GWindow00014_Paint,
	GWindow00014_OnDraw,
	GWindow00014_OnNcDraw,
	GWindow00014_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00014_MouseMove,
	GWindow00014_OnMouseMove,
	GWindow00014_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00014_LButtonPress,
	GWindow00014_OnLButtonPress,
	GWindow00014_OnNcLButtonPress,
	GWindow00014_LButtonRelease,
	GWindow00014_OnLButtonRelease,
	GWindow00014_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00014_RButtonPress,
	GWindow00014_OnRButtonPress,
	GWindow00014_OnNcRButtonPress,
	GWindow00014_RButtonRelease,
	GWindow00014_OnRButtonRelease,
	GWindow00014_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00014_KeyPress,
	GWindow00014_KeyRelease,
	GWindow00014_SetFocus,
	GWindow00014_KillFocus,
	GWindow00014_Timer,
	GWindow00014_User,
	GWindow00014_Char,
	GWindow00014_Close,
	GWindow00014_DeleteChild,
	GWindow00014_SetMemorySpace,
	GWindow00014_GetMemorySpace,
	GWindow00014_SetDrawForceStatus,
	GWindow00014_GetDrawForceStatus,
	GWindow00014_SetRedrawStatus,
	GWindow00014_GetRedrawStatus,
	GWindow00014_ClearDrawStatus,
	GWindow00014_AddDirtyRect,
	GWindow00014_SetPrevTimerObject,
	GWindow00014_GetPrevTimerObject,
	GWindow00014_SetNextTimerObject,
	GWindow00014_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00014_AddDirtyRectLayer,
	GWindow00014_SetDrawForceStatusLayer,
	GWindow00014_GetDrawForceStatusLayer,
	GWindow00014_SetRedrawStatusLayer,
	GWindow00014_GetRedrawStatusLayer,
	GWindow00014_SetLayerID,
	GWindow00014_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00014_HoldImageData,
	GWindow00014_GetImageData,
	GWindow00014_CleanImageData,
	GWindow00014_Active,
	GWindow00014_OnActive,
	GWindow00014_SetActiveStatus,
	GWindow00014_GetActiveStatus,

	GWindow00014_OnCreate,
	GWindow00014_PreDelete,
	GWindow00014_PreKeyPress,
	GWindow00014_PreKeyRelease,
	GWindow00014_OnUser,
	GWindow00014_PrePress,
	GWindow00014_PreRelease,
	GWindow00014_PrePaint,
	GWindow00014_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00014_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00014_OnUpdateDB,
	GWindow00014_IsMousePointInBounds,

	GWindow00014_SetBackGroundDesign,
	GWindow00014_GetBackGroundDesign,
	GWindow00014_CreateChildren,
	GWindow00014_AddChild,
	GWindow00014_DeleteAllChildren,
	GWindow00014_GetChild,
	GWindow00014_GetChildList,
	GWindow00014_DrawChildren,
	GWindow00014_DrawBackGround,
	GWindow00014_SetActiveChild,
	GWindow00014_GetActiveChild,
	GWindow00014_EndModal,
	GWindow00014_AddBlinkControl,
	GWindow00014_RemoveBlinkControl,
	GWindow00014_AddScrollControl,
	GWindow00014_RemoveScrollControl,
	GWindow00014_SetPictureData,
	GWindow00014_GetPictureData,
	GWindow00014_GetPositionChild,
	GWindow00014_SetNoResponseBaseArea,
	GWindow00014_GetNoResponseBaseArea,
	GWindow00014_SetReleaseType,
	GWindow00014_GetReleaseType,
	GWindow00014_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00014_VMT *GWGetGWindow00014VMT( void )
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
 *	<Explanation>	:	GWindow00014オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00014* GWNewGWindow00014( void )
{
	unsigned char ucType,ucPlane;
	GWindow00014 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00014*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00014));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00014) );
	GWInitGWindow00014( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00014* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00014オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00014( GWindow00014* pSelf )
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
GClassMP( GWindow00014 )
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
GBaseWindow* GWindow00014_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00014*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00014 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00014_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00014_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00014*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00014(pSelf);

	return TRUE;
}


long GWindow00014_GButton00000OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00014_GButton00001OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00014_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00014_GButton00004OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00004OnRelease)

	/*設定値ﾃﾞｸﾘﾒﾝﾄ*/
	DecJumpVal(pSelf);

	return TRUE;
}

long GWindow00014_GButton00005OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00005OnRelease)

	/*設定値ｲﾝｸﾘﾒﾝﾄ*/
	IncJumpVal(pSelf);

	return TRUE;
}

long GWindow00014_GButton00006OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00006OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00014_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00014_GButton00007OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GButton00007OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00014_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

void GWindow00014_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00014_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

long GWindow00014_GTextBox00009OnRelease(GWindow00014 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GTextBox00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00014_GTextBox00009OnRelease)

	/*入力欄ｸﾘｯｸ*/
	JumpInputOnRelease(pSelf);

	return TRUE;
}
/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00014(void *pSelf)
{
	WORD		wDevAddr = 0, wMaxAddr = 0;
	/*制御する値を取得する*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMDEVADDR, 1, (short*)&wDevAddr);		/*設定値*/
	setDevAddr(wDevAddr);
	VLA_EvntRead(SMEM_OM_SYS, AD_DMMONJPMAX, 1, (short*)&wMaxAddr);		/*最大値*/
	setMaxAddr(wMaxAddr);
	/*値表示*/
	SetJumpVal(pSelf);
}

static	void	IncJumpVal(void *pSelf)
{
	if (getMaxAddr() >= getDevAddr() + DMON_100CNT_X) {
		setDevAddr(getDevAddr() + DMON_100CNT_X);
		/*値表示*/
		SetJumpVal(pSelf);
	}
}

static	void	DecJumpVal(void *pSelf)
{
	if (0 < getDevAddr()) {
		if (0 > (getDevAddr() - DMON_100CNT_X)) {
			setDevAddr(0);
		}
		else {
			setDevAddr(getDevAddr() - DMON_100CNT_X);
		}
		/*値表示*/
		SetJumpVal(pSelf);
	}
}

static	void	SetJumpVal(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowJumpValueID);
	if (NULL != pText) {
		WORD		wDevAddr = getDevAddr();
		/*ｱﾄﾞﾚｽ文字列編集*/
		sprintf(szWork, "%d", wDevAddr);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
		/*共有ﾒﾓﾘに設定値保存*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMDEVADDR, 1, (short*)&wDevAddr);
	}
}

static	void	JumpInputOnRelease(void *pSelf)
{
	/****************************/
	/*	ｱﾄﾞﾚｽ入力				*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowJumpValueID);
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
					(float)getDevAddr(),		/*現在値設定*/
					(float)getMaxAddr(),		/*最大値設定*/
					(float)ADDR_INPUT_MIN		/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		WORD	wVal = (WORD)getNumInputVal();
		/*入力値をｱﾄﾞﾚｽに設定*/
		setDevAddr(wVal);
		/*ｱﾄﾞﾚｽ表示*/
		SetJumpVal(pSelf);
	}
}

#ifdef __cplusplus
};
#endif

