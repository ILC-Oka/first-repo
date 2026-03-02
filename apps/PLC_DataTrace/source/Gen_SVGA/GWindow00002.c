#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00002.h"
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

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"

#include "CommonDataTrace.h"

/**************************************************************************/
/***	関数(別ﾌｧｲﾙ)													***/
/**************************************************************************/
GTCHAR*	GPIstrcat( GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrncat( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrcmp( const GTCHAR *pString1, const GTCHAR *pString2 );
int		GPIstricmp( const GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrcpy( GTCHAR *pString1, const GTCHAR *pString2 );
GTCHAR*	GPIstrncpy( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrncmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIstrnicmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount );
int		GPIsprintf( GTCHAR *pBuffer, const GTCHAR *pFormat, ... );
int		GPIsscanf( const GTCHAR *pBuffer, const GTCHAR *pFormat, ... );
short	GetCountWCharString(LPWSTR lpwString, short nMaxCount);

#ifdef __cplusplus
extern "C" {
#endif

#include "GWindow00002.prc"

/**************************************************************************/
/***	定数															***/
/**************************************************************************/
enum {
	INPUT_0 = 0,
	INPUT_1,
	INPUT_2,
	INPUT_3,
	INPUT_4,
	INPUT_5,
	INPUT_6,
	INPUT_7,
	INPUT_8,
	INPUT_9,
	INPUT_P,	/*ﾋﾟﾘｵﾄﾞ	*/
	INPUT_S,	/*+-		*/
	INPUT_BS,	/*BS		*/
	INPUT_CLR,	/*CLR		*/
	INPUT_L,	/*<-		*/
	INPUT_R		/*->		*/
};

static	WORD	gwPanelTextDisp		=	IDX_GWINDOW00002_GTEXTBOX00006;
static	WORD	gwPanelTextInput	=	IDX_GWINDOW00002_GTEXTBOX00030;
static	WORD	gwPanelTextMax		=	IDX_GWINDOW00002_GTEXTBOX00004;	/*最大値*/
static	WORD	gwPanelTextMin		=	IDX_GWINDOW00002_GTEXTBOX00005;	/*最小値*/

/**************************************************************************/
/***	変数															***/
/**************************************************************************/
/*入力表示ｺﾝﾄﾛｰﾙ	*/
static	GTextBox	*gpTxtDisp		= NULL;
static	GTextBox	*gpTxtInput		= NULL;
static	BOOL		gbTenkeyInit	= FALSE;

/**************************************************************************/
/***	関数															***/
/**************************************************************************/
static	void	InitNumInput(void *pSelf);
static	void	InitInputCtrl(void *pSelf);
static	void	InitMaxMin(void *pSelf);
static	void	InitPosition(void *pSelf);
static	void	AddNumInput(void *pSelf, WORD wType);
static	void	EnterBtnOnRelease(void *pSelf);
static	void	CancelBtnOnRelease(void *pSelf);

static	void		setDispCtrl(GTextBox *pText)	{gpTxtDisp = pText;		};
static	GTextBox*	getDispCtrl(void)				{return(gpTxtDisp);		};
static	void		setInputCtrl(GTextBox *pText)	{gpTxtInput = pText;	};
static	GTextBox*	getInputCtrl(void)				{return(gpTxtInput);	};
static	void		setTenkeyInit(BOOL bFlg)		{gbTenkeyInit = bFlg;	};
static	BOOL		getTenkeyInit(void)				{return(gbTenkeyInit);	};

//{{FUNCTION_TABLE_TABLE
static const GWindow00002_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00002_MessageProcedure,
	GWindow00002_CallBackMessageProcedure,
	GWindow00002_GetType,
	GWindow00002_GetID,
	GWindow00002_GetXPosition,
	GWindow00002_GetYPosition,
	GWindow00002_GetPosition,
	GWindow00002_GetWidth,
	GWindow00002_GetHeight,
	GWindow00002_GetSize,
	GWindow00002_SetBounds,
	GWindow00002_GetBounds,
	GWindow00002_CalcClientRect,
	GWindow00002_GetClientRect,
	GWindow00002_ClientToScreen,
	GWindow00002_GetStyle,
	GWindow00002_SetVisibleStatus,
	GWindow00002_GetVisibleStatus,
	GWindow00002_SetEnableStatus,
	GWindow00002_GetEnableStatus,
	GWindow00002_SetConsumableStatus,
	GWindow00002_GetConsumableStatus,
	GWindow00002_SetCaptionStatus,
	GWindow00002_GetCaptionStatus,
	GWindow00002_SetFocusStatus,
	GWindow00002_GetFocusStatus,
	GWindow00002_SetStyleStatus,
	GWindow00002_GetStyleStatus,
	GWindow00002_SetParent,
	GWindow00002_GetParent,
	GWindow00002_SetFocusInformation,
	GWindow00002_GetFocusInformation,
	GWindow00002_Create,
	GWindow00002_Delete,
	GWindow00002_ImportProperty,
	GWindow00002_ExportProperty,
	GWindow00002_Paint,
	GWindow00002_OnDraw,
	GWindow00002_OnNcDraw,
	GWindow00002_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00002_MouseMove,
	GWindow00002_OnMouseMove,
	GWindow00002_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00002_LButtonPress,
	GWindow00002_OnLButtonPress,
	GWindow00002_OnNcLButtonPress,
	GWindow00002_LButtonRelease,
	GWindow00002_OnLButtonRelease,
	GWindow00002_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00002_RButtonPress,
	GWindow00002_OnRButtonPress,
	GWindow00002_OnNcRButtonPress,
	GWindow00002_RButtonRelease,
	GWindow00002_OnRButtonRelease,
	GWindow00002_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00002_KeyPress,
	GWindow00002_KeyRelease,
	GWindow00002_SetFocus,
	GWindow00002_KillFocus,
	GWindow00002_Timer,
	GWindow00002_User,
	GWindow00002_Char,
	GWindow00002_Close,
	GWindow00002_DeleteChild,
	GWindow00002_SetMemorySpace,
	GWindow00002_GetMemorySpace,
	GWindow00002_SetDrawForceStatus,
	GWindow00002_GetDrawForceStatus,
	GWindow00002_SetRedrawStatus,
	GWindow00002_GetRedrawStatus,
	GWindow00002_ClearDrawStatus,
	GWindow00002_AddDirtyRect,
	GWindow00002_SetPrevTimerObject,
	GWindow00002_GetPrevTimerObject,
	GWindow00002_SetNextTimerObject,
	GWindow00002_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00002_AddDirtyRectLayer,
	GWindow00002_SetDrawForceStatusLayer,
	GWindow00002_GetDrawForceStatusLayer,
	GWindow00002_SetRedrawStatusLayer,
	GWindow00002_GetRedrawStatusLayer,
	GWindow00002_SetLayerID,
	GWindow00002_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00002_HoldImageData,
	GWindow00002_GetImageData,
	GWindow00002_CleanImageData,
	GWindow00002_Active,
	GWindow00002_OnActive,
	GWindow00002_SetActiveStatus,
	GWindow00002_GetActiveStatus,

	GWindow00002_OnCreate,
	GWindow00002_PreDelete,
	GWindow00002_PreKeyPress,
	GWindow00002_PreKeyRelease,
	GWindow00002_OnUser,
	GWindow00002_PrePress,
	GWindow00002_PreRelease,
	GWindow00002_PrePaint,
	GWindow00002_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00002_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00002_OnUpdateDB,
	GWindow00002_IsMousePointInBounds,

	GWindow00002_SetBackGroundDesign,
	GWindow00002_GetBackGroundDesign,
	GWindow00002_CreateChildren,
	GWindow00002_AddChild,
	GWindow00002_DeleteAllChildren,
	GWindow00002_GetChild,
	GWindow00002_GetChildList,
	GWindow00002_DrawChildren,
	GWindow00002_DrawBackGround,
	GWindow00002_SetActiveChild,
	GWindow00002_GetActiveChild,
	GWindow00002_EndModal,
	GWindow00002_AddBlinkControl,
	GWindow00002_RemoveBlinkControl,
	GWindow00002_AddScrollControl,
	GWindow00002_RemoveScrollControl,
	GWindow00002_SetPictureData,
	GWindow00002_GetPictureData,
	GWindow00002_GetPositionChild,
	GWindow00002_SetNoResponseBaseArea,
	GWindow00002_GetNoResponseBaseArea,
	GWindow00002_SetReleaseType,
	GWindow00002_GetReleaseType,
	GWindow00002_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00002_VMT *GWGetGWindow00002VMT( void )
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
 *	<Explanation>	:	GWindow00002オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00002* GWNewGWindow00002( void )
{
	unsigned char ucType,ucPlane;
	GWindow00002 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00002*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00002));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00002) );
	GWInitGWindow00002( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00002* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00002オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00002( GWindow00002* pSelf )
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
GClassMP( GWindow00002 )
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
GBaseWindow* GWindow00002_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00002*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00002 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00002_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00002_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
		((GWindow00002*)pSelf)->m_pObjectTable[i] = pChild;
	}

	return TRUE;
}


long GWindow00002_GButton00007OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00007OnRelease)
	/*「7」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_7);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00007OnRelease)
	return TRUE;
}

long GWindow00002_GButton00008OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00008OnRelease)
	/*「8」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_8);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00008OnRelease)
	return TRUE;
}

long GWindow00002_GButton00009OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00009OnRelease)
	/*「9」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_9);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00009OnRelease)
	return TRUE;
}

long GWindow00002_GButton00010OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00010OnRelease)
	/*「4」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_4);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00010OnRelease)
	return TRUE;
}

long GWindow00002_GButton00011OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00011OnRelease)
	/*「5」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_5);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00011OnRelease)
	return TRUE;
}

long GWindow00002_GButton00012OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00012OnRelease)
	/*「6」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_6);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00012OnRelease)
	return TRUE;
}

long GWindow00002_GButton00013OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00013OnRelease)
	/*「1」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_1);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00013OnRelease)
	return TRUE;
}

long GWindow00002_GButton00014OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00014OnRelease)
	/*「2」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_2);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00014OnRelease)
	return TRUE;
}

long GWindow00002_GButton00015OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00015OnRelease)
	/*「3」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_3);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00015OnRelease)
	return TRUE;
}

long GWindow00002_GButton00016OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00016OnRelease)
	/*「0」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_0);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00016OnRelease)
	return TRUE;
}

long GWindow00002_GButton00017OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00017OnRelease)
	/*「.」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_P);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00017OnRelease)
	return TRUE;
}

long GWindow00002_GButton00018OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00018OnRelease)
	/*「+-」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_S);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00018OnRelease)
	return TRUE;
}

long GWindow00002_GButton00019OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00019OnRelease)
	/*「BS」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_BS);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00019OnRelease)
	return TRUE;
}

long GWindow00002_GButton00020OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00020OnRelease)
	/*「CLR」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_CLR);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00020OnRelease)
	return TRUE;
}

long GWindow00002_GButton00021OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00021OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00021OnRelease)
	CancelBtnOnRelease(pSelf);
	return TRUE;
}

long GWindow00002_GButton00022OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00022OnRelease)
	EnterBtnOnRelease(pSelf);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00022OnRelease)
	return TRUE;
}

long GWindow00002_GButton00023OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00023OnRelease)
	/*「<-」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_L);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00023OnRelease)
	return TRUE;
}

long GWindow00002_GButton00024OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00024OnRelease)
	/*「->」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_R);
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00024OnRelease)
	return TRUE;
}

long GWindow00002_GButton00025OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00025OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00025OnRelease)
	/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動ﾓｰﾄﾞ設定	*/
	setMoveMode(TRUE);
	/*移動対象に自身を設定	*/
	setMovePopupObject(pSelf);
	return TRUE;
}

long GWindow00002_GButton00026OnRelease(GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00026OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_GButton00026OnRelease)
	CancelBtnOnRelease(pSelf);
	return TRUE;
}


void GWindow00002_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_OnCreate)

	/*初期化処理実行*/
	InitNumInput(pSelf);

	return;
}

void GWindow00002_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00002_PreDelete)

	GScreen_AddRefreshRect(GWGetScreen(), NULL, GW_REFRESH_BGERASE);

	return;
}

static	void	InitNumInput(void *pSelf)
{
	/*入力値表示ｺﾝﾄﾛｰﾙ初期化	*/
	InitInputCtrl(pSelf);
	/*最大・最小値表示初期化	*/
	InitMaxMin(pSelf);
	/*表示位置初期化			*/
	InitPosition(pSelf);
	/*初期化ﾌﾗｸﾞON*/
	setTenkeyInit(TRUE);
}

static	void	InitInputCtrl(void *pSelf)
{
	GTextBox	*pText = NULL;
	/*数値表示用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GWindow00002_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextDisp);
	/*数値表示用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ保存*/
	setDispCtrl(pText);
	/*数値入力用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GWindow00002_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextInput);
	/*数値入力用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ保存*/
	setInputCtrl(pText);
}

static	void	InitMaxMin(void *pSelf)
{
	GTCHAR			szTextBuf[64] = {0};
	char			szWork[128] = {0};
#ifdef _UNICODE
	char			szVal[128] = {0};
#endif	/*#ifdef _UNICODE*/
	GTextBox		*pTextMax = NULL,
					*pTextMin = NULL;
	/*数値表示・入力ｺﾝﾄﾛｰﾙﾌﾞｼﾞｪｸﾄ制御*/
	if (NULL != getInputCtrl()) {					/*入力用ｺﾝﾄﾛｰﾙ非表示*/
		GTextBox_SetVisibleStatus(getInputCtrl(), FALSE);
	}
	if (NULL != getDispCtrl()) {					/*表示用ｺﾝﾄﾛｰﾙ表示*/
		GTextBox_SetVisibleStatus(getDispCtrl(), TRUE);
	}
	/*各ｺﾝﾄﾛｰﾙﾌﾞｼﾞｪｸﾄ取得*/
	pTextMax = (GTextBox*)GWGetVmt(GWindow00002_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextMax);	/*最大値*/
	pTextMin = (GTextBox*)GWGetVmt(GWindow00002_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextMin);	/*最小値*/
	/*指定ﾀｲﾌﾟ取得*/
	WORD	wType = getNumInputType();
	/*ﾀｲﾌﾟ別に処理実行	*/
	switch (wType) {
	case INPUTTYPE_WORD:		/*10進数	*/
		{
			WORD		wMax = (WORD)getNumInputMax();
			WORD		wMin = (WORD)getNumInputMin();
			/*最大値表示*/
			if (NULL != pTextMax) {
				sprintf(szWork, getNumInputFormat(wType), wMax);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, getNumInputFormat(wType), wMin);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*桁数ﾁｪｯｸ*/
			sprintf(szWork, getNumInputFormat(wType), wMax);	/*最大値文字列*/
			if (getNumInputDigit(wType) != strlen(szWork)) {
				setNumInputDigit(wType, (WORD)strlen(szWork));
			}
			else {
				setNumInputDigit(wType, WORD_INPUT_MAX_DIGIT);
			}
			/*現在値表示*/
			sprintf(szWork, getNumInputFormat(wType), (WORD)getNumInputVal());
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			if (NULL != getInputCtrl()) {
				GTextBox_SetString(getInputCtrl(), szTextBuf);
			}
			if (NULL != getDispCtrl()) {
				GTextBox_SetString(getDispCtrl(), szTextBuf);
			}
		}
		break;
	case INPUTTYPE_SHORT:		/*符号付き10進数*/
		{
			short		sMax = (short)getNumInputMax();
			short		sMin = (short)getNumInputMin();
			/*最大値表示*/
			if (NULL != pTextMax) {
				sprintf(szWork, getNumInputFormat(wType), sMax);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, getNumInputFormat(wType), sMin);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*桁数ﾁｪｯｸ*/
			if (sMin < 0) {				/*-なら+に変換*/
				sMin = sMin * (-1);
			}
			if (sMax < sMin) {			/*最小値の方が桁数が多いなら入れ替え*/
				sMax = sMin;
			}
			sprintf(szWork, getNumInputFormat(wType), sMax);	/*最大値文字列*/
			if (getNumInputDigit(wType) != strlen(szWork)) {
				setNumInputDigit(wType, (WORD)strlen(szWork));
			}
			else {
				setNumInputDigit(wType, SHORT_INPUT_MAX_DIGIT);
			}
			/*現在値表示*/
			sprintf(szWork, getNumInputFormat(wType), (short)getNumInputVal());
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			if (NULL != getInputCtrl()) {
				GTextBox_SetString(getInputCtrl(), szTextBuf);
			}
			if (NULL != getDispCtrl()) {
				GTextBox_SetString(getDispCtrl(), szTextBuf);
			}
		}
		break;
	case INPUTTYPE_REAL:		/*実数		*/
		{
			/*最大値表示*/
			if (NULL != pTextMax) {
				sprintf(szWork, getNumInputFormat(wType), getNumInputMax());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, getNumInputFormat(wType), getNumInputMin());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, getNumInputFormat(wType), getNumInputVal());
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			if (NULL != getInputCtrl()) {
				GTextBox_SetString(getInputCtrl(), szTextBuf);
			}
			if (NULL != getDispCtrl()) {
				GTextBox_SetString(getDispCtrl(), szTextBuf);
			}
		}
		break;
	case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
		{
			/*最大値表示*/
			if (NULL != pTextMax) {
				sprintf(szWork, getNumInputFormat(wType), getNumInputMax());
#ifdef _UNICODE
				EraseSpace(szVal, szWork, sizeof(szVal));
				MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				EraseSpace(szTextBuf, szWork, sizeof(szTextBuf));
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, getNumInputFormat(wType), getNumInputMin());
#ifdef _UNICODE
				EraseSpace(szVal, szWork, sizeof(szVal));
				MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				EraseSpace(szTextBuf, szWork, sizeof(szTextBuf));
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, getNumInputFormat(wType), getNumInputVal());
#ifdef _UNICODE
			EraseSpace(szVal, szWork, sizeof(szTextBuf));
			MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			if (NULL != getInputCtrl()) {
				GTextBox_SetString(getInputCtrl(), szTextBuf);
			}
			if (NULL != getDispCtrl()) {
				GTextBox_SetString(getDispCtrl(), szTextBuf);
			}
		}
		break;
	case INPUTTYPE_ADDR:		/*ｱﾄﾞﾚｽ		*/
	case INPUTTYPE_BIT:			/*ﾋﾞｯﾄ位置	*/
		{
			WORD		wVal = 0;
			/*最大値表示*/
			if (NULL != pTextMax) {
				wVal = (WORD)getNumInputMax();
				sprintf(szWork, getNumInputFormat(wType), wVal);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				wVal = (WORD)getNumInputMin();
				sprintf(szWork, getNumInputFormat(wType), wVal);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, getNumInputFormat(wType), (WORD)getNumInputVal());
#ifdef _UNICODE
			MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
			strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
			if (NULL != getInputCtrl()) {
				GTextBox_SetString(getInputCtrl(), szTextBuf);
			}
			if (NULL != getDispCtrl()) {
				GTextBox_SetString(getDispCtrl(), szTextBuf);
			}
		}
		break;
	}
}

static	void	InitPosition(void *pSelf)
{
	GRect		rectR = {0};
	/*移動すべきかﾁｪｯｸ	*/
	if (TRUE == IsMoveRect()) {
		/*移動先基準ｺﾝﾄﾛｰﾙ座標取得*/
		rectR = getMoveRect();
		/*移動対象に自身を設定	*/
		setMovePopupObject(pSelf);
		/*移動					*/
		MovePopup((long)(rectR.nXmin), (long)(rectR.nYmax));
		/*移動先基準ｺﾝﾄﾛｰﾙ座標初期化*/
		InitMoveRect();
	}
}

static void AddNumInput(void *pSelf, WORD wInput)
{
	GTCHAR		szStr[128]	= {0};
	GTCHAR		szWrk[64] = {0};
	char		cBuff[128]	= {0};
	/*初期化ﾁｪｯｸ*/
	if (TRUE == getTenkeyInit()) {
		/*数値表示・入力ｺﾝﾄﾛｰﾙﾌﾞｼﾞｪｸﾄ制御*/
		if (NULL != getInputCtrl()) {					/*入力用ｺﾝﾄﾛｰﾙ表示*/
			GTextBox_SetVisibleStatus(getInputCtrl(), TRUE);
		}
		if (NULL != getDispCtrl()) {					/*表示用ｺﾝﾄﾛｰﾙ非表示*/
			GTextBox_SetVisibleStatus(getDispCtrl(), FALSE);
		}
		/*初めては現在値を初期化*/
		GTextBox_SetString(getInputCtrl(), szWrk);
		setTenkeyInit(FALSE);
	}
	/*指定ﾀｲﾌﾟ取得*/
	WORD	wType = getNumInputType();
	/*ｺﾝﾄﾛｰﾙを入力ﾓｰﾄﾞに変更*/
	GTextBox_SetEnableStatus(getInputCtrl(), TRUE);
	GTextBox_SetFocus(getInputCtrl());
	/*入力毎に処理実施*/
	switch (wInput) {
	case INPUT_0:	/*0～9*/
	case INPUT_1:
	case INPUT_2:
	case INPUT_3:
	case INPUT_4:
	case INPUT_5:
	case INPUT_6:
	case INPUT_7:
	case INPUT_8:
	case INPUT_9:
		{
			unsigned short	unCode = (unsigned short)(wInput + 0x30);
			GTextBox_Char(getInputCtrl(), unCode, 0);
		}
		break;
	case INPUT_P:	/*ﾋﾟﾘｵﾄﾞ	*/
		{
			switch (wType) {
			case INPUTTYPE_REAL:		/*実数		*/
			case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
				/*現在の入力ﾃﾞｰﾀ取得*/
				GTextBox_GetString(getInputCtrl(), szWrk, sizeof(szWrk));
#ifdef _UNICODE
				WideCharToMultiByte(0, 0, szWrk, -1, cBuff, sizeof(cBuff), NULL, NULL);
#else	/*#ifdef _UNICODE*/
				strcpy(cBuff, szWrk);
#endif	/*#ifdef _UNICODE*/
				/*すでに入力済みかﾁｪｯｸ*/
				if ((0 < strlen(cBuff)) && (NULL == strstr(cBuff, "."))) {
					/*未入力なので設定*/
					GTextBox_Char(getInputCtrl(), (unsigned short)'.', 0);
				}
				break;
			default:
				break;
			}
		}
		break;
	case INPUT_S:	/*+-		*/
		{
			switch (wType) {
			case INPUTTYPE_REAL:		/*実数		*/
			case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
			case INPUTTYPE_SHORT:		/*符号付き10進数*/
				/*現在の入力ﾃﾞｰﾀ取得*/
				GTextBox_GetString(getInputCtrl(), szWrk, sizeof(szWrk));
#ifdef _UNICODE
				WideCharToMultiByte(0, 0, szWrk, -1, cBuff, sizeof(cBuff), NULL, NULL);
#else	/*#ifdef _UNICODE*/
				strcpy(cBuff, szWrk);
#endif	/*#ifdef _UNICODE*/
				/*先頭に'-'があるかﾁｪｯｸ*/
				if ('-' == cBuff[0]) {
					/*先頭が'-'の場合は、'-'を削除*/
					GPIstrcpy(szStr, &szWrk[1]);
					GTextBox_SetString(getInputCtrl(), szStr);
				}
				else {
					/*先頭が'-'でない場合は、'-'を先頭に追加*/
					if (GetCountWCharString((LPWSTR)szWrk, 64) < getInputCtrl()->ulLimitLength) {
#ifdef _UNICODE
						memset(cBuff, '\0', sizeof(cBuff));
						cBuff[0] = '-';
						MultiByteToWideChar(0, 0, cBuff, -1, szStr, sizeof(szStr)/sizeof(szStr[0]));
#else	/*#ifdef _UNICODE*/
						szStr[0] = '-';
#endif	/*#ifdef _UNICODE*/
						GPIstrcat(szStr, szWrk);
						GTextBox_SetString(getInputCtrl(), szStr);
					}
				}
				break;
			default:
				break;
			}
		}
		break;
	case INPUT_BS:	/*BS		*/
		GTextBox_KeyPress(getInputCtrl(), GK_BACKSPACE, 0);
		break;
	case INPUT_CLR:	/*CLR		*/
		GTextBox_SetString(getInputCtrl(), szWrk);
		break;
	case INPUT_L:	/*<-		*/
		GTextBox_KeyPress(getInputCtrl(), GK_LEFT, 0);
		break;
	case INPUT_R:	/*->		*/
		GTextBox_KeyPress(getInputCtrl(), GK_RIGHT, 0);
		break;
	}

EXIT_AddNumInput:;
	return;
}

static void EnterBtnOnRelease(void *pSelf)
{
	GTCHAR		szNumInputVal[64] = {0};
	char		szNum[128 + 2] = {0};
	short		sRet = RET_OK;
	/**********************************/
	/***	ENTERﾎﾞﾀﾝ押下			***/
	/**********************************/
	/*入力文字列取得	*/
	GTextBox_GetString(getInputCtrl(), szNumInputVal, sizeof(szNumInputVal));
#ifdef _UNICODE
	WideCharToMultiByte(0, 0, szNumInputVal, -1, szNum, sizeof(szNum), NULL, NULL);
#else	/*#ifdef _UNICODE*/
	strcpy(szNum, szNumInputVal);
#endif	/*#ifdef _UNICODE*/
	/*入力文字列保存*/
	setNumInputStr(szNumInputVal);
	/*指定ﾀｲﾌﾟ取得*/
	WORD	wType = getNumInputType();
	/*ﾀｲﾌﾟ別に処理実行	*/
	switch (wType) {
	case INPUTTYPE_WORD:		/*10進数	*/
	case INPUTTYPE_ADDR:		/*ｱﾄﾞﾚｽ		*/
	case INPUTTYPE_BIT:			/*ﾋﾞｯﾄ位置	*/
		{
			WORD		wMax = (WORD)getNumInputMax();
			WORD		wMin = (WORD)getNumInputMin();
			/*入力を数値化		*/
			float		fVal = atof(szNum);
			/*入力値を保存*/
			setNumInputVal(fVal);
			/*範囲ﾁｪｯｸ*/
			if (fVal > (float)wMax) {
				/*error*/
				sRet = RET_MAXSCALE_ERROR;
			}
			else if (fVal < (float)wMin) {
				/*error*/
				sRet = RET_MINSCALE_ERROR;
			}
			else {
				;
			}
		}
		break;
	case INPUTTYPE_REAL:		/*実数		*/
	case INPUTTYPE_CUR:			/*ｻﾝﾌﾟﾘﾝｸﾞ時間専用	*/
		{
			float		fMax = (float)getNumInputMax();
			float		fMin = (float)getNumInputMin();
			/*入力を数値化		*/
			float		fVal = atof(szNum);
			/*入力値を保存*/
			setNumInputVal(fVal);
			/*範囲ﾁｪｯｸ*/
			if (fVal > fMax) {
				/*error*/
				sRet = RET_MAXSCALE_ERROR;
			}
			else if (fVal < fMin) {
				/*error*/
				sRet = RET_MINSCALE_ERROR;
			}
			else {
				;
			}
		}
		break;
	case INPUTTYPE_SHORT:		/*符号付き10進数*/
	default:
		{
			short		sMax = (short)getNumInputMax();
			short		sMin = (short)getNumInputMin();
			/*入力を数値化		*/
			float		fVal = atof(szNum);
			/*入力値を保存*/
			setNumInputVal(fVal);
			/*範囲ﾁｪｯｸ*/
			if (fVal > (float)sMax) {
				/*error*/
				sRet = RET_MAXSCALE_ERROR;
			}
			else if (fVal < (float)sMin) {
				/*error*/
				sRet = RET_MINSCALE_ERROR;
			}
			else {
				;
			}
		}
		break;
	}
	/*終了*/
	GWGetVmt(GWindow00002_VMT, pSelf)->EndModal(pSelf, sRet);
}

static void CancelBtnOnRelease(void *pSelf)
{
	/**********************************/
	/***	CANCELﾎﾞﾀﾝ押下			***/
	/**********************************/
	GWGetVmt(GWindow00002_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);
}


#ifdef __cplusplus
};
#endif
