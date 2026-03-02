#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWindow00018.h"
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

#include "GWindow00018.prc"

/**************************************************************************/
/***	define															***/
/**************************************************************************/
#define	HEX_INPUT_FORMAT	"%X"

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
	INPUT_A,
	INPUT_B,
	INPUT_C,
	INPUT_D,
	INPUT_E,
	INPUT_F,
	INPUT_P,	/*ﾋﾟﾘｵﾄﾞ	*/
	INPUT_S,	/*+-		*/
	INPUT_BS,	/*BS		*/
	INPUT_CLR,	/*CLR		*/
	INPUT_L,	/*<-		*/
	INPUT_R		/*->		*/
};

static	WORD	gwPanelTextDisp		=	IDX_GWINDOW00018_GTEXTBOX00005;
static	WORD	gwPanelTextInput	=	IDX_GWINDOW00018_GTEXTBOX00028;
static	WORD	gwPanelTextMax		=	IDX_GWINDOW00018_GTEXTBOX00003;	/*最大値*/
static	WORD	gwPanelTextMin		=	IDX_GWINDOW00018_GTEXTBOX00004;	/*最小値*/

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
static const GWindow00018_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GWindow00018_MessageProcedure,
	GWindow00018_CallBackMessageProcedure,
	GWindow00018_GetType,
	GWindow00018_GetID,
	GWindow00018_GetXPosition,
	GWindow00018_GetYPosition,
	GWindow00018_GetPosition,
	GWindow00018_GetWidth,
	GWindow00018_GetHeight,
	GWindow00018_GetSize,
	GWindow00018_SetBounds,
	GWindow00018_GetBounds,
	GWindow00018_CalcClientRect,
	GWindow00018_GetClientRect,
	GWindow00018_ClientToScreen,
	GWindow00018_GetStyle,
	GWindow00018_SetVisibleStatus,
	GWindow00018_GetVisibleStatus,
	GWindow00018_SetEnableStatus,
	GWindow00018_GetEnableStatus,
	GWindow00018_SetConsumableStatus,
	GWindow00018_GetConsumableStatus,
	GWindow00018_SetCaptionStatus,
	GWindow00018_GetCaptionStatus,
	GWindow00018_SetFocusStatus,
	GWindow00018_GetFocusStatus,
	GWindow00018_SetStyleStatus,
	GWindow00018_GetStyleStatus,
	GWindow00018_SetParent,
	GWindow00018_GetParent,
	GWindow00018_SetFocusInformation,
	GWindow00018_GetFocusInformation,
	GWindow00018_Create,
	GWindow00018_Delete,
	GWindow00018_ImportProperty,
	GWindow00018_ExportProperty,
	GWindow00018_Paint,
	GWindow00018_OnDraw,
	GWindow00018_OnNcDraw,
	GWindow00018_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GWindow00018_MouseMove,
	GWindow00018_OnMouseMove,
	GWindow00018_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GWindow00018_LButtonPress,
	GWindow00018_OnLButtonPress,
	GWindow00018_OnNcLButtonPress,
	GWindow00018_LButtonRelease,
	GWindow00018_OnLButtonRelease,
	GWindow00018_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GWindow00018_RButtonPress,
	GWindow00018_OnRButtonPress,
	GWindow00018_OnNcRButtonPress,
	GWindow00018_RButtonRelease,
	GWindow00018_OnRButtonRelease,
	GWindow00018_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GWindow00018_KeyPress,
	GWindow00018_KeyRelease,
	GWindow00018_SetFocus,
	GWindow00018_KillFocus,
	GWindow00018_Timer,
	GWindow00018_User,
	GWindow00018_Char,
	GWindow00018_Close,
	GWindow00018_DeleteChild,
	GWindow00018_SetMemorySpace,
	GWindow00018_GetMemorySpace,
	GWindow00018_SetDrawForceStatus,
	GWindow00018_GetDrawForceStatus,
	GWindow00018_SetRedrawStatus,
	GWindow00018_GetRedrawStatus,
	GWindow00018_ClearDrawStatus,
	GWindow00018_AddDirtyRect,
	GWindow00018_SetPrevTimerObject,
	GWindow00018_GetPrevTimerObject,
	GWindow00018_SetNextTimerObject,
	GWindow00018_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GWindow00018_AddDirtyRectLayer,
	GWindow00018_SetDrawForceStatusLayer,
	GWindow00018_GetDrawForceStatusLayer,
	GWindow00018_SetRedrawStatusLayer,
	GWindow00018_GetRedrawStatusLayer,
	GWindow00018_SetLayerID,
	GWindow00018_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GWindow00018_HoldImageData,
	GWindow00018_GetImageData,
	GWindow00018_CleanImageData,
	GWindow00018_Active,
	GWindow00018_OnActive,
	GWindow00018_SetActiveStatus,
	GWindow00018_GetActiveStatus,

	GWindow00018_OnCreate,
	GWindow00018_PreDelete,
	GWindow00018_PreKeyPress,
	GWindow00018_PreKeyRelease,
	GWindow00018_OnUser,
	GWindow00018_PrePress,
	GWindow00018_PreRelease,
	GWindow00018_PrePaint,
	GWindow00018_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GWindow00018_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GWindow00018_OnUpdateDB,
	GWindow00018_IsMousePointInBounds,

	GWindow00018_SetBackGroundDesign,
	GWindow00018_GetBackGroundDesign,
	GWindow00018_CreateChildren,
	GWindow00018_AddChild,
	GWindow00018_DeleteAllChildren,
	GWindow00018_GetChild,
	GWindow00018_GetChildList,
	GWindow00018_DrawChildren,
	GWindow00018_DrawBackGround,
	GWindow00018_SetActiveChild,
	GWindow00018_GetActiveChild,
	GWindow00018_EndModal,
	GWindow00018_AddBlinkControl,
	GWindow00018_RemoveBlinkControl,
	GWindow00018_AddScrollControl,
	GWindow00018_RemoveScrollControl,
	GWindow00018_SetPictureData,
	GWindow00018_GetPictureData,
	GWindow00018_GetPositionChild,
	GWindow00018_SetNoResponseBaseArea,
	GWindow00018_GetNoResponseBaseArea,
	GWindow00018_SetReleaseType,
	GWindow00018_GetReleaseType,
	GWindow00018_GetChildAt
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GWindow00018_VMT *GWGetGWindow00018VMT( void )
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
 *	<Explanation>	:	GWindow00018オブジェクトのメモリを確保し、初期化を実施する。
 */
GWindow00018* GWNewGWindow00018( void )
{
	unsigned char ucType,ucPlane;
	GWindow00018 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GWindow00018*)GMMemoryAlloc( ucType, ucPlane, sizeof(GWindow00018));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GWindow00018) );
	GWInitGWindow00018( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GWindow00018* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<Explanation>	:	GWindow00018オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGWindow00018( GWindow00018* pSelf )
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
GClassMP( GWindow00018 )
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
GBaseWindow* GWindow00018_GetChildAt( void *pSelf, unsigned short usIdx )
{
	if( (sizeof(pProperty)/sizeof(GBaseWindowProperty*)) > usIdx ){
		return ((GWindow00018*)pSelf)->m_pObjectTable[usIdx];
	}else{
		return NULL;
	}
}

/*
 *	<summary>		:	子オブジェクト生成処理
 *
 *	<parameter>		:	(i)GWindow00018 *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクト生成処理を実施する。
 */
short GWindow00018_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GWindow00018_VMT,pSelf )->AddChild( pSelf, pChild );
		((GWindow00018*)pSelf)->m_pObjectTable[i] = pChild;
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}
	return TRUE;
}


long GWindow00018_GButton00006OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00006OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00006OnRelease)

	/*「7」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_7);

	return TRUE;
}

long GWindow00018_GButton00007OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00007OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00007OnRelease)

	/*「8」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_8);

	return TRUE;
}

long GWindow00018_GButton00008OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00008OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00008OnRelease)

	/*「9」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_9);

	return TRUE;
}

long GWindow00018_GButton00009OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00009OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00009OnRelease)

	/*「4」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_4);

	return TRUE;
}

long GWindow00018_GButton00010OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00010OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00010OnRelease)

	/*「5」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_5);

	return TRUE;
}

long GWindow00018_GButton00011OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00011OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00011OnRelease)

	/*「6」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_6);

	return TRUE;
}

long GWindow00018_GButton00012OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00012OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00012OnRelease)

	/*「1」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_1);

	return TRUE;
}

long GWindow00018_GButton00013OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00013OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00013OnRelease)

	/*「2」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_2);

	return TRUE;
}

long GWindow00018_GButton00014OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00014OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00014OnRelease)

	/*「3」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_3);

	return TRUE;
}

long GWindow00018_GButton00015OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00015OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00015OnRelease)

	/*「0」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_0);

	return TRUE;
}

long GWindow00018_GButton00016OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00016OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00016OnRelease)

	/*「.」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_P);

	return TRUE;
}

long GWindow00018_GButton00017OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00017OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00017OnRelease)

	/*「+-」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_S);

	return TRUE;
}

long GWindow00018_GButton00018OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00018OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00018OnRelease)

	/*「BS」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_BS);

	return TRUE;
}

long GWindow00018_GButton00019OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00019OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00019OnRelease)

	/*「CLR」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_CLR);

	return TRUE;
}

long GWindow00018_GButton00020OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00020OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00020OnRelease)

	CancelBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00018_GButton00021OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00021OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00021OnRelease)

	EnterBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00018_GButton00022OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00022OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00022OnRelease)

	/*「<-」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_L);

	return TRUE;
}

long GWindow00018_GButton00023OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00023OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00023OnRelease)

	/*「->」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_R);

	return TRUE;
}

long GWindow00018_GButton00024OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00024OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00024OnRelease)

	/*ﾎﾟｯﾌﾟｱｯﾌﾟ移動ﾓｰﾄﾞ設定	*/
	setMoveMode(TRUE);
	/*移動対象に自身を設定	*/
	setMovePopupObject(pSelf);

	return TRUE;
}

long GWindow00018_GButton00025OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00025OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00025OnRelease)

	CancelBtnOnRelease(pSelf);

	return TRUE;
}

long GWindow00018_GButton00029OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00029OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00029OnRelease)

	/*「A」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_A);

	return TRUE;
}

long GWindow00018_GButton00030OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00030OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00030OnRelease)

	/*「B」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_B);

	return TRUE;
}

long GWindow00018_GButton00031OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00031OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00031OnRelease)

	/*「C」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_C);

	return TRUE;
}

long GWindow00018_GButton00032OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00032OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00032OnRelease)

	/*「D」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_D);

	return TRUE;
}

long GWindow00018_GButton00033OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00033OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00033OnRelease)

	/*「E」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_E);

	return TRUE;
}

long GWindow00018_GButton00034OnRelease(GWindow00018 *pSelf, unsigned short usMessage, long lLParam, long lUParam)
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00034OnRelease)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_GButton00034OnRelease)

	/*「F」ﾎﾞﾀﾝ押下*/
	AddNumInput(pSelf, INPUT_F);

	return TRUE;
}


void GWindow00018_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_OnCreate)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_OnCreate)

	/*初期化処理実行*/
	InitNumInput(pSelf);

	return;
}

void GWindow00018_PreDelete( void *pSelf )
{
	//{{_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_PreDelete)
	//}}_GUI_SCRIPT_FUNCTION_CALL(GWindow00018_PreDelete)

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
	pText = (GTextBox*)GWGetVmt(GWindow00018_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextDisp);
	/*数値表示用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ保存*/
	setDispCtrl(pText);
	/*数値入力用ﾃｷｽﾄｺﾝﾄﾛｰﾙｵﾌﾞｼﾞｪｸﾄ取得*/
	pText = (GTextBox*)GWGetVmt(GWindow00018_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextInput);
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
	pTextMax = (GTextBox*)GWGetVmt(GWindow00018_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextMax);	/*最大値*/
	pTextMin = (GTextBox*)GWGetVmt(GWindow00018_VMT, pSelf)->GetChildAt(pSelf, gwPanelTextMin);	/*最小値*/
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
				sprintf(szWork, HEX_INPUT_FORMAT, wMax);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, HEX_INPUT_FORMAT, wMin);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*桁数ﾁｪｯｸ*/
			sprintf(szWork, HEX_INPUT_FORMAT, wMax);	/*最大値文字列*/
			if (getNumInputDigit(wType) != strlen(szWork)) {
				setNumInputDigit(wType, (WORD)strlen(szWork));
			}
			else {
				setNumInputDigit(wType, WORD_INPUT_MAX_DIGIT);
			}
			/*現在値表示*/
			sprintf(szWork, HEX_INPUT_FORMAT, (WORD)getNumInputVal());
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
				sprintf(szWork, HEX_INPUT_FORMAT, sMax);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, HEX_INPUT_FORMAT, sMin);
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
			sprintf(szWork, HEX_INPUT_FORMAT, sMax);	/*最大値文字列*/
			if (getNumInputDigit(wType) != strlen(szWork)) {
				setNumInputDigit(wType, (WORD)strlen(szWork));
			}
			else {
				setNumInputDigit(wType, SHORT_INPUT_MAX_DIGIT);
			}
			/*現在値表示*/
			sprintf(szWork, HEX_INPUT_FORMAT, (short)getNumInputVal());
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
				sprintf(szWork, HEX_INPUT_FORMAT, getNumInputMax());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMax, szTextBuf);
			}
			/*最小値表示*/
			if (NULL != pTextMin) {
				sprintf(szWork, HEX_INPUT_FORMAT, getNumInputMin());
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, HEX_INPUT_FORMAT, getNumInputVal());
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
				sprintf(szWork, HEX_INPUT_FORMAT, getNumInputMax());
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
				sprintf(szWork, HEX_INPUT_FORMAT, getNumInputMin());
#ifdef _UNICODE
				EraseSpace(szVal, szWork, sizeof(szVal));
				MultiByteToWideChar(0, 0, szVal, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				EraseSpace(szTextBuf, szWork, sizeof(szTextBuf));
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, HEX_INPUT_FORMAT, getNumInputVal());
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
				sprintf(szWork, HEX_INPUT_FORMAT, wVal);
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
				sprintf(szWork, HEX_INPUT_FORMAT, wVal);
#ifdef _UNICODE
				MultiByteToWideChar(0, 0, szWork, -1, szTextBuf, sizeof(szTextBuf)/sizeof(szTextBuf[0]));
#else	/*#ifdef _UNICODE*/
				strcpy(szTextBuf, szWork);
#endif	/*#ifdef _UNICODE*/
				GTextBox_SetString(pTextMin, szTextBuf);
			}
			/*現在値表示*/
			sprintf(szWork, HEX_INPUT_FORMAT, (WORD)getNumInputVal());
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
	case INPUT_A:	/*A～F*/
	case INPUT_B:
	case INPUT_C:
	case INPUT_D:
	case INPUT_E:
	case INPUT_F:
		{
			unsigned short	unCode = (unsigned short)('A' + (wInput - INPUT_A));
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
	/*16進数文字列を数値に変換*/
	char	*endstr = NULL;
	long	lBase16 = strtol(szNum, &endstr, 16);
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
			float		fVal = (float)lBase16;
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
			float		fVal = (float)lBase16;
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
			float		fVal = (float)lBase16;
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
	GWGetVmt(GWindow00018_VMT, pSelf)->EndModal(pSelf, sRet);
}

static void CancelBtnOnRelease(void *pSelf)
{
	/**********************************/
	/***	CANCELﾎﾞﾀﾝ押下			***/
	/**********************************/
	GWGetVmt(GWindow00018_VMT, pSelf)->EndModal(pSelf, RET_CANCEL);
}


#ifdef __cplusplus
};
#endif
