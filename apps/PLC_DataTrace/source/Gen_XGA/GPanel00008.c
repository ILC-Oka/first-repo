#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPanel00008.h"
#include "gbasiccontrol.h"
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

#define GUISTATE_USE 1

#if		(GUISTATE_USE != 0)
#include "GUIState/DTCtrl/DataTraceCtrlMain.h"
#include "GUIState/DTCtrl/DataTraceCtrlMain_def.h"
#include "GUIState/Protocol/ProtocolMain.h"
#include "GUIState/Protocol/ProtocolMain_def.h"
#endif/*(GUISTATE_USE != 0)*/

#include "CommonDataTrace.h"
#include "DevMonCommon.h"

/**************************************************************************/
/***	関数宣言												***/
/**************************************************************************/
static	void	Initialize_GPanel00008(void *pSelf);
static	void	Terminate_GPanel00008(void *pSelf);

static	void	SetInitData(void *pSelf);
static	void	SetData(void *pSelf);
static	void	IndicateErrInfoHost(void *pSelf);
static	void	IndicateErrInfoMode(void *pSelf);
static	void	IndicateErrInfoData(void *pSelf);
static	void	ClearData(void *pSelf);

#ifdef __cplusplus
extern "C" {
#endif

#include "GPanel00008.prc"

/**************************************************************************/
/***	ID定義															***/
/**************************************************************************/
static WORD	gwPanelErrInfoItemID[] =
	/*ﾎｽﾄ選択						ﾓｰﾄﾞ*/
	{IDX_GPANEL00008_GTEXTBOX00005,	IDX_GPANEL00008_GTEXTBOX00006};

static WORD	gwPanelErrInfoDataID[] =
{
	IDX_GPANEL00008_GTEXTBOX00009,
	IDX_GPANEL00008_GTEXTBOX00011,
	IDX_GPANEL00008_GTEXTBOX00013,
	IDX_GPANEL00008_GTEXTBOX00015,
	IDX_GPANEL00008_GTEXTBOX00017,
	IDX_GPANEL00008_GTEXTBOX00019,
	IDX_GPANEL00008_GTEXTBOX00021,
	IDX_GPANEL00008_GTEXTBOX00023,
	IDX_GPANEL00008_GTEXTBOX00025,
	IDX_GPANEL00008_GTEXTBOX00027,
	IDX_GPANEL00008_GTEXTBOX00029,
	IDX_GPANEL00008_GTEXTBOX00031,
	IDX_GPANEL00008_GTEXTBOX00033,
	IDX_GPANEL00008_GTEXTBOX00035,
	IDX_GPANEL00008_GTEXTBOX00037,
	IDX_GPANEL00008_GTEXTBOX00039,
	IDX_GPANEL00008_GTEXTBOX00041,
	IDX_GPANEL00008_GTEXTBOX00043,
	IDX_GPANEL00008_GTEXTBOX00045,
	IDX_GPANEL00008_GTEXTBOX00047,
	IDX_GPANEL00008_GTEXTBOX00010,
	IDX_GPANEL00008_GTEXTBOX00012,
	IDX_GPANEL00008_GTEXTBOX00014,
	IDX_GPANEL00008_GTEXTBOX00016,
	IDX_GPANEL00008_GTEXTBOX00018,
	IDX_GPANEL00008_GTEXTBOX00020,
	IDX_GPANEL00008_GTEXTBOX00022,
	IDX_GPANEL00008_GTEXTBOX00024,
	IDX_GPANEL00008_GTEXTBOX00026,
	IDX_GPANEL00008_GTEXTBOX00028,
	IDX_GPANEL00008_GTEXTBOX00030,
	IDX_GPANEL00008_GTEXTBOX00032,
	IDX_GPANEL00008_GTEXTBOX00034,
	IDX_GPANEL00008_GTEXTBOX00036,
	IDX_GPANEL00008_GTEXTBOX00038,
	IDX_GPANEL00008_GTEXTBOX00040,
	IDX_GPANEL00008_GTEXTBOX00042,
	IDX_GPANEL00008_GTEXTBOX00044,
	IDX_GPANEL00008_GTEXTBOX00046,
	IDX_GPANEL00008_GTEXTBOX00048
};

static	ULONG	gulErrInfoItemReadNum[] = {8, 4};
static	ULONG	gulErrInfoDataReadNum[] = {15};

/**************************************************************************/
/***	関数ﾏｸﾛ															***/
/**************************************************************************/
#define	GetMyVmt		GWGetVmt(GPanel00008_VMT, pSelf)

//{{FUNCTION_TABLE_TABLE
static const GPanel00008_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00008_MessageProcedure,
	GPanel00008_CallBackMessageProcedure,
	GPanel00008_GetType,
	GPanel00008_GetID,
	GPanel00008_GetXPosition,
	GPanel00008_GetYPosition,
	GPanel00008_GetPosition,
	GPanel00008_GetWidth,
	GPanel00008_GetHeight,
	GPanel00008_GetSize,
	GPanel00008_SetBounds,
	GPanel00008_GetBounds,
	GPanel00008_CalcClientRect,
	GPanel00008_GetClientRect,
	GPanel00008_ClientToScreen,
	GPanel00008_GetStyle,
	GPanel00008_SetVisibleStatus,
	GPanel00008_GetVisibleStatus,
	GPanel00008_SetEnableStatus,
	GPanel00008_GetEnableStatus,
	GPanel00008_SetConsumableStatus,
	GPanel00008_GetConsumableStatus,
	GPanel00008_SetCaptionStatus,
	GPanel00008_GetCaptionStatus,
	GPanel00008_SetFocusStatus,
	GPanel00008_GetFocusStatus,
	GPanel00008_SetStyleStatus,
	GPanel00008_GetStyleStatus,
	GPanel00008_SetParent,
	GPanel00008_GetParent,
	GPanel00008_SetFocusInformation,
	GPanel00008_GetFocusInformation,
	GPanel00008_Create,
	GPanel00008_Delete,
	GPanel00008_ImportProperty,
	GPanel00008_ExportProperty,
	GPanel00008_Paint,
	GPanel00008_OnDraw,
	GPanel00008_OnNcDraw,
	GPanel00008_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00008_MouseMove,
	GPanel00008_OnMouseMove,
	GPanel00008_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00008_LButtonPress,
	GPanel00008_OnLButtonPress,
	GPanel00008_OnNcLButtonPress,
	GPanel00008_LButtonRelease,
	GPanel00008_OnLButtonRelease,
	GPanel00008_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00008_RButtonPress,
	GPanel00008_OnRButtonPress,
	GPanel00008_OnNcRButtonPress,
	GPanel00008_RButtonRelease,
	GPanel00008_OnRButtonRelease,
	GPanel00008_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00008_KeyPress,
	GPanel00008_KeyRelease,
	GPanel00008_SetFocus,
	GPanel00008_KillFocus,
	GPanel00008_Timer,
	GPanel00008_User,
	GPanel00008_Char,
	GPanel00008_Close,
	GPanel00008_DeleteChild,
	GPanel00008_SetMemorySpace,
	GPanel00008_GetMemorySpace,
	GPanel00008_SetDrawForceStatus,
	GPanel00008_GetDrawForceStatus,
	GPanel00008_SetRedrawStatus,
	GPanel00008_GetRedrawStatus,
	GPanel00008_ClearDrawStatus,
	GPanel00008_AddDirtyRect,
	GPanel00008_SetPrevTimerObject,
	GPanel00008_GetPrevTimerObject,
	GPanel00008_SetNextTimerObject,
	GPanel00008_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00008_AddDirtyRectLayer,
	GPanel00008_SetDrawForceStatusLayer,
	GPanel00008_GetDrawForceStatusLayer,
	GPanel00008_SetRedrawStatusLayer,
	GPanel00008_GetRedrawStatusLayer,
	GPanel00008_SetLayerID,
	GPanel00008_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00008_HoldImageData,
	GPanel00008_GetImageData,
	GPanel00008_CleanImageData,
	GPanel00008_Active,
	GPanel00008_OnActive,
	GPanel00008_SetActiveStatus,
	GPanel00008_GetActiveStatus,

	GPanel00008_OnCreate,
	GPanel00008_PreDelete,
	GPanel00008_PreKeyPress,
	GPanel00008_PreKeyRelease,
	GPanel00008_OnUser,
	GPanel00008_PrePress,
	GPanel00008_PreRelease,
	GPanel00008_PrePaint,
	GPanel00008_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00008_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00008_OnUpdateDB,
	GPanel00008_IsMousePointInBounds,

	GPanel00008_SetBackGroundDesign,
	GPanel00008_GetBackGroundDesign,
	GPanel00008_CreateChildren,
	GPanel00008_AddChild,
	GPanel00008_DeleteAllChildren,
	GPanel00008_GetChild,
	GPanel00008_GetChildList,
	GPanel00008_DrawChildren,
	GPanel00008_DrawBackGround,
	GPanel00008_SetActiveChild,
	GPanel00008_GetActiveChild,
	GPanel00008_EndModal,
	GPanel00008_AddBlinkControl,
	GPanel00008_RemoveBlinkControl,
	GPanel00008_AddScrollControl,
	GPanel00008_RemoveScrollControl,
	GPanel00008_SetPictureData,
	GPanel00008_GetPictureData,
	GPanel00008_GetPositionChild,
	GPanel00008_SetNoResponseBaseArea,
	GPanel00008_GetNoResponseBaseArea,
	GPanel00008_SetReleaseType,
	GPanel00008_GetReleaseType,
	GPanel00008_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00008_VMT *GWGetGPanel00008VMT( void )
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
 *	<Explanation>	:	GPanel00008オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00008* GWNewGPanel00008( void )
{
	unsigned char ucType,ucPlane;
	GPanel00008 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00008*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00008));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00008) );
	GWInitGPanel00008( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00008* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GPanel00008オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00008( GPanel00008* pSelf )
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
GClassMP( GPanel00008 )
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
GBaseWindow* GPanel00008_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GPanel00008*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GPanel00008 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GPanel00008_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00008_VMT,pSelf )->AddChild( pSelf, pChild );
		((GPanel00008*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}

	/*初期処理*/
	Initialize_GPanel00008(pSelf);

	return TRUE;
}


long GPanel00008_GButton00000OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00000OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00000OnRelease)

	/*登録ﾓﾆﾀﾎﾞﾀﾝ押下*/
	RegistMonBtnOnRelease(pSelf, GPanel00008_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00008_ScrNo);
	/*後始末*/
	Terminate_GPanel00008(pSelf);

	return TRUE;
}

long GPanel00008_GButton00001OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00001OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00001OnRelease)

	/*連続ﾓﾆﾀﾎﾞﾀﾝ押下*/
	ContMonBtnOnRelease(pSelf, GPanel00008_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00008_ScrNo);
	/*後始末*/
	Terminate_GPanel00008(pSelf);

	return TRUE;
}

long GPanel00008_GButton00003OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00003OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00003OnRelease)

	/*ｽｲｯﾁﾎﾞｯｸｽﾎﾞﾀﾝ押下*/
	SwitchBoxBtnOnRelease(pSelf, GPanel00008_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00008_ScrNo);
	/*後始末*/
	Terminate_GPanel00008(pSelf);

	return TRUE;
}

long GPanel00008_GButton00004OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00004OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00004OnRelease)

	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ終了ﾎﾞﾀﾝ押下*/
	EndDevMonBtnOnRelease(pSelf, GPanel00008_ScrNo);

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00008_ScrNo);
	/*後始末*/
	Terminate_GPanel00008(pSelf);

	return TRUE;
}

long GPanel00008_GButton00007OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GButton00007OnRelease)

	/* NJシリーズ対応 START[2010.02.24 adachi] */
	PUF_DMON_INFO 	pDmInf;				/* 2010.02.24 adachi */
	short			nret;		/* 戻り値            */

	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmErrInf;
	
	/* ホストがNJの場合、故障解除処理をスキップすること。 */	
	if ( pDmInf->nPlcType != OMPLC_NJ1 ){
		/*故障解除ﾎﾞﾀﾝ押下*/
		ErrCancelBtnOnRelease(pSelf);
	}
	/* NJシリーズ対応 END[2010.02.24 adachi] */
	return TRUE;
}

long GPanel00008_GTextBox00005OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GTextBox00005OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GTextBox00005OnRelease)

	/*ﾎｽﾄ選択押下*/
	SelectHost(pSelf, 0, GPanel00008_ScrNo);

	return TRUE;
}

long GPanel00008_GTextBox00006OnRelease(GPanel00008 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GTextBox00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_GTextBox00006OnRelease)

	/*ﾓｰﾄﾞ選択押下*/
	SelectMode(pSelf, 0, GPanel00008_ScrNo);

	return TRUE;
}


void GPanel00008_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_OnCreate)

	/*OnCreateﾊﾝﾄﾞﾗ*/
	OnCreateDevMonProc(pSelf, GPanel00008_ScrNo);

	return;
}

void GPanel00008_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_PreDelete)

	/*PreDeleteﾊﾝﾄﾞﾗ*/
	PreDeleteDevMonProc(pSelf, GPanel00008_ScrNo);

	return;
}

void GPanel00008_OnTimer( void *pSelf, unsigned short usTimerID )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_OnTimer)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GPanel00008_OnTimer)

	/*ﾀｲﾏ停止*/
	StopDevMonTimer(pSelf, GPanel00008_ScrNo);
	/*OnTimerﾊﾝﾄﾞﾗ*/
	OnTimerDevMonProc(pSelf, usTimerID);
	/*表示更新*/
	SetInitData(pSelf);
	SetData(pSelf);
	/*ﾀｲﾏ起動*/
	StartDevMonTimer(pSelf, GPanel00008_ScrNo);

	return;
}

/**************************************************************************/
/***																	***/
/***	以降、ﾊﾝﾄﾞﾗ用関数												***/
/***																	***/
/**************************************************************************/
static	void	Initialize_GPanel00008(void *pSelf)
{
	WORD		i;
	void		*pCtrl		= NULL;
	/*表示画面保存*/
	setSaveScreenNo(GPanel00008_ScrNo);
	/*制御する表示ｵﾌﾞｼﾞｪｸﾄをｸﾞﾛｰﾊﾞﾙに保存*/
	for (i = 0; i < DEVMON_ERRINFO_ITEM_MAX; i++) {
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelErrInfoItemID[i]);
		setErrInfoItemPtr(pCtrl, i);
	}
	for (i = 0; i < getErrInfoMaxCnt(); i++) {
		pCtrl = (void*)GetMyVmt->GetChildAt(pSelf, gwPanelErrInfoDataID[i]);
		setErrInfoDataPtr(pCtrl, i);
	}
	/*初期化処理*/
	InitializePanel(pSelf);
	/*初期表示*/
	SetInitData(pSelf);
}

static	void	Terminate_GPanel00008(void *pSelf)
{
	WORD		i;
	/*ｸﾞﾛｰﾊﾞﾙの制御ｵﾌﾞｼﾞｪｸﾄをｸﾘｱ*/
	for (i = 0; i < DEVMON_ERRINFO_ITEM_MAX; i++) {
		setErrInfoItemPtr(NULL, i);
	}
	for (i = 0; i < ERRINFO_ITEM_NUM_MAX; i++) {
		setErrInfoDataPtr(NULL, i);
	}
}

static	void	SetInitData(void *pSelf)
{
	IndicateErrInfoHost(pSelf);
	ClearData(pSelf);
}

static	void	SetData(void *pSelf)
{
	IndicateErrInfoMode(pSelf);
	IndicateErrInfoData(pSelf);
}

static	void	IndicateErrInfoHost(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getErrInfoItemPtr(DEVMON_ERRINFO_ITEM_HOST);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		GTCHAR			szText[1] = {'\0'};			/* NULL文字の用意[2010.02.24 adachi] */

		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmErrInf;
		
		/* NJｼﾘｰｽﾞ対応 START[2010.02.24 adachi] */
		/* NEXﾎｽﾄなら何も表示しないようにする。ﾎｽﾄ選択画面では表示され、選択することができるので要注意。 */
		if ( pDmInf->nPlcType != OMPLC_NJ1 ){
			/*ﾎｽﾄ選択済みならばﾎｽﾄ名を表示する*/
			if (pDmInf->nFlg) {
				/*共有ﾒﾓﾘより設定値取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								AD_DMERRHOST,
								gulErrInfoItemReadNum[DEVMON_ERRINFO_ITEM_HOST],
								(short*)szWork
								);
	#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
	#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
	#endif	/*#ifdef _UNICODE*/
			}
			/*設定値表示*/
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
		else{
			/*NJｼﾘｰｽﾞの場合、NULL文字をｾｯﾄ*/
			GTextBox_SetString((GTextBox*)pCtrl, szText);
		}
		/* NJｼﾘｰｽﾞ対応 END[2010.02.24 adachi] */
	}
}

static	void	IndicateErrInfoMode(void *pSelf)
{
	void			*pCtrl = NULL;
	/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
	pCtrl = getErrInfoItemPtr(DEVMON_ERRINFO_ITEM_MODE);
	if (NULL != pCtrl) {
		PUF_DMON_INFO 	pDmInf = NULL;
		GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
		char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
		GTCHAR			szText[1] = {'\0'};			/* NULL文字の用意[2010.02.24 adachi] */

		/*ﾓﾆﾀ情報取得*/
		pDmInf = &(getDmonConf())->uf_DmErrInf;

		/* NJｼﾘｰｽﾞ対応 START[2010.02.24 adachi] */
		/* NEXﾎｽﾄなら何も表示しないようにする。ﾎｽﾄ選択画面では表示され、選択することができるので要注意。 */
		if ( pDmInf->nPlcType != OMPLC_NJ1 ){
			/*ﾎｽﾄ選択済みなら表示する*/
			if (pDmInf->nFlg) {
				/*共有ﾒﾓﾘより設定値取得*/
				VLA_EvntRead(
								SMEM_OM_SYS,
								AD_DMERRMODE,
								gulErrInfoItemReadNum[DEVMON_ERRINFO_ITEM_MODE],
								(short*)szWork
								);
	#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
	#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
	#endif	/*#ifdef _UNICODE*/
			}
			/*設定値表示*/
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
		else{
			/*NJｼﾘｰｽﾞの場合、NULL文字をｾｯﾄ*/
			GTextBox_SetString((GTextBox*)pCtrl, szText);
		}
		/* NJｼﾘｰｽﾞ対応 END[2010.02.24 adachi] */
	}	
}

static	void	IndicateErrInfoData(void *pSelf)
{
	void			*pCtrl = NULL;
	PUF_DMON_INFO 	pDmInf = NULL;
	GTCHAR			szTextBuf[DATATRACE_MAX_BUFF] = {0};
	char			szWork[DATATRACE_MAX_BUFF * 2] = {0};
	GTCHAR			szText[1] = {'\0'};			/* NULL文字の用意[2010.02.24 adachi] */

	/*ﾓﾆﾀ情報取得*/
	pDmInf = &(getDmonConf())->uf_DmErrInf;

	/*表示行数分処理実行*/
	for (WORD i = 0; i < getErrInfoMaxCnt(); i++) {
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getErrInfoDataPtr(i);
		if (NULL != pCtrl) {
			/*ﾊﾞｯﾌｧ初期化*/
			memset(szTextBuf, '\0', sizeof(szTextBuf));
			memset(szWork, '\0', sizeof(szWork));
			/*ﾃﾞｰﾀがあるもののみ表示*/
			if (pDmInf->nErrCnt > i) {
				/* NJｼﾘｰｽﾞ対応 START[2010.02.24 adachi] */
				/* NEXﾎｽﾄなら何も表示しないようにする。ﾎｽﾄ選択画面では表示され、選択することができるので要注意。 */
				if ( pDmInf->nPlcType != OMPLC_NJ1 ){
					/*ﾎｽﾄ選択済みなら表示する*/
					if (pDmInf->nFlg) {
						/*共有ﾒﾓﾘより設定値取得*/
						VLA_EvntRead(
										SMEM_OM_SYS,
										AD_DMERRINFO + (OFF_DMERR * i),
										gulErrInfoDataReadNum[0],
										(short*)szWork
										);
		#ifdef _UNICODE
						MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
		#else	/*#ifdef _UNICODE*/
						strcpy(szTextBuf, szWork);
		#endif	/*#ifdef _UNICODE*/
					}
					/*ﾃﾞｰﾀ表示*/
					GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
				}
				else{
					GTextBox_SetString((GTextBox*)pCtrl, szText);
				}
			}
		}
	}
}

static	void	ClearData(void *pSelf)
{
	void			*pCtrl = NULL;
	GTCHAR			szTextBuf[8] = {0};
	/*表示行数分処理実行*/
	for (WORD i = 0; i < getErrInfoMaxCnt(); i++) {
		/*表示ｵﾌﾞｼﾞｪｸﾄ取得*/
		pCtrl = getErrInfoDataPtr(i);
		if (NULL != pCtrl) {
			/*表示ｸﾘｱ*/
			GTextBox_SetString((GTextBox*)pCtrl, szTextBuf);
		}
	}
}

#ifdef __cplusplus
};
#endif
