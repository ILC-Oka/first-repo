#include <stdlib.h>
#include <string.h>
#include "GWindow00011.h"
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
static	void*	gptrHostInfoCtrl[CNT_HOSTDISP][DEVMON_HOST_ITEM_MAX] = {0};
static	WORD	gwSelectIndex = 0xFFFF;

/**************************************************************************/
/***	関数宣言													***/
/**************************************************************************/
static	void	Initialize_GWindow00011(void *pSelf);
static	void	PrevPageBtnOnRelease(void *pSelf);
static	void	NextPageBtnOnRelease(void *pSelf);

static	void	SelectHostInfo(void *pSelf, WORD wIndex);
static	void	SetHostInfo(void *pSelf);
static	void	SetHostInfo_Select(void *pSelf, WORD wLine);
static	void	SetHostInfo_No(void *pSelf, WORD wLine);
static	void	SetHostInfo_Name(void *pSelf, WORD wLine);
static	void	SetHostInfo_Net(void *pSelf, WORD wLine);
static	void	SetHostInfo_Node(void *pSelf, WORD wLine);

/*表示ｺﾝﾄﾛｰﾙ*/
void	setHostInfoItemPtr(void *pCtrl, WORD wLine, WORD wIndex)	{gptrHostInfoCtrl[wLine][wIndex] = pCtrl;};
void*	getHostInfoItemPtr(WORD wLine, WORD wIndex)					{return(gptrHostInfoCtrl[wLine][wIndex]);};

void	setHostInfoSelect(WORD wIndex)								{gwSelectIndex = wIndex;};
WORD	getHostInfoSelect()											{return(gwSelectIndex);};

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00011.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwWindowHostItemID[][DEVMON_HOST_ITEM_MAX] =
{	/*選択、						No.、							ﾎｽﾄ名称、						Net、							Node	*/
	{IDX_GWINDOW00011_GBUTTON00009,	IDX_GWINDOW00011_GTEXTBOX00010,	IDX_GWINDOW00011_GTEXTBOX00011,	IDX_GWINDOW00011_GTEXTBOX00012,	IDX_GWINDOW00011_GTEXTBOX00013},
	{IDX_GWINDOW00011_GBUTTON00014,	IDX_GWINDOW00011_GTEXTBOX00015,	IDX_GWINDOW00011_GTEXTBOX00016,	IDX_GWINDOW00011_GTEXTBOX00017,	IDX_GWINDOW00011_GTEXTBOX00018},
	{IDX_GWINDOW00011_GBUTTON00019,	IDX_GWINDOW00011_GTEXTBOX00020,	IDX_GWINDOW00011_GTEXTBOX00021,	IDX_GWINDOW00011_GTEXTBOX00022,	IDX_GWINDOW00011_GTEXTBOX00023},
	{IDX_GWINDOW00011_GBUTTON00024,	IDX_GWINDOW00011_GTEXTBOX00025,	IDX_GWINDOW00011_GTEXTBOX00026,	IDX_GWINDOW00011_GTEXTBOX00027,	IDX_GWINDOW00011_GTEXTBOX00028},
	{IDX_GWINDOW00011_GBUTTON00029,	IDX_GWINDOW00011_GTEXTBOX00030,	IDX_GWINDOW00011_GTEXTBOX00031,	IDX_GWINDOW00011_GTEXTBOX00032,	IDX_GWINDOW00011_GTEXTBOX00033},
	{IDX_GWINDOW00011_GBUTTON00034,	IDX_GWINDOW00011_GTEXTBOX00035,	IDX_GWINDOW00011_GTEXTBOX00036,	IDX_GWINDOW00011_GTEXTBOX00037,	IDX_GWINDOW00011_GTEXTBOX00038},
	{IDX_GWINDOW00011_GBUTTON00039,	IDX_GWINDOW00011_GTEXTBOX00040,	IDX_GWINDOW00011_GTEXTBOX00041,	IDX_GWINDOW00011_GTEXTBOX00042,	IDX_GWINDOW00011_GTEXTBOX00043},
	{IDX_GWINDOW00011_GBUTTON00044,	IDX_GWINDOW00011_GTEXTBOX00045,	IDX_GWINDOW00011_GTEXTBOX00046,	IDX_GWINDOW00011_GTEXTBOX00047,	IDX_GWINDOW00011_GTEXTBOX00048},\
};

static	WORD	gwHostInfoSaveAddr[] = {AD_DMSELCTRL,	AD_DMSELNO,	AD_DMSELHOST,	AD_DMSELNET,	AD_DMSELNODE};
static	ULONG	gulHostInfoReadNum[] = {1,				1,			8,				1,				1};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GWindow00011_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GWindow00011_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00011_MessageProcedure,
	GWindow00011_CallBackMessageProcedure,
	GWindow00011_GetType,
	GWindow00011_GetID,
	GWindow00011_GetXPosition,
	GWindow00011_GetYPosition,
	GWindow00011_GetPosition,
	GWindow00011_GetWidth,
	GWindow00011_GetHeight,
	GWindow00011_GetSize,
	GWindow00011_SetBounds,
	GWindow00011_GetBounds,
	GWindow00011_CalcClientRect,
	GWindow00011_GetClientRect,
	GWindow00011_ClientToScreen,
	GWindow00011_GetStyle,
	GWindow00011_SetVisibleStatus,
	GWindow00011_GetVisibleStatus,
	GWindow00011_SetEnableStatus,
	GWindow00011_GetEnableStatus,
	GWindow00011_SetConsumableStatus,
	GWindow00011_GetConsumableStatus,
	GWindow00011_SetCaptionStatus,
	GWindow00011_GetCaptionStatus,
	GWindow00011_SetFocusStatus,
	GWindow00011_GetFocusStatus,
	GWindow00011_SetStyleStatus,
	GWindow00011_GetStyleStatus,
	GWindow00011_SetParent,
	GWindow00011_GetParent,
	GWindow00011_SetFocusInformation,
	GWindow00011_GetFocusInformation,
	GWindow00011_Create,
	GWindow00011_Delete,
	GWindow00011_ImportProperty,
	GWindow00011_ExportProperty,
	GWindow00011_Paint,
	GWindow00011_OnDraw,
	GWindow00011_OnNcDraw,
	GWindow00011_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00011_MouseMove,
	GWindow00011_OnMouseMove,
	GWindow00011_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00011_LButtonPress,
	GWindow00011_OnLButtonPress,
	GWindow00011_OnNcLButtonPress,
	GWindow00011_LButtonRelease,
	GWindow00011_OnLButtonRelease,
	GWindow00011_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00011_RButtonPress,
	GWindow00011_OnRButtonPress,
	GWindow00011_OnNcRButtonPress,
	GWindow00011_RButtonRelease,
	GWindow00011_OnRButtonRelease,
	GWindow00011_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00011_KeyPress,
	GWindow00011_KeyRelease,
	GWindow00011_SetFocus,
	GWindow00011_KillFocus,
	GWindow00011_Timer,
	GWindow00011_User,
	GWindow00011_Char,
	GWindow00011_Close,
	GWindow00011_DeleteChild,
	GWindow00011_SetMemorySpace,
	GWindow00011_GetMemorySpace,
	GWindow00011_SetDrawForceStatus,
	GWindow00011_GetDrawForceStatus,
	GWindow00011_SetRedrawStatus,
	GWindow00011_GetRedrawStatus,
	GWindow00011_ClearDrawStatus,
	GWindow00011_AddDirtyRect,
	GWindow00011_SetPrevTimerObject,
	GWindow00011_GetPrevTimerObject,
	GWindow00011_SetNextTimerObject,
	GWindow00011_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00011_AddDirtyRectLayer,
	GWindow00011_SetDrawForceStatusLayer,
	GWindow00011_GetDrawForceStatusLayer,
	GWindow00011_SetRedrawStatusLayer,
	GWindow00011_GetRedrawStatusLayer,
	GWindow00011_SetLayerID,
	GWindow00011_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00011_HoldImageData,
	GWindow00011_GetImageData,
	GWindow00011_CleanImageData,
	GWindow00011_Active,
	GWindow00011_OnActive,
	GWindow00011_SetActiveStatus,
	GWindow00011_GetActiveStatus,

	GWindow00011_OnCreate,
	GWindow00011_PreDelete,
	GWindow00011_PreKeyPress,
	GWindow00011_PreKeyRelease,
	GWindow00011_OnUser,
	GWindow00011_PrePress,
	GWindow00011_PreRelease,
	GWindow00011_PrePaint,
	GWindow00011_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00011_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00011_OnUpdateDB,
	GWindow00011_IsMousePointInBounds,

	GWindow00011_SetBackGroundDesign,
	GWindow00011_GetBackGroundDesign,
	GWindow00011_CreateChildren,
	GWindow00011_AddChild,
	GWindow00011_DeleteAllChildren,
	GWindow00011_GetChild,
	GWindow00011_GetChildList,
	GWindow00011_DrawChildren,
	GWindow00011_DrawBackGround,
	GWindow00011_SetActiveChild,
	GWindow00011_GetActiveChild,
	GWindow00011_EndModal,
	GWindow00011_AddBlinkControl,
	GWindow00011_RemoveBlinkControl,
	GWindow00011_AddScrollControl,
	GWindow00011_RemoveScrollControl,
	GWindow00011_SetPictureData,
	GWindow00011_GetPictureData,
	GWindow00011_GetPositionChild,
	GWindow00011_SetNoResponseBaseArea,
	GWindow00011_GetNoResponseBaseArea,
	GWindow00011_SetReleaseType,
	GWindow00011_GetReleaseType,
	GWindow00011_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00011_VMT *GWGetGWindow00011VMT( void )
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
 *	<Explanation>	:	GWindow00011オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00011* GWNewGWindow00011( void )
{
	unsigned char ucType,ucPlane;
	GWindow00011 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00011*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00011));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00011) );
	GWInitGWindow00011( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00011* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00011オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00011( GWindow00011* pSelf )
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
GClassMP( GWindow00011 )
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
GBaseWindow* GWindow00011_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00011*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00011 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00011_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00011_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00011*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GWindow00011(pSelf);

	return TRUE;
}


long GWindow00011_GButton00000OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00000OnRelease)

	/*ﾀｲﾄﾙｰﾊﾞｰ押下*/
	TitleBarBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00011_GButton00001OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00001OnRelease)

	/*ｳｨﾝﾄﾞｳ閉じるﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00011_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00011_GButton00009OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00009OnRelease)

	/*ﾎｽﾄ選択-0*/
	SelectHostInfo(pSelf, 0);

	return TRUE;
}

long GWindow00011_GButton00014OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00014OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00014OnRelease)

	/*ﾎｽﾄ選択-1*/
	SelectHostInfo(pSelf, 1);

	return TRUE;
}

long GWindow00011_GButton00019OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00019OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00019OnRelease)

	/*ﾎｽﾄ選択-2*/
	SelectHostInfo(pSelf, 2);

	return TRUE;
}

long GWindow00011_GButton00024OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00024OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00024OnRelease)

	/*ﾎｽﾄ選択-3*/
	SelectHostInfo(pSelf, 3);

	return TRUE;
}

long GWindow00011_GButton00029OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00029OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00029OnRelease)

	/*ﾎｽﾄ選択-4*/
	SelectHostInfo(pSelf, 4);

	return TRUE;
}

long GWindow00011_GButton00034OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00034OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00034OnRelease)

	/*ﾎｽﾄ選択-5*/
	SelectHostInfo(pSelf, 5);

	return TRUE;
}

long GWindow00011_GButton00039OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00039OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00039OnRelease)

	/*ﾎｽﾄ選択-6*/
	SelectHostInfo(pSelf, 6);

	return TRUE;
}

long GWindow00011_GButton00044OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00044OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00044OnRelease)

	/*ﾎｽﾄ選択-7*/
	SelectHostInfo(pSelf, 7);

	return TRUE;
}

long GWindow00011_GButton00049OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00049OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00049OnRelease)

	/*選択ﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00011_VMT, pSelf)->EndModal(pSelf, RET_OK);

	return TRUE;
}

long GWindow00011_GButton00050OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00050OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00050OnRelease)

	/*戻るﾎﾞﾀﾝ押下*/
	GWGetVmt(GWindow00011_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);

	return TRUE;
}

long GWindow00011_GButton00051OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00051OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00051OnRelease)

	/*前ﾍﾟｰｼﾞﾎﾞﾀﾝ押下*/
	PrevPageBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00011_GButton00052OnRelease(GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00052OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_GButton00052OnRelease)

	/*次ﾍﾟｰｼﾞﾎﾞﾀﾝ押下*/
	NextPageBtnOnRelease(pSelf);

	return TRUE;
}

void GWindow00011_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_OnCreate)

	/*画面中央表示*/
	CenteringPopup(pSelf);

	return;
}

void GWindow00011_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00011_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GWindow00011(void *pSelf)
{
	WORD		i, j;
	void		*pCtrl		= NULL;
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < CNT_HOSTDISP; i++) {
		for (j = 0; j < DEVMON_HOST_ITEM_MAX; j++) {
			pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwWindowHostItemID[i][j]);
			setHostInfoItemPtr(pCtrl, i, j);
		}
	}
	/*ﾎｽﾄ情報表示*/
	SetHostInfo(pSelf);
	/*選択ｲﾝﾃﾞｯｸｽ初期化*/
	setHostInfoSelect(0xFFFF);
}

static	void	SelectHostInfo(void *pSelf, WORD wIndex)
{
	void	*pCtrl = NULL;

	if (wIndex != getHostInfoSelect()) {
		/*前回選択ﾁｪｯｸ（未選択なら、選択表示OFF処理なし）*/
		if (0xFFFF != getHostInfoSelect()) {
			pCtrl = getHostInfoItemPtr(getHostInfoSelect(), DEVMON_HOST_ITEM_SELECT);
			if (NULL != pCtrl) {
				/*前回選択解除*/
				GButton_SetStatus((GButton*)pCtrl, FALSE);
			}
		}
		/*選択ｲﾝﾃﾞｯｸｽ保存*/
		setHostInfoSelect(wIndex);
		/*選択表示*/
		pCtrl = getHostInfoItemPtr(getHostInfoSelect(), DEVMON_HOST_ITEM_SELECT);
		if (NULL != pCtrl) {
			/*選択設定*/
			GButton_SetStatus((GButton*)pCtrl, TRUE);
		}
		/*共有ﾒﾓﾘに設定値保存*/
		WORD	wSelIdx = wIndex + 1;
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMSELID, 1, (short*)&wSelIdx);
	}
	else {
		/*同じものを選択なら、ON表示を保持*/
		pCtrl = getHostInfoItemPtr(getHostInfoSelect(), DEVMON_HOST_ITEM_SELECT);
		if (NULL != pCtrl) {
			/*選択設定*/
			GButton_SetStatus((GButton*)pCtrl, TRUE);
		}
	}
}

static	void	SetHostInfo(void *pSelf)
{
	for (WORD i = 0; i < CNT_HOSTDISP; i++) {
		SetHostInfo_Select(pSelf, i);	/*選択可不可*/
		SetHostInfo_No(pSelf, i);		/*No*/
		SetHostInfo_Name(pSelf, i);		/*ﾎｽﾄ名称*/
		SetHostInfo_Net(pSelf, i);		/*Net*/
		SetHostInfo_Node(pSelf, i);		/*Node*/
	}
}

static	void	SetHostInfo_Select(void *pSelf, WORD wLine)
{
	void		*pCtrl = NULL;
	WORD		wVal = 0;
	BOOL		bState = FALSE;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getHostInfoItemPtr(wLine, DEVMON_HOST_ITEM_SELECT);
	if (NULL != pCtrl) {
		/*共有ﾒﾓﾘより設定値取得*/
		VLA_EvntRead(
						SMEM_OM_SYS,
						gwHostInfoSaveAddr[DEVMON_HOST_ITEM_SELECT] + wLine,
						gulHostInfoReadNum[DEVMON_HOST_ITEM_SELECT],
						(short*)&wVal
						);
		/*読み込んだ値から、選択可不可取得*/
		if (0 != wVal) {
			bState = TRUE;
		}
		/*選択可不可設定*/
		GButton_SetEnableStatus((GButton*)pCtrl, bState);
	}
}

static	void	SetHostInfo_No(void *pSelf, WORD wLine)
{
	void		*pCtrl = NULL;
	WORD		wVal = 0;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getHostInfoItemPtr(wLine, DEVMON_HOST_ITEM_NO);
	if (NULL != pCtrl) {
		/*共有ﾒﾓﾘより設定値取得*/
		VLA_EvntRead(
						SMEM_OM_SYS,
						gwHostInfoSaveAddr[DEVMON_HOST_ITEM_NO] + (wLine * OFS_DMSEL),
						gulHostInfoReadNum[DEVMON_HOST_ITEM_NO],
						(short*)&wVal
						);
		/*取得した設定値を文字列に変換*/
		sprintf(szWork, "%d", wVal);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	SetHostInfo_Name(void *pSelf, WORD wLine)
{
	void		*pCtrl = NULL;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getHostInfoItemPtr(wLine, DEVMON_HOST_ITEM_NAME);
	if (NULL != pCtrl) {
		/*共有ﾒﾓﾘより設定値取得*/
		VLA_EvntRead(
						SMEM_OM_SYS,
						gwHostInfoSaveAddr[DEVMON_HOST_ITEM_NAME] + (wLine * OFS_DMSEL),
						gulHostInfoReadNum[DEVMON_HOST_ITEM_NAME],
						(short*)szWork
						);
#ifdef _UNICODE
		MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
		strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	SetHostInfo_Net(void *pSelf, WORD wLine)
{
	void		*pCtrl = NULL;
	WORD		wVal = 0;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getHostInfoItemPtr(wLine, DEVMON_HOST_ITEM_NET);
	if (NULL != pCtrl) {
		/*共有ﾒﾓﾘより表示制御ﾌﾗｸﾞ読込*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMNODECTRL + wLine, 1, (short*)&wVal);
		/*表示制御ﾌﾗｸﾞOFF時、EIPﾎｽﾄのため、ﾃﾞｰﾀ非表示*/
		if (0 != wVal) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							gwHostInfoSaveAddr[DEVMON_HOST_ITEM_NET] + (wLine * OFS_DMSEL),
							gulHostInfoReadNum[DEVMON_HOST_ITEM_NET],
							(short*)&wVal
							);
			/*取得した設定値を文字列に変換*/
			sprintf(szWork, "%d", wVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	SetHostInfo_Node(void *pSelf, WORD wLine)
{
	void		*pCtrl = NULL;
	WORD		wVal = 0;
	GTCHAR		szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char		szWork[DATATRACE_MAX_BUFF * 2] = {0};
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getHostInfoItemPtr(wLine, DEVMON_HOST_ITEM_NODE);
	if (NULL != pCtrl) {
		/*共有ﾒﾓﾘより表示制御ﾌﾗｸﾞ読込*/
		VLA_EvntRead(SMEM_OM_SYS, AD_DMNODECTRL + wLine, 1, (short*)&wVal);
		/*表示制御ﾌﾗｸﾞOFF時、EIPﾎｽﾄのため、ﾃﾞｰﾀ非表示*/
		if (0 != wVal) {
			/*共有ﾒﾓﾘより設定値取得*/
			VLA_EvntRead(
							SMEM_OM_SYS,
							gwHostInfoSaveAddr[DEVMON_HOST_ITEM_NODE] + (wLine * OFS_DMSEL),
							gulHostInfoReadNum[DEVMON_HOST_ITEM_NODE],
							(short*)&wVal
							);
			/*取得した設定値を文字列に変換*/
			sprintf(szWork, "%d", wVal);
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
		}
		/*設定値表示*/
		GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
	}
}

static	void	PrevPageBtnOnRelease(void *pSelf)
{
	/*前へ改頁実施*/
	DMONFUNCOnEvent((unsigned long)DMN_PCWN_UP);
	/*ﾎｽﾄ情報表示*/
	SetHostInfo(pSelf);
}

static	void	NextPageBtnOnRelease(void *pSelf)
{
	/*次へ改頁実施*/
	DMONFUNCOnEvent((unsigned long)DMN_PCWN_DOWN);
	/*ﾎｽﾄ情報表示*/
	SetHostInfo(pSelf);
}


#ifdef __cplusplus
};
#endif

