#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00016.h"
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
static	void	Initialize_GWindow00016(void *pSelf);
static	void	SetGroupList(void *pSelf);
static	void	SaveSelectData(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00016.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowGroupListID = IDX_GWINDOW00016_GLIST00005;

static	ULONG	gulSBGroupWriteNum[] = {1, 20};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00016_VMT, pSelf)


//{{FUNCTION_TABLE_TABLE
static const GWindow00016_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00016_MessageProcedure,
	GWindow00016_CallBackMessageProcedure,
	GWindow00016_GetType,
	GWindow00016_GetID,
	GWindow00016_GetXPosition,
	GWindow00016_GetYPosition,
	GWindow00016_GetPosition,
	GWindow00016_GetWidth,
	GWindow00016_GetHeight,
	GWindow00016_GetSize,
	GWindow00016_SetBounds,
	GWindow00016_GetBounds,
	GWindow00016_CalcClientRect,
	GWindow00016_GetClientRect,
	GWindow00016_ClientToScreen,
	GWindow00016_GetStyle,
	GWindow00016_SetVisibleStatus,
	GWindow00016_GetVisibleStatus,
	GWindow00016_SetEnableStatus,
	GWindow00016_GetEnableStatus,
	GWindow00016_SetConsumableStatus,
	GWindow00016_GetConsumableStatus,
	GWindow00016_SetCaptionStatus,
	GWindow00016_GetCaptionStatus,
	GWindow00016_SetFocusStatus,
	GWindow00016_GetFocusStatus,
	GWindow00016_SetStyleStatus,
	GWindow00016_GetStyleStatus,
	GWindow00016_SetParent,
	GWindow00016_GetParent,
	GWindow00016_SetFocusInformation,
	GWindow00016_GetFocusInformation,
	GWindow00016_Create,
	GWindow00016_Delete,
	GWindow00016_ImportProperty,
	GWindow00016_ExportProperty,
	GWindow00016_Paint,
	GWindow00016_OnDraw,
	GWindow00016_OnNcDraw,
	GWindow00016_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00016_MouseMove,
	GWindow00016_OnMouseMove,
	GWindow00016_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00016_LButtonPress,
	GWindow00016_OnLButtonPress,
	GWindow00016_OnNcLButtonPress,
	GWindow00016_LButtonRelease,
	GWindow00016_OnLButtonRelease,
	GWindow00016_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00016_RButtonPress,
	GWindow00016_OnRButtonPress,
	GWindow00016_OnNcRButtonPress,
	GWindow00016_RButtonRelease,
	GWindow00016_OnRButtonRelease,
	GWindow00016_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00016_KeyPress,
	GWindow00016_KeyRelease,
	GWindow00016_SetFocus,
	GWindow00016_KillFocus,
	GWindow00016_Timer,
	GWindow00016_User,
	GWindow00016_Char,
	GWindow00016_Close,
	GWindow00016_DeleteChild,
	GWindow00016_SetMemorySpace,
	GWindow00016_GetMemorySpace,
	GWindow00016_SetDrawForceStatus,
	GWindow00016_GetDrawForceStatus,
	GWindow00016_SetRedrawStatus,
	GWindow00016_GetRedrawStatus,
	GWindow00016_ClearDrawStatus,
	GWindow00016_AddDirtyRect,
	GWindow00016_SetPrevTimerObject,
	GWindow00016_GetPrevTimerObject,
	GWindow00016_SetNextTimerObject,
	GWindow00016_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00016_AddDirtyRectLayer,
	GWindow00016_SetDrawForceStatusLayer,
	GWindow00016_GetDrawForceStatusLayer,
	GWindow00016_SetRedrawStatusLayer,
	GWindow00016_GetRedrawStatusLayer,
	GWindow00016_SetLayerID,
	GWindow00016_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00016_HoldImageData,
	GWindow00016_GetImageData,
	GWindow00016_CleanImageData,
	GWindow00016_Active,
	GWindow00016_OnActive,
	GWindow00016_SetActiveStatus,
	GWindow00016_GetActiveStatus,

	GWindow00016_OnCreate,
	GWindow00016_PreDelete,
	GWindow00016_PreKeyPress,
	GWindow00016_PreKeyRelease,
	GWindow00016_OnUser,
	GWindow00016_PrePress,
	GWindow00016_PreRelease,
	GWindow00016_PrePaint,
	GWindow00016_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00016_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00016_OnUpdateDB,
	GWindow00016_IsMousePointInBounds,

	GWindow00016_SetBackGroundDesign,
	GWindow00016_GetBackGroundDesign,
	GWindow00016_CreateChildren,
	GWindow00016_AddChild,
	GWindow00016_DeleteAllChildren,
	GWindow00016_GetChild,
	GWindow00016_GetChildList,
	GWindow00016_DrawChildren,
	GWindow00016_DrawBackGround,
	GWindow00016_SetActiveChild,
	GWindow00016_GetActiveChild,
	GWindow00016_EndModal,
	GWindow00016_AddBlinkControl,
	GWindow00016_RemoveBlinkControl,
	GWindow00016_AddScrollControl,
	GWindow00016_RemoveScrollControl,
	GWindow00016_SetPictureData,
	GWindow00016_GetPictureData,
	GWindow00016_GetPositionChild,
	GWindow00016_SetNoResponseBaseArea,
	GWindow00016_GetNoResponseBaseArea,
	GWindow00016_SetReleaseType,
	GWindow00016_GetReleaseType,
	GWindow00016_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00016_VMT *GWGetGWindow00016VMT( void )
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
 *	<Explanation>	:	GWindow00016オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00016* GWNewGWindow00016( void )
{
	unsigned char ucType,ucPlane;
	GWindow00016 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00016*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00016));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00016) );
	GWInitGWindow00016( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00016* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00016オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00016( GWindow00016* pSelf )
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
GClassMP( GWindow00016 )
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
GBaseWindow* GWindow00016_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00016*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00016 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00016_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00016_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00016*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00016(pSelf);

	return TRUE;
}


long GWindow00016_GButton00000OnRelease(GWindow00016 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00016_GButton00001OnRelease(GWindow00016 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00016_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00016_GButton00006OnRelease(GWindow00016 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00006OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/

	/*選択ﾃﾞｰﾀ保存*/
	SaveSelectData(pSelf);
	/*画面終了*/
	GWGetVmt(GWindow00016_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00016_GButton00007OnRelease(GWindow00016 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_GButton00007OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00016_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

void GWindow00016_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00016_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00016_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00016(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾃﾞｰﾀ表示*/
	SetGroupList(pSelf);
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowGroupListID);
	if (NULL != pList) {
		/*選択されていた行番号を取得*/
		WORD	wSelect = 0;
		VLA_EvntRead(SMEM_OM_SYS, AD_SELGRPNO, gulSBGroupWriteNum[DEVMON_SWBOX_WRITE_GROUP_NO], (short*)&wSelect);
		/*ﾘｽﾄの全項目数取得*/
		long	lDataCount = (long)GList_GetLineCount(pList);
		/*ﾘｽﾄの表示行数取得*/
		long	lDispCount = GList_GetDispLines(pList);
		/*選択行が先頭にできるかﾁｪｯｸ*/
		long	lTop = 0;
		if (((long)wSelect + lDispCount) <= lDataCount) {
			/*選択行を先頭に設定*/
			lTop = (long)wSelect;
		}
		else {
			/*先頭に出来ない場合、先頭行を取得*/
			lTop = lDataCount - lDispCount;
		}
		GList_SetTopLine(pList, lTop);
		GList_SetCurrentSelect(pList, (long)wSelect);
	}
}

static	void	SetGroupList(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowGroupListID);
	if (NULL != pList) {
		FILE	*fp = fopen(PATH_GRPLIST, "r");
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
						GList_AddString(pList, szTextBuf);
					}
				}
				else {
					break;
				}
			}
		}
	}
}

static	void	SaveSelectData(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowGroupListID);
	if (NULL != pList) {
		/*選択されている行番号を取得*/
		WORD		wSelect = (WORD)GList_GetCurrentSelect(pList);
		/*行番号を共有ﾒﾓﾘに保存*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELGRPNO, gulSBGroupWriteNum[DEVMON_SWBOX_WRITE_GROUP_NO], (short*)&wSelect);
		/*選択されている文字列を取得*/
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		GList_GetString(pList, (short)wSelect, szTextBuf, (DATATRACE_MAX_BUFF - 1));
#ifdef _UNICODE
		WideCharToMultiByte(0, 0, szTextBuf, -1, szWork, sizeof(szWork), NULL, NULL);
#else	/*#ifdef _UNICODE*/
		strcpy(szWork, szTextBuf);
#endif	/*#ifdef _UNICODE*/
		/*選択文字列を共有ﾒﾓﾘに保存*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNAME, gulSBGroupWriteNum[DEVMON_SWBOX_WRITE_GROUP_NAME], (short*)szWork);
	}
}

#ifdef __cplusplus
};
#endif

