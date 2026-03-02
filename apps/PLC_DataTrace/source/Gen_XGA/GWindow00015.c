#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00015.h"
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
/***	関数宣言														***/
/**************************************************************************/
static	void	Initialize_GWindow00015(void *pSelf);
static	void	SetFileList(void *pSelf);
static	void	SaveSelectData(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00015.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static	WORD	gwWindowFileListID = IDX_GWINDOW00015_GLIST00006;

static	ULONG	gulSBFileWriteNum[] = {1, 20};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00015_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00015_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00015_MessageProcedure,
	GWindow00015_CallBackMessageProcedure,
	GWindow00015_GetType,
	GWindow00015_GetID,
	GWindow00015_GetXPosition,
	GWindow00015_GetYPosition,
	GWindow00015_GetPosition,
	GWindow00015_GetWidth,
	GWindow00015_GetHeight,
	GWindow00015_GetSize,
	GWindow00015_SetBounds,
	GWindow00015_GetBounds,
	GWindow00015_CalcClientRect,
	GWindow00015_GetClientRect,
	GWindow00015_ClientToScreen,
	GWindow00015_GetStyle,
	GWindow00015_SetVisibleStatus,
	GWindow00015_GetVisibleStatus,
	GWindow00015_SetEnableStatus,
	GWindow00015_GetEnableStatus,
	GWindow00015_SetConsumableStatus,
	GWindow00015_GetConsumableStatus,
	GWindow00015_SetCaptionStatus,
	GWindow00015_GetCaptionStatus,
	GWindow00015_SetFocusStatus,
	GWindow00015_GetFocusStatus,
	GWindow00015_SetStyleStatus,
	GWindow00015_GetStyleStatus,
	GWindow00015_SetParent,
	GWindow00015_GetParent,
	GWindow00015_SetFocusInformation,
	GWindow00015_GetFocusInformation,
	GWindow00015_Create,
	GWindow00015_Delete,
	GWindow00015_ImportProperty,
	GWindow00015_ExportProperty,
	GWindow00015_Paint,
	GWindow00015_OnDraw,
	GWindow00015_OnNcDraw,
	GWindow00015_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00015_MouseMove,
	GWindow00015_OnMouseMove,
	GWindow00015_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00015_LButtonPress,
	GWindow00015_OnLButtonPress,
	GWindow00015_OnNcLButtonPress,
	GWindow00015_LButtonRelease,
	GWindow00015_OnLButtonRelease,
	GWindow00015_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00015_RButtonPress,
	GWindow00015_OnRButtonPress,
	GWindow00015_OnNcRButtonPress,
	GWindow00015_RButtonRelease,
	GWindow00015_OnRButtonRelease,
	GWindow00015_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00015_KeyPress,
	GWindow00015_KeyRelease,
	GWindow00015_SetFocus,
	GWindow00015_KillFocus,
	GWindow00015_Timer,
	GWindow00015_User,
	GWindow00015_Char,
	GWindow00015_Close,
	GWindow00015_DeleteChild,
	GWindow00015_SetMemorySpace,
	GWindow00015_GetMemorySpace,
	GWindow00015_SetDrawForceStatus,
	GWindow00015_GetDrawForceStatus,
	GWindow00015_SetRedrawStatus,
	GWindow00015_GetRedrawStatus,
	GWindow00015_ClearDrawStatus,
	GWindow00015_AddDirtyRect,
	GWindow00015_SetPrevTimerObject,
	GWindow00015_GetPrevTimerObject,
	GWindow00015_SetNextTimerObject,
	GWindow00015_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00015_AddDirtyRectLayer,
	GWindow00015_SetDrawForceStatusLayer,
	GWindow00015_GetDrawForceStatusLayer,
	GWindow00015_SetRedrawStatusLayer,
	GWindow00015_GetRedrawStatusLayer,
	GWindow00015_SetLayerID,
	GWindow00015_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00015_HoldImageData,
	GWindow00015_GetImageData,
	GWindow00015_CleanImageData,
	GWindow00015_Active,
	GWindow00015_OnActive,
	GWindow00015_SetActiveStatus,
	GWindow00015_GetActiveStatus,

	GWindow00015_OnCreate,
	GWindow00015_PreDelete,
	GWindow00015_PreKeyPress,
	GWindow00015_PreKeyRelease,
	GWindow00015_OnUser,
	GWindow00015_PrePress,
	GWindow00015_PreRelease,
	GWindow00015_PrePaint,
	GWindow00015_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00015_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00015_OnUpdateDB,
	GWindow00015_IsMousePointInBounds,

	GWindow00015_SetBackGroundDesign,
	GWindow00015_GetBackGroundDesign,
	GWindow00015_CreateChildren,
	GWindow00015_AddChild,
	GWindow00015_DeleteAllChildren,
	GWindow00015_GetChild,
	GWindow00015_GetChildList,
	GWindow00015_DrawChildren,
	GWindow00015_DrawBackGround,
	GWindow00015_SetActiveChild,
	GWindow00015_GetActiveChild,
	GWindow00015_EndModal,
	GWindow00015_AddBlinkControl,
	GWindow00015_RemoveBlinkControl,
	GWindow00015_AddScrollControl,
	GWindow00015_RemoveScrollControl,
	GWindow00015_SetPictureData,
	GWindow00015_GetPictureData,
	GWindow00015_GetPositionChild,
	GWindow00015_SetNoResponseBaseArea,
	GWindow00015_GetNoResponseBaseArea,
	GWindow00015_SetReleaseType,
	GWindow00015_GetReleaseType,
	GWindow00015_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00015_VMT *GWGetGWindow00015VMT( void )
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
 *	<Explanation>	:	GWindow00015オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00015* GWNewGWindow00015( void )
{
	unsigned char ucType,ucPlane;
	GWindow00015 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00015*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00015));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00015) );
	GWInitGWindow00015( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00015* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00015オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00015( GWindow00015* pSelf )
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
GClassMP( GWindow00015 )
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
GBaseWindow* GWindow00015_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00015*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00015 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00015_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00015_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00015*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00015(pSelf);

	return TRUE;
}


long GWindow00015_GButton00000OnRelease(GWindow00015 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00015_GButton00001OnRelease(GWindow00015 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00015_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00015_GButton00007OnRelease(GWindow00015 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00007OnRelease)

	/*設定ﾎﾞﾀﾝ押下*/

	/*選択ﾃﾞｰﾀ保存*/
	SaveSelectData(pSelf);
	/*画面終了*/
	GWGetVmt(GWindow00015_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00015_GButton00008OnRelease(GWindow00015 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_GButton00008OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00015_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

void GWindow00015_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00015_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00015_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00015(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾃﾞｰﾀ表示*/
	SetFileList(pSelf);
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowFileListID);
	if (NULL != pList) {
		/*選択されていた行番号を取得*/
		WORD	wSelect = 0;
		VLA_EvntRead(SMEM_OM_SYS, AD_SELSBTNO, gulSBFileWriteNum[DEVMON_SWBOX_WRITE_FILE_NO], (short*)&wSelect);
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

static	void	SetFileList(void *pSelf)
{
	GList			*pList	= NULL;
	/*ﾘｽﾄｵﾌﾞｼﾞｪｸﾄ取得*/
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowFileListID);
	if (NULL != pList) {
		FILE	*fp = fopen(PATH_SBTLIST, "r");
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
	pList = (GList*)GetMyVmt->GetChildAt(pSelf, gwWindowFileListID);
	if (NULL != pList) {
		/*選択されている行番号を取得*/
		WORD		wSelect = (WORD)GList_GetCurrentSelect(pList);
		/*行番号を共有ﾒﾓﾘに保存*/
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNO, gulSBFileWriteNum[DEVMON_SWBOX_WRITE_FILE_NO], (short*)&wSelect);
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
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNAME, gulSBFileWriteNum[DEVMON_SWBOX_WRITE_FILE_NAME], (short*)szWork);
	}
}

#ifdef __cplusplus
};
#endif

