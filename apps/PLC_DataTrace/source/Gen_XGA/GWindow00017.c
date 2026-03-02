#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00017.h"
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
static	void	Initialize_GWindow00017(void *pSelf);
static	void	SetCommentList(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00017.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowCommentListID = IDX_GWINDOW00017_GLIST00005;

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00017_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00017_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00017_MessageProcedure,
	GWindow00017_CallBackMessageProcedure,
	GWindow00017_GetType,
	GWindow00017_GetID,
	GWindow00017_GetXPosition,
	GWindow00017_GetYPosition,
	GWindow00017_GetPosition,
	GWindow00017_GetWidth,
	GWindow00017_GetHeight,
	GWindow00017_GetSize,
	GWindow00017_SetBounds,
	GWindow00017_GetBounds,
	GWindow00017_CalcClientRect,
	GWindow00017_GetClientRect,
	GWindow00017_ClientToScreen,
	GWindow00017_GetStyle,
	GWindow00017_SetVisibleStatus,
	GWindow00017_GetVisibleStatus,
	GWindow00017_SetEnableStatus,
	GWindow00017_GetEnableStatus,
	GWindow00017_SetConsumableStatus,
	GWindow00017_GetConsumableStatus,
	GWindow00017_SetCaptionStatus,
	GWindow00017_GetCaptionStatus,
	GWindow00017_SetFocusStatus,
	GWindow00017_GetFocusStatus,
	GWindow00017_SetStyleStatus,
	GWindow00017_GetStyleStatus,
	GWindow00017_SetParent,
	GWindow00017_GetParent,
	GWindow00017_SetFocusInformation,
	GWindow00017_GetFocusInformation,
	GWindow00017_Create,
	GWindow00017_Delete,
	GWindow00017_ImportProperty,
	GWindow00017_ExportProperty,
	GWindow00017_Paint,
	GWindow00017_OnDraw,
	GWindow00017_OnNcDraw,
	GWindow00017_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00017_MouseMove,
	GWindow00017_OnMouseMove,
	GWindow00017_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00017_LButtonPress,
	GWindow00017_OnLButtonPress,
	GWindow00017_OnNcLButtonPress,
	GWindow00017_LButtonRelease,
	GWindow00017_OnLButtonRelease,
	GWindow00017_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00017_RButtonPress,
	GWindow00017_OnRButtonPress,
	GWindow00017_OnNcRButtonPress,
	GWindow00017_RButtonRelease,
	GWindow00017_OnRButtonRelease,
	GWindow00017_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00017_KeyPress,
	GWindow00017_KeyRelease,
	GWindow00017_SetFocus,
	GWindow00017_KillFocus,
	GWindow00017_Timer,
	GWindow00017_User,
	GWindow00017_Char,
	GWindow00017_Close,
	GWindow00017_DeleteChild,
	GWindow00017_SetMemorySpace,
	GWindow00017_GetMemorySpace,
	GWindow00017_SetDrawForceStatus,
	GWindow00017_GetDrawForceStatus,
	GWindow00017_SetRedrawStatus,
	GWindow00017_GetRedrawStatus,
	GWindow00017_ClearDrawStatus,
	GWindow00017_AddDirtyRect,
	GWindow00017_SetPrevTimerObject,
	GWindow00017_GetPrevTimerObject,
	GWindow00017_SetNextTimerObject,
	GWindow00017_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00017_AddDirtyRectLayer,
	GWindow00017_SetDrawForceStatusLayer,
	GWindow00017_GetDrawForceStatusLayer,
	GWindow00017_SetRedrawStatusLayer,
	GWindow00017_GetRedrawStatusLayer,
	GWindow00017_SetLayerID,
	GWindow00017_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00017_HoldImageData,
	GWindow00017_GetImageData,
	GWindow00017_CleanImageData,
	GWindow00017_Active,
	GWindow00017_OnActive,
	GWindow00017_SetActiveStatus,
	GWindow00017_GetActiveStatus,

	GWindow00017_OnCreate,
	GWindow00017_PreDelete,
	GWindow00017_PreKeyPress,
	GWindow00017_PreKeyRelease,
	GWindow00017_OnUser,
	GWindow00017_PrePress,
	GWindow00017_PreRelease,
	GWindow00017_PrePaint,
	GWindow00017_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00017_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00017_OnUpdateDB,
	GWindow00017_IsMousePointInBounds,

	GWindow00017_SetBackGroundDesign,
	GWindow00017_GetBackGroundDesign,
	GWindow00017_CreateChildren,
	GWindow00017_AddChild,
	GWindow00017_DeleteAllChildren,
	GWindow00017_GetChild,
	GWindow00017_GetChildList,
	GWindow00017_DrawChildren,
	GWindow00017_DrawBackGround,
	GWindow00017_SetActiveChild,
	GWindow00017_GetActiveChild,
	GWindow00017_EndModal,
	GWindow00017_AddBlinkControl,
	GWindow00017_RemoveBlinkControl,
	GWindow00017_AddScrollControl,
	GWindow00017_RemoveScrollControl,
	GWindow00017_SetPictureData,
	GWindow00017_GetPictureData,
	GWindow00017_GetPositionChild,
	GWindow00017_SetNoResponseBaseArea,
	GWindow00017_GetNoResponseBaseArea,
	GWindow00017_SetReleaseType,
	GWindow00017_GetReleaseType,
	GWindow00017_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00017_VMT *GWGetGWindow00017VMT( void )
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
 *	<Explanation>	:	GWindow00017オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00017* GWNewGWindow00017( void )
{
	unsigned char ucType,ucPlane;
	GWindow00017 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00017*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00017));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00017) );
	GWInitGWindow00017( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00017* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00017オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00017( GWindow00017* pSelf )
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
GClassMP( GWindow00017 )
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
GBaseWindow* GWindow00017_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00017*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00017 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00017_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00017_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00017*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00017(pSelf);

	return TRUE;
}


long GWindow00017_GButton00000OnRelease(GWindow00017 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00017_GButton00001OnRelease(GWindow00017 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00017_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00017_GButton00006OnRelease(GWindow00017 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_GButton00006OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00017_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

void GWindow00017_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00017_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00017_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00017(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾃﾞｰﾀ表示*/
	SetCommentList(pSelf);
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowCommentListID);
	if (NULL != pList) {
		/*先頭行表示*/
		GList_SetTopLine(pList, 0);
		/*選択操作なしのため、選択ﾊﾞｰの色を背景色に設定*/
		GList_SetSelectBarColor(pList, GList_GetNormalColor(pList));
	}
}

static	void	SetCommentList(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowCommentListID);
	if (NULL != pList) {
		FILE	*fp = fopen(PATH_CMNTLIST, "r");
		if (NULL != fp) {
			GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
			char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
			/*読み込みながらデータを表示*/
			for (; ; ) {
				memset(szWork, '\0', sizeof(szWork));
				memset(szTextBuf, '\0', sizeof(szTextBuf)/sizeof(szTextBuf[0]));
				if (NULL != fgets(szWork, sizeof(szWork), fp)) {
					if (1 < strlen(szWork)) {					/*改行ｺｰﾄﾞのみは何もしない*/
						/*改行ｺｰﾄﾞ削除*/
						ULONG	ulLen = strlen(szWork);
						for (ULONG i = (ulLen - 1); i != 0; i--) {
							if ((szWork[i] == 0x0D) || (szWork[i] == 0x0A)) {
								szWork[i] = '\0';
							}
							else {
								/*ﾃﾞｰﾀの後ろから検索するので、ﾋｯﾄしなければそこで終了*/
								break;
							}
						}
#ifdef _UNICODE
						MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
						strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
					}
					GList_AddString(pList, szTextBuf);
				}
				else {
					break;
				}
			}
		}
	}
}

#ifdef __cplusplus
};
#endif

