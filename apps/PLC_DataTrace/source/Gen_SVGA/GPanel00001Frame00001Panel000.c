#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GPanel00001Frame00001Panel000.h"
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

#include "GPanel00001Frame00001Panel000.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwPanelSTxtTriggerAddrKind		= IDX_GPANEL00001FRAME00001PANEL000_GSTATICTEXT00246;
static	WORD	gwPanelTxtTriggerAddr			= IDX_GPANEL00001FRAME00001PANEL000_GTEXTBOX00010;
static	WORD	gwPanelTxtTriggerAddrBit		= IDX_GPANEL00001FRAME00001PANEL000_GTEXTBOX00011;
static	WORD	gwPanelListTriggerEdge			= IDX_GPANEL00001FRAME00001PANEL000_GLIST00013;
static	WORD	gwPanelSTxtTriggerDelay			= IDX_GPANEL00001FRAME00001PANEL000_GTEXTBOX00016;

static	WORD	gwPanelBtnSamplingFix			= IDX_GPANEL00001FRAME00001PANEL000_GBUTTON00020;
static	WORD	gwPanelBtnSamplingCycle			= IDX_GPANEL00001FRAME00001PANEL000_GBUTTON00021;
static	WORD	gwPanelTxtSamplingTime			= IDX_GPANEL00001FRAME00001PANEL000_GTEXTBOX00024;
static	WORD	gwPanelLblSamplingTimeUnit		= IDX_GPANEL00001FRAME00001PANEL000_GLABEL00025;

static	WORD	gwPanelLblStartSettingTitle		= IDX_GPANEL00001FRAME00001PANEL000_GLABEL00389;
static	WORD	gwPanelSTxtStartSetting			= IDX_GPANEL00001FRAME00001PANEL000_GSTATICTEXT00390;
static	WORD	gwPanelStrIDStartSetting[]		=
													{
														ID_STRING00028,		/*停止*/
														ID_STRING00224,		/*動作開始*/
													};

static	WORD	gwPanelStrIDEdgeUp				= ID_STRING00188;
static	WORD	gwPanelStrIDEdgeDown			= ID_STRING00189;

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
void Initialize_GPanel00001Frame00001Panel000(void *pSelf);
static void SetSampKind(void *pSelf, WORD wKind);
static void SetTriggerAddrKind(void *pSelf, WORD wKind);
static void SetTriggerAddr(void *pSelf);
static void SetTriggerBit(void *pSelf);
static void SetInputTriggerDelay(void *pSelf);

static void TriggerEdgeListOnRelease(void *pSelf);
static void TriggerAddrOnRelease(void *pSelf);
static void TriggerBitOnRelease(void *pSelf);
static void DelayOnRelease(void *pSelf);
static void SamplingOnRelease(void *pSelf);

static void SetStartSetting(void *pSelf);

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00001Frame00001Panel000_VMT, pSelf)


//{{FUNCTION_TABLE_TABLE
static const GPanel00001Frame00001Panel000_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001Frame00001Panel000_MessageProcedure,
	GPanel00001Frame00001Panel000_CallBackMessageProcedure,
	GPanel00001Frame00001Panel000_GetType,
	GPanel00001Frame00001Panel000_GetID,
	GPanel00001Frame00001Panel000_GetXPosition,
	GPanel00001Frame00001Panel000_GetYPosition,
	GPanel00001Frame00001Panel000_GetPosition,
	GPanel00001Frame00001Panel000_GetWidth,
	GPanel00001Frame00001Panel000_GetHeight,
	GPanel00001Frame00001Panel000_GetSize,
	GPanel00001Frame00001Panel000_SetBounds,
	GPanel00001Frame00001Panel000_GetBounds,
	GPanel00001Frame00001Panel000_CalcClientRect,
	GPanel00001Frame00001Panel000_GetClientRect,
	GPanel00001Frame00001Panel000_ClientToScreen,
	GPanel00001Frame00001Panel000_GetStyle,
	GPanel00001Frame00001Panel000_SetVisibleStatus,
	GPanel00001Frame00001Panel000_GetVisibleStatus,
	GPanel00001Frame00001Panel000_SetEnableStatus,
	GPanel00001Frame00001Panel000_GetEnableStatus,
	GPanel00001Frame00001Panel000_SetConsumableStatus,
	GPanel00001Frame00001Panel000_GetConsumableStatus,
	GPanel00001Frame00001Panel000_SetCaptionStatus,
	GPanel00001Frame00001Panel000_GetCaptionStatus,
	GPanel00001Frame00001Panel000_SetFocusStatus,
	GPanel00001Frame00001Panel000_GetFocusStatus,
	GPanel00001Frame00001Panel000_SetStyleStatus,
	GPanel00001Frame00001Panel000_GetStyleStatus,
	GPanel00001Frame00001Panel000_SetParent,
	GPanel00001Frame00001Panel000_GetParent,
	GPanel00001Frame00001Panel000_SetFocusInformation,
	GPanel00001Frame00001Panel000_GetFocusInformation,
	GPanel00001Frame00001Panel000_Create,
	GPanel00001Frame00001Panel000_Delete,
	GPanel00001Frame00001Panel000_ImportProperty,
	GPanel00001Frame00001Panel000_ExportProperty,
	GPanel00001Frame00001Panel000_Paint,
	GPanel00001Frame00001Panel000_OnDraw,
	GPanel00001Frame00001Panel000_OnNcDraw,
	GPanel00001Frame00001Panel000_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001Frame00001Panel000_MouseMove,
	GPanel00001Frame00001Panel000_OnMouseMove,
	GPanel00001Frame00001Panel000_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001Frame00001Panel000_LButtonPress,
	GPanel00001Frame00001Panel000_OnLButtonPress,
	GPanel00001Frame00001Panel000_OnNcLButtonPress,
	GPanel00001Frame00001Panel000_LButtonRelease,
	GPanel00001Frame00001Panel000_OnLButtonRelease,
	GPanel00001Frame00001Panel000_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001Frame00001Panel000_RButtonPress,
	GPanel00001Frame00001Panel000_OnRButtonPress,
	GPanel00001Frame00001Panel000_OnNcRButtonPress,
	GPanel00001Frame00001Panel000_RButtonRelease,
	GPanel00001Frame00001Panel000_OnRButtonRelease,
	GPanel00001Frame00001Panel000_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001Frame00001Panel000_KeyPress,
	GPanel00001Frame00001Panel000_KeyRelease,
	GPanel00001Frame00001Panel000_SetFocus,
	GPanel00001Frame00001Panel000_KillFocus,
	GPanel00001Frame00001Panel000_Timer,
	GPanel00001Frame00001Panel000_User,
	GPanel00001Frame00001Panel000_Char,
	GPanel00001Frame00001Panel000_Close,
	GPanel00001Frame00001Panel000_DeleteChild,
	GPanel00001Frame00001Panel000_SetMemorySpace,
	GPanel00001Frame00001Panel000_GetMemorySpace,
	GPanel00001Frame00001Panel000_SetDrawForceStatus,
	GPanel00001Frame00001Panel000_GetDrawForceStatus,
	GPanel00001Frame00001Panel000_SetRedrawStatus,
	GPanel00001Frame00001Panel000_GetRedrawStatus,
	GPanel00001Frame00001Panel000_ClearDrawStatus,
	GPanel00001Frame00001Panel000_AddDirtyRect,
	GPanel00001Frame00001Panel000_SetPrevTimerObject,
	GPanel00001Frame00001Panel000_GetPrevTimerObject,
	GPanel00001Frame00001Panel000_SetNextTimerObject,
	GPanel00001Frame00001Panel000_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001Frame00001Panel000_AddDirtyRectLayer,
	GPanel00001Frame00001Panel000_SetDrawForceStatusLayer,
	GPanel00001Frame00001Panel000_GetDrawForceStatusLayer,
	GPanel00001Frame00001Panel000_SetRedrawStatusLayer,
	GPanel00001Frame00001Panel000_GetRedrawStatusLayer,
	GPanel00001Frame00001Panel000_SetLayerID,
	GPanel00001Frame00001Panel000_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001Frame00001Panel000_HoldImageData,
	GPanel00001Frame00001Panel000_GetImageData,
	GPanel00001Frame00001Panel000_CleanImageData,
	GPanel00001Frame00001Panel000_Active,
	GPanel00001Frame00001Panel000_OnActive,
	GPanel00001Frame00001Panel000_SetActiveStatus,
	GPanel00001Frame00001Panel000_GetActiveStatus,

	GPanel00001Frame00001Panel000_OnCreate,
	GPanel00001Frame00001Panel000_PreDelete,
	GPanel00001Frame00001Panel000_PreKeyPress,
	GPanel00001Frame00001Panel000_PreKeyRelease,
	GPanel00001Frame00001Panel000_OnUser,
	GPanel00001Frame00001Panel000_PrePress,
	GPanel00001Frame00001Panel000_PreRelease,
	GPanel00001Frame00001Panel000_PrePaint,
	GPanel00001Frame00001Panel000_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001Frame00001Panel000_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001Frame00001Panel000_OnUpdateDB,
	GPanel00001Frame00001Panel000_IsMousePointInBounds,

	GPanel00001Frame00001Panel000_SetBackGroundDesign,
	GPanel00001Frame00001Panel000_GetBackGroundDesign,
	GPanel00001Frame00001Panel000_CreateChildren,
	GPanel00001Frame00001Panel000_AddChild,
	GPanel00001Frame00001Panel000_DeleteAllChildren,
	GPanel00001Frame00001Panel000_GetChild,
	GPanel00001Frame00001Panel000_GetChildList,
	GPanel00001Frame00001Panel000_DrawChildren,
	GPanel00001Frame00001Panel000_DrawBackGround,
	GPanel00001Frame00001Panel000_SetActiveChild,
	GPanel00001Frame00001Panel000_GetActiveChild,
	GPanel00001Frame00001Panel000_EndModal,
	GPanel00001Frame00001Panel000_AddBlinkControl,
	GPanel00001Frame00001Panel000_RemoveBlinkControl,
	GPanel00001Frame00001Panel000_AddScrollControl,
	GPanel00001Frame00001Panel000_RemoveScrollControl,
	GPanel00001Frame00001Panel000_SetPictureData,
	GPanel00001Frame00001Panel000_GetPictureData,
	GPanel00001Frame00001Panel000_GetPositionChild,
	GPanel00001Frame00001Panel000_SetNoResponseBaseArea,
	GPanel00001Frame00001Panel000_GetNoResponseBaseArea,
	GPanel00001Frame00001Panel000_SetReleaseType,
	GPanel00001Frame00001Panel000_GetReleaseType,
	GPanel00001Frame00001Panel000_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001Frame00001Panel000_VMT *GWGetGPanel00001Frame00001Panel000VMT( void )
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
 *	<Explanation>	:	GPanel00001Frame00001Panel000オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001Frame00001Panel000* GWNewGPanel00001Frame00001Panel000( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001Frame00001Panel000 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001Frame00001Panel000*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001Frame00001Panel000));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001Frame00001Panel000) );
	GWInitGPanel00001Frame00001Panel000( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel000* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00001Frame00001Panel000オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001Frame00001Panel000( GPanel00001Frame00001Panel000* pSelf )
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
GClassMP( GPanel00001Frame00001Panel000 )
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
GBaseWindow* GPanel00001Frame00001Panel000_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00001Frame00001Panel000*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00001Frame00001Panel000 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00001Frame00001Panel000_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001Frame00001Panel000_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GPanel00001Frame00001Panel000*)pSelf)->m_pObjectTable[i] = pChild;
	}

	/*初期表示処理*/
	Initialize_GPanel00001Frame00001Panel000(pSelf);

	return TRUE;
}


long GPanel00001Frame00001Panel000_GButton00007OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00007OnRelease)

	SetTriggerAddrKind(pSelf, ADDR_DEC);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GButton00008OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00008OnRelease)

	SetTriggerAddrKind(pSelf, ADDR_INC);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GButton00020OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00020OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00020OnRelease)

	SetSampKind(pSelf, SAMPKIND_FIXED);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GButton00021OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00021OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GButton00021OnRelease)

	SetSampKind(pSelf, SAMPKIND_CYCLE);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GList00013OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GList00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GList00013OnRelease)

	TriggerEdgeListOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GTextBox00010OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00010OnRelease)

	TriggerAddrOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GTextBox00011OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00011OnRelease)

	TriggerBitOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GTextBox00016OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00016OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00016OnRelease)

	DelayOnRelease(pSelf);

	return TRUE;
}

long GPanel00001Frame00001Panel000_GTextBox00024OnRelease(GPanel00001Frame00001Panel000 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00024OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00001Frame00001Panel000_GTextBox00024OnRelease)

	SamplingOnRelease(pSelf);

	return TRUE;
}

/**************************************************************************/
/***																	***/
/***	以降、各ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/

void Initialize_GPanel00001Frame00001Panel000(void *pSelf)
{
	GStaticText		*pSText = NULL;
	GTextBox		*pText = NULL;
	GList			*pList = NULL;
	/*ﾃﾞﾌｫﾙﾄに設定*/
	InitializeWorkAddr();
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝのﾄﾘｶﾞ設定取得*/
	CopySelectedTriggerAddr();
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtTriggerAddrKind);
	if (NULL != pSText) {
		/*ﾄﾘｶﾞｱﾄﾞﾚｽ文字列設定*/
		GStaticText_SetStringID(pSText, getAddrKindStrID());
	}
	/*変数種別初期化*/
	SetTriggerAddrKind(pSelf, ADDR_NONE);
	/*ｱﾄﾞﾚｽ表示*/
	SetTriggerAddr(pSelf);
	/*ﾋﾞｯﾄ位置表示*/
	SetTriggerBit(pSelf);
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListTriggerEdge);
	if (NULL != pList) {
		/*ｴｯｼﾞ選択文字列取得(立上り)文字列設定*/
		GList_AddString(pList, GRCLoadString(gwPanelStrIDEdgeUp));
		/*ｴｯｼﾞ選択文字列取得(立上り)文字列設定*/
		GList_AddString(pList, GRCLoadString(gwPanelStrIDEdgeDown));
		/*ｴｯｼﾞﾃﾞｰﾀ選択行設定*/
		GList_SetCurrentSelect(pList, (long)getTriggerEdge());
		/*ﾘｽﾄのｽｸﾛｰﾙﾊﾞｰ非表示*/
		GList_SetVisibleScrollBarStatus(pList, FALSE);
	}
	/*ﾃﾞｨﾚｲ表示*/
	SetInputTriggerDelay(pSelf);
	/*ｻﾝﾌﾟﾘﾝｸﾞ設定*/
	SetSampKind(pSelf, SAMPKIND_MAX);
	/*運転開始時の動作設定表示初期化*/
	SetStartSetting(pSelf);
}

static void SetSampKind(void *pSelf, WORD wKind)
{
	WORD			wWork = 0;
	char			szWork[DATATRACE_MAX_BUFF] = {0};
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	GTextBox		*pText = NULL;
	GLabel			*pLabel = NULL;
	GButton			*pBtnFix = NULL,
					*pBtnCyc = NULL;
	/*種別取得*/
	wWork = wKind;
	if (SAMPKIND_MAX == wKind) {
		/*初期表示のため、現在の設定値に設定*/
		wWork = getSamplingKind();
	}
	/*各ｵﾌﾞｼﾞｪｸﾄ取得*/
	pBtnFix = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnSamplingFix);
	pBtnCyc = (GButton*)GetMyVmt->GetChildAt(pSelf, gwPanelBtnSamplingCycle);
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtSamplingTime);
	pLabel = (GLabel*)GetMyVmt->GetChildAt(pSelf, gwPanelLblSamplingTimeUnit);
	/*ｻﾝﾌﾟﾘﾝｸﾞ設定*/
	if ((NULL != pBtnFix) && (NULL != pBtnCyc)) {
		if (SAMPKIND_FIXED == wWork) {				/*固定間隔*/
			/*各ﾎﾞﾀﾝ色変更*/
			GButton_SetStatus(pBtnFix, GBTN_STATE_ON);		/*固定間隔	:ON	*/
			GButton_SetStatus(pBtnCyc, GBTN_STATE_OFF);		/*ｻｲｸﾙ毎	:OFF*/
			if (NULL != pText) {
				GTextBox_SetVisibleStatus(pText, TRUE);
				GTextBox_SetEnableStatus(pText, TRUE);
				/*ｻﾝﾌﾟﾘﾝｸﾞ間隔文字列編集*/
				sprintf(szWork, "%d", getSamplingInterval());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				/*ﾃﾞｨﾚｲ表示*/
				GTextBox_SetString(pText, szTextBuf);
			}
			if (NULL != pLabel) {
				GLabel_SetVisibleStatus(pLabel, TRUE);
			}
		}
		else {										/*ｻｲｸﾙ毎*/
			/*各ﾎﾞﾀﾝ色変更*/
			GButton_SetStatus(pBtnFix, GBTN_STATE_OFF);		/*固定間隔	:OFF*/
			GButton_SetStatus(pBtnCyc, GBTN_STATE_ON);		/*ｻｲｸﾙ毎	:ON	*/
			if (NULL != pText) {
				GTextBox_SetVisibleStatus(pText, FALSE);
				GTextBox_SetEnableStatus(pText, FALSE);
			}
			if (NULL != pLabel) {
				GLabel_SetVisibleStatus(pLabel, FALSE);
			}
		}
		/*ｻﾝﾌﾟﾘﾝｸﾞ種別保存*/
		setSamplingKind(wWork);
	}
}

static void SetTriggerAddrKind(void *pSelf, WORD wKind)
{
	GStaticText		*pSText = NULL;
	GTextBox		*pText = NULL;
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ情報ｺﾋﾟｰ*/
	CopySelectedTriggerAddr();
	/*引数ﾁｪｯｸ*/
	if (ADDR_INC == wKind) {
		/*ｱﾄﾞﾚｽ種別ｲﾝｸﾘﾒﾝﾄ*/
		IncTriggerAddrKind();
	}
	else if (ADDR_DEC == wKind) {
		/*ｱﾄﾞﾚｽ種別ﾃﾞｸﾘﾒﾝﾄ*/
		DecTriggerAddrKind();
	}
	else {
		;	/*nop*/
	}
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pSText = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtTriggerAddrKind);
	if (NULL != pSText) {
		/*ﾃｷｽﾄの表示文字列設定*/
		GStaticText_SetStringID(pSText, getAddrKindStrID());
	}
	/*ﾋﾞｯﾄ位置ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtTriggerAddrBit);
	if (NULL != pText) {
		BOOL	bSet = TRUE;
		if (IsTUAddr() || IsCUAddr()) {
			/*変数がTUまたはCUならﾋﾞｯﾄ位置非表示*/
			bSet = FALSE;
		}
		GTextBox_SetVisibleStatus(pText, bSet);
		GTextBox_SetEnableStatus(pText, bSet);
	}
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ設定保存*/
	SaveSelectedTriggerAddr();
}

static void SetTriggerAddr(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtTriggerAddr);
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

static void SetTriggerBit(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtTriggerAddrBit);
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

static void SetInputTriggerDelay(void *pSelf)
{
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTextBox		*pText = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtTriggerDelay);
	if (NULL != pText) {
		/*表示文字列編集*/
		sprintf(szWork, "%d", getTriggerDelay());
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*ﾃﾞｨﾚｲ表示*/
		GTextBox_SetString(pText, szTextBuf);
	}
}

static void TriggerEdgeListOnRelease(void *pSelf)
{
	/****************************/
	/*	ﾄﾘｶﾞｴｯｼﾞ選択			*/
	/****************************/
	long		lSelect = 0;
	GList		*pList = NULL;
	/*ｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwPanelListTriggerEdge);
	if (NULL != pList) {
		/*選択行設定*/
		lSelect = GList_GetCurrentSelect(pList);
		if (lSelect != (long)getTriggerEdge()) {	/*0:立上り、1:立下り*/
			setTriggerEdge((WORD)lSelect);
		}
	}
}

static void TriggerAddrOnRelease(void *pSelf)
{
	/****************************/
	/*	ﾄﾘｶﾞｱﾄﾞﾚｽ入力			*/
	/****************************/
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ情報ｺﾋﾟｰ*/
	CopySelectedTriggerAddr();
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtTriggerAddr);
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
		/*ﾄﾘｶﾞｱﾄﾞﾚｽ設定保存*/
		SaveSelectedTriggerAddr();
		/*ｱﾄﾞﾚｽ表示*/
		SetTriggerAddr(pSelf);
	}
}

static void TriggerBitOnRelease(void *pSelf)
{
	/****************************/
	/*	ﾄﾘｶﾞｱﾄﾞﾚｽﾋﾞｯﾄ位置入力	*/
	/****************************/
	/*ﾄﾘｶﾞｱﾄﾞﾚｽ情報ｺﾋﾟｰ*/
	CopySelectedTriggerAddr();
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtTriggerAddrBit);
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
		/*ﾄﾘｶﾞｱﾄﾞﾚｽ設定保存*/
		SaveSelectedTriggerAddr();
		/*ｱﾄﾞﾚｽ表示*/
		SetTriggerBit(pSelf);
	}
}

static void DelayOnRelease(void *pSelf)
{
	/****************************/
	/*	ﾃﾞｨﾚｲ入力				*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtTriggerDelay);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存		*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*数値入力情報設定*/
	short	sRet = RET_CANCEL;
	short	sMax = 0, sMin = 0;
	/*最大・最小値取得*/
	GetDelayScale(&sMin, &sMax);
	/*数値入力画面表示*/
	sRet = Tenkey(
					INPUTTYPE_SHORT,			/*ﾀｲﾌﾟ設定*/
					(float)getTriggerDelay(),	/*現在値設定*/
					(float)sMax,				/*最大値設定*/
					(float)sMin					/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		short sVal = (short)getNumInputVal();
		/*入力値を保存*/
		setTriggerDelay(sVal);
		/*ｱﾄﾞﾚｽ表示*/
		SetInputTriggerDelay(pSelf);
	}
}

static void SamplingOnRelease(void *pSelf)
{
	/****************************/
	/*	ｻﾝﾌﾟﾘﾝｸﾞ間隔入力		*/
	/****************************/
	/*入力ｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	GTextBox	*pText = NULL;
	pText = (GTextBox*)GetMyVmt->GetChildAt(pSelf, gwPanelTxtSamplingTime);
	if (NULL != pText) {
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙ保存		*/
		setMoveCtrlObject(pText);
		/*ｸﾞﾛｰﾊﾞﾙに移動基準ｺﾝﾄﾛｰﾙの座標保存	*/
		setMoveCtrlRect();
	}
	/*数値入力情報設定*/
	short	sRet = RET_CANCEL;
	short	sMax = 0, sMin = 0;
	/*最大・最小値取得*/
	GetSamplingScale(&sMin, &sMax);
	/*数値入力画面表示*/
	sRet = Tenkey(
					INPUTTYPE_WORD,					/*ﾀｲﾌﾟ設定*/
					(float)getSamplingInterval(),	/*現在値設定*/
					(float)sMax,					/*最大値設定*/
					(float)sMin						/*最小値設定*/
					);
	if (RET_OK == sRet) {
		/*入力値取得*/
		WORD wVal = (WORD)getNumInputVal();
		/*入力値を保存*/
		setSamplingInterval(wVal);
		/*ｻﾝﾌﾟﾘﾝｸﾞ設定表示*/
		SetSampKind(pSelf, SAMPKIND_MAX);
	}
}

/*運転開始時の動作設定表示*/
static void SetStartSetting(void *pSelf)
{
	BOOL			bState = TRUE;
	unsigned long	ulColor = 0;
	GLabel			*pLbl = NULL;
	GStaticText		*pStatic = NULL;
	/*機種ﾁｪｯｸ*/
	if (IsStartSettingEnable()) {
		ulColor = 0;		/*文字色 - 黒*/
	}
	else {
		ulColor = 8;		/*文字色 - 濃いｸﾞﾚｰ*/
	}
	/*ﾀｲﾄﾙ*/
	pLbl = (GLabel*)GetMyVmt->GetChildAt(pSelf, gwPanelLblStartSettingTitle);
	if (NULL != pLbl) {
		GActLabelSetStringColor(pLbl, ulColor);
	}
	/*設定内容*/
	pStatic = (GStaticText*)GetMyVmt->GetChildAt(pSelf, gwPanelSTxtStartSetting);
	if (NULL != pLbl) {
		GActStaticTextSetStringColor(pStatic, ulColor);
		if (IsStartSettingEnable()) {
			/*CJ2*/
			GStaticText_SetStringID(pStatic, gwPanelStrIDStartSetting[getStartSetting()]);
		}
		else {
			/*CJ1 - 消去*/
			GTCHAR		gtText[16] = {0};
			GStaticText_SetString(pStatic, gtText);
		}
	}
}


#ifdef __cplusplus
};
#endif
