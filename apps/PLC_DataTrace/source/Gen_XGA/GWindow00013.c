#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00013.h"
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
static	char	gszDevStr[16] = {0};

/**************************************************************************/
/***	関数宣言													***/
/**************************************************************************/
static	void	Initialize_GWindow00013(void *pSelf);
static	void	AddrValOnRelease(void *pSelf);

static	void	GetAddrInfo(void *pSelf);
static	void	GetDevInfo(void *pSelf);
static	void	SetAddrInfo(void *pSelf);
static	void	SetDevInfo(void *pSelf);

static	void	IncDevVal(void *pSelf);
static	void	DecDevVal(void *pSelf);
static	void	SetDevVal(void *pSelf);

static	void	SetAddrVal(void *pSelf);

static	void	setDevAddr(WORD wVal)					{gwDevAddr = wVal;};
static	WORD	getDevAddr()							{return(gwDevAddr);};
static	void	setMaxAddr(WORD wVal)					{gwMaxAddr = wVal;};
static	WORD	getMaxAddr()							{return(gwMaxAddr);};
static	void	setDevStr(char *pszStr)
{
	memset(gszDevStr, '\0', sizeof(gszDevStr));
	strncpy(gszDevStr, pszStr, (sizeof(gszDevStr) - 1));
};
static	char*	getDevStr()								{return(gszDevStr);};

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00013.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowDevID = IDX_GWINDOW00013_GTEXTBOX00012;
static	WORD	gwWindowAddrID = IDX_GWINDOW00013_GTEXTBOX00011;

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00013_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00013_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00013_MessageProcedure,
	GWindow00013_CallBackMessageProcedure,
	GWindow00013_GetType,
	GWindow00013_GetID,
	GWindow00013_GetXPosition,
	GWindow00013_GetYPosition,
	GWindow00013_GetPosition,
	GWindow00013_GetWidth,
	GWindow00013_GetHeight,
	GWindow00013_GetSize,
	GWindow00013_SetBounds,
	GWindow00013_GetBounds,
	GWindow00013_CalcClientRect,
	GWindow00013_GetClientRect,
	GWindow00013_ClientToScreen,
	GWindow00013_GetStyle,
	GWindow00013_SetVisibleStatus,
	GWindow00013_GetVisibleStatus,
	GWindow00013_SetEnableStatus,
	GWindow00013_GetEnableStatus,
	GWindow00013_SetConsumableStatus,
	GWindow00013_GetConsumableStatus,
	GWindow00013_SetCaptionStatus,
	GWindow00013_GetCaptionStatus,
	GWindow00013_SetFocusStatus,
	GWindow00013_GetFocusStatus,
	GWindow00013_SetStyleStatus,
	GWindow00013_GetStyleStatus,
	GWindow00013_SetParent,
	GWindow00013_GetParent,
	GWindow00013_SetFocusInformation,
	GWindow00013_GetFocusInformation,
	GWindow00013_Create,
	GWindow00013_Delete,
	GWindow00013_ImportProperty,
	GWindow00013_ExportProperty,
	GWindow00013_Paint,
	GWindow00013_OnDraw,
	GWindow00013_OnNcDraw,
	GWindow00013_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00013_MouseMove,
	GWindow00013_OnMouseMove,
	GWindow00013_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00013_LButtonPress,
	GWindow00013_OnLButtonPress,
	GWindow00013_OnNcLButtonPress,
	GWindow00013_LButtonRelease,
	GWindow00013_OnLButtonRelease,
	GWindow00013_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00013_RButtonPress,
	GWindow00013_OnRButtonPress,
	GWindow00013_OnNcRButtonPress,
	GWindow00013_RButtonRelease,
	GWindow00013_OnRButtonRelease,
	GWindow00013_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00013_KeyPress,
	GWindow00013_KeyRelease,
	GWindow00013_SetFocus,
	GWindow00013_KillFocus,
	GWindow00013_Timer,
	GWindow00013_User,
	GWindow00013_Char,
	GWindow00013_Close,
	GWindow00013_DeleteChild,
	GWindow00013_SetMemorySpace,
	GWindow00013_GetMemorySpace,
	GWindow00013_SetDrawForceStatus,
	GWindow00013_GetDrawForceStatus,
	GWindow00013_SetRedrawStatus,
	GWindow00013_GetRedrawStatus,
	GWindow00013_ClearDrawStatus,
	GWindow00013_AddDirtyRect,
	GWindow00013_SetPrevTimerObject,
	GWindow00013_GetPrevTimerObject,
	GWindow00013_SetNextTimerObject,
	GWindow00013_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00013_AddDirtyRectLayer,
	GWindow00013_SetDrawForceStatusLayer,
	GWindow00013_GetDrawForceStatusLayer,
	GWindow00013_SetRedrawStatusLayer,
	GWindow00013_GetRedrawStatusLayer,
	GWindow00013_SetLayerID,
	GWindow00013_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00013_HoldImageData,
	GWindow00013_GetImageData,
	GWindow00013_CleanImageData,
	GWindow00013_Active,
	GWindow00013_OnActive,
	GWindow00013_SetActiveStatus,
	GWindow00013_GetActiveStatus,

	GWindow00013_OnCreate,
	GWindow00013_PreDelete,
	GWindow00013_PreKeyPress,
	GWindow00013_PreKeyRelease,
	GWindow00013_OnUser,
	GWindow00013_PrePress,
	GWindow00013_PreRelease,
	GWindow00013_PrePaint,
	GWindow00013_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00013_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00013_OnUpdateDB,
	GWindow00013_IsMousePointInBounds,

	GWindow00013_SetBackGroundDesign,
	GWindow00013_GetBackGroundDesign,
	GWindow00013_CreateChildren,
	GWindow00013_AddChild,
	GWindow00013_DeleteAllChildren,
	GWindow00013_GetChild,
	GWindow00013_GetChildList,
	GWindow00013_DrawChildren,
	GWindow00013_DrawBackGround,
	GWindow00013_SetActiveChild,
	GWindow00013_GetActiveChild,
	GWindow00013_EndModal,
	GWindow00013_AddBlinkControl,
	GWindow00013_RemoveBlinkControl,
	GWindow00013_AddScrollControl,
	GWindow00013_RemoveScrollControl,
	GWindow00013_SetPictureData,
	GWindow00013_GetPictureData,
	GWindow00013_GetPositionChild,
	GWindow00013_SetNoResponseBaseArea,
	GWindow00013_GetNoResponseBaseArea,
	GWindow00013_SetReleaseType,
	GWindow00013_GetReleaseType,
	GWindow00013_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00013_VMT *GWGetGWindow00013VMT( void )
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
 *	<Explanation>	:	GWindow00013オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00013* GWNewGWindow00013( void )
{
	unsigned char ucType,ucPlane;
	GWindow00013 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00013*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00013));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00013) );
	GWInitGWindow00013( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00013* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00013オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00013( GWindow00013* pSelf )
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
GClassMP( GWindow00013 )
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
GBaseWindow* GWindow00013_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00013*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00013 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00013_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00013_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00013*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00013(pSelf);

	return TRUE;
}


long GWindow00013_GButton00000OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00013_GButton00001OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00013_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00013_GButton00004OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00004OnRelease)

	/*ﾃﾞﾊﾞｲｽ名ｲﾝｸﾘﾒﾝﾄ*/
	IncDevVal(pSelf);

	return TRUE;
}

long GWindow00013_GButton00005OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00005OnRelease)

	/*ﾃﾞﾊﾞｲｽ名ﾃﾞｸﾘﾒﾝﾄ*/
	DecDevVal(pSelf);

	return TRUE;
}

long GWindow00013_GButton00006OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00006OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00013_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00013_GButton00007OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GButton00007OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00013_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00013_GTextBox00011OnRelease(GWindow00013 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GTextBox00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_GTextBox00011OnRelease)

	/*ｱﾄﾞﾚｽ入力欄ｸﾘｯｸ*/
	AddrValOnRelease(pSelf);

	return TRUE;
}

void GWindow00013_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00013_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00013_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00013(void *pSelf)
{
	/*ﾃﾞﾊﾞｲｽ情報取得*/
	GetAddrInfo(pSelf);
	GetDevInfo(pSelf);
	/*ﾃﾞﾊﾞｲｽ情報表示*/
	SetDevVal(pSelf);
	SetAddrVal(pSelf);
}

static	void	AddrValOnRelease(void *pSelf)
{
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowAddrID);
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
					(float)0					/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		WORD	wVal = (WORD)getNumInputVal();
		/*入力値を保存*/
		setDevAddr(wVal);
		/*入力値を共有ﾒﾓﾘに保存*/
		SetAddrInfo(pSelf);
		/*ｱﾄﾞﾚｽ表示*/
		SetAddrVal(pSelf);
	}
}

static	void	GetAddrInfo(void *pSelf)
{
	WORD		wDevAddr = 0;
	/*制御するｱﾄﾞﾚｽを取得する*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMDEVADDR, 1, (short*)&wDevAddr);		/*設定値*/
	setDevAddr(wDevAddr);
}

static	void	GetDevInfo(void *pSelf)
{
	char		szDevStr[32] = {0};
	WORD		wMaxAddr = 0;
	/*制御するﾃﾞﾊﾞｲｽ名を取得する*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMDEVNAME, 5, (short*)szDevStr);
	setDevStr(szDevStr);
	/*制御するﾃﾞﾊﾞｲｽの最大ｱﾄﾞﾚｽを取得する*/
	VLA_EvntRead(SMEM_OM_SYS, AD_DMMONJPMAX, 1, (short*)&wMaxAddr);		/*最大値*/
	setMaxAddr(wMaxAddr);
}

static	void	SetAddrInfo(void *pSelf)
{
	WORD		wDevAddr = getDevAddr();
	/*制御するｱﾄﾞﾚｽを共有ﾒﾓﾘに保存する*/
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMDEVADDR, 1, (short*)&wDevAddr);
}

static	void	SetDevInfo(void *pSelf)
{
	char		szDevStr[32] = {0};
	/*制御するﾃﾞﾊﾞｲｽ名を取得する*/
	strcpy(szDevStr, getDevStr());
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMDEVNAME, 5, (short*)szDevStr);
}

static	void	IncDevVal(void *pSelf)
{
	/*ﾃﾞﾊﾞｲｽ名ｲﾝｸﾘﾒﾝﾄ*/
	DMONFUNCOnEvent((unsigned long)DMN_CHWN_UP);
	/*設定値取得*/
	GetDevInfo(pSelf);
	/*設定値表示*/
	SetDevVal(pSelf);
}

static	void	DecDevVal(void *pSelf)
{
	/*ﾃﾞﾊﾞｲｽ名ﾃﾞｸﾘﾒﾝﾄ*/
	DMONFUNCOnEvent((unsigned long)DMN_CHWN_DOWN);
	/*設定値取得*/
	GetDevInfo(pSelf);
	/*設定値表示*/
	SetDevVal(pSelf);
}

static	void	SetDevVal(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowDevID);
	if (NULL != pText) {
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, getDevStr(), -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ｱﾄﾞﾚｽ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static	void	SetAddrVal(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwWindowAddrID);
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
	}
}

#ifdef __cplusplus
};
#endif

