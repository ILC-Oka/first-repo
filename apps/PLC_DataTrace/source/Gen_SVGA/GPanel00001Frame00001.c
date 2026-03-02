#include <stdlib.h>
#include <string.h>
#include "GPanel00001Frame00001.h"
#include "GPLC_DATATRACE_SVGA_GUIStateScreen.h"
#include "gevent.h"
#include "GResource.h"

#include "GPanel00001Frame00001.prc"

//{{FUNCTION_TABLE_TABLE
static const GPanel00001Frame00001_VMT vmt=
{
//{{FUNCTION_TABLE_FUNCTION
	GPanel00001Frame00001_MessageProcedure,
	GPanel00001Frame00001_CallBackMessageProcedure,
	GPanel00001Frame00001_GetType,
	GPanel00001Frame00001_GetID,
	GPanel00001Frame00001_GetXPosition,
	GPanel00001Frame00001_GetYPosition,
	GPanel00001Frame00001_GetPosition,
	GPanel00001Frame00001_GetWidth,
	GPanel00001Frame00001_GetHeight,
	GPanel00001Frame00001_GetSize,
	GPanel00001Frame00001_SetBounds,
	GPanel00001Frame00001_GetBounds,
	GPanel00001Frame00001_CalcClientRect,
	GPanel00001Frame00001_GetClientRect,
	GPanel00001Frame00001_ClientToScreen,
	GPanel00001Frame00001_GetStyle,
	GPanel00001Frame00001_SetVisibleStatus,
	GPanel00001Frame00001_GetVisibleStatus,
	GPanel00001Frame00001_SetEnableStatus,
	GPanel00001Frame00001_GetEnableStatus,
	GPanel00001Frame00001_SetConsumableStatus,
	GPanel00001Frame00001_GetConsumableStatus,
	GPanel00001Frame00001_SetCaptionStatus,
	GPanel00001Frame00001_GetCaptionStatus,
	GPanel00001Frame00001_SetFocusStatus,
	GPanel00001Frame00001_GetFocusStatus,
	GPanel00001Frame00001_SetStyleStatus,
	GPanel00001Frame00001_GetStyleStatus,
	GPanel00001Frame00001_SetParent,
	GPanel00001Frame00001_GetParent,
	GPanel00001Frame00001_SetFocusInformation,
	GPanel00001Frame00001_GetFocusInformation,
	GPanel00001Frame00001_Create,
	GPanel00001Frame00001_Delete,
	GPanel00001Frame00001_ImportProperty,
	GPanel00001Frame00001_ExportProperty,
	GPanel00001Frame00001_Paint,
	GPanel00001Frame00001_OnDraw,
	GPanel00001Frame00001_OnNcDraw,
	GPanel00001Frame00001_AddRefreshRect,
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GPanel00001Frame00001_MouseMove,
	GPanel00001Frame00001_OnMouseMove,
	GPanel00001Frame00001_OnNcMouseMove,
#endif /* _ENABLE_MOUSEMOVE_ */
	GPanel00001Frame00001_LButtonPress,
	GPanel00001Frame00001_OnLButtonPress,
	GPanel00001Frame00001_OnNcLButtonPress,
	GPanel00001Frame00001_LButtonRelease,
	GPanel00001Frame00001_OnLButtonRelease,
	GPanel00001Frame00001_OnNcLButtonRelease,
#ifdef _ENABLE_RBUTTON_
	GPanel00001Frame00001_RButtonPress,
	GPanel00001Frame00001_OnRButtonPress,
	GPanel00001Frame00001_OnNcRButtonPress,
	GPanel00001Frame00001_RButtonRelease,
	GPanel00001Frame00001_OnRButtonRelease,
	GPanel00001Frame00001_OnNcRButtonRelease,
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GPanel00001Frame00001_KeyPress,
	GPanel00001Frame00001_KeyRelease,
	GPanel00001Frame00001_SetFocus,
	GPanel00001Frame00001_KillFocus,
	GPanel00001Frame00001_Timer,
	GPanel00001Frame00001_User,
	GPanel00001Frame00001_Char,
	GPanel00001Frame00001_Close,
	GPanel00001Frame00001_DeleteChild,
	GPanel00001Frame00001_SetMemorySpace,
	GPanel00001Frame00001_GetMemorySpace,
	GPanel00001Frame00001_SetDrawForceStatus,
	GPanel00001Frame00001_GetDrawForceStatus,
	GPanel00001Frame00001_SetRedrawStatus,
	GPanel00001Frame00001_GetRedrawStatus,
	GPanel00001Frame00001_ClearDrawStatus,
	GPanel00001Frame00001_AddDirtyRect,
	GPanel00001Frame00001_SetPrevTimerObject,
	GPanel00001Frame00001_GetPrevTimerObject,
	GPanel00001Frame00001_SetNextTimerObject,
	GPanel00001Frame00001_GetNextTimerObject,
#ifndef	_DISABLE_GLAYER_
	GPanel00001Frame00001_AddDirtyRectLayer,
	GPanel00001Frame00001_SetDrawForceStatusLayer,
	GPanel00001Frame00001_GetDrawForceStatusLayer,
	GPanel00001Frame00001_SetRedrawStatusLayer,
	GPanel00001Frame00001_GetRedrawStatusLayer,
	GPanel00001Frame00001_SetLayerID,
	GPanel00001Frame00001_GetLayerID,
#endif/*_DISABLE_GLAYER_*/
	GPanel00001Frame00001_HoldImageData,
	GPanel00001Frame00001_GetImageData,
	GPanel00001Frame00001_CleanImageData,
	GPanel00001Frame00001_Active,
	GPanel00001Frame00001_OnActive,
	GPanel00001Frame00001_SetActiveStatus,
	GPanel00001Frame00001_GetActiveStatus,

	GPanel00001Frame00001_OnCreate,
	GPanel00001Frame00001_PreDelete,
	GPanel00001Frame00001_PreKeyPress,
	GPanel00001Frame00001_PreKeyRelease,
	GPanel00001Frame00001_OnUser,
	GPanel00001Frame00001_PrePress,
	GPanel00001Frame00001_PreRelease,
	GPanel00001Frame00001_PrePaint,
	GPanel00001Frame00001_OnTimer,
#if		(_USE_MULTI_COORDINATE_ != 0)
	GPanel00001Frame00001_SetActiveCoordinate,
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	GPanel00001Frame00001_OnUpdateDB,
	GPanel00001Frame00001_IsMousePointInBounds,

	GPanel00001Frame00001_SetBackGroundDesign,
	GPanel00001Frame00001_GetBackGroundDesign,
	GPanel00001Frame00001_CreateChildren,
	GPanel00001Frame00001_AddChild,
	GPanel00001Frame00001_DeleteAllChildren,
	GPanel00001Frame00001_GetChild,
	GPanel00001Frame00001_GetChildList,
	GPanel00001Frame00001_DrawChildren,
	GPanel00001Frame00001_DrawBackGround,
	GPanel00001Frame00001_SetActiveChild,
	GPanel00001Frame00001_GetActiveChild,
	GPanel00001Frame00001_EndModal,
	GPanel00001Frame00001_AddBlinkControl,
	GPanel00001Frame00001_RemoveBlinkControl,
	GPanel00001Frame00001_AddScrollControl,
	GPanel00001Frame00001_RemoveScrollControl,
	GPanel00001Frame00001_SetPictureData,
	GPanel00001Frame00001_GetPictureData,
	GPanel00001Frame00001_GetPositionChild,
	GPanel00001Frame00001_SetNoResponseBaseArea,
	GPanel00001Frame00001_GetNoResponseBaseArea,
	GPanel00001Frame00001_SetReleaseType,
	GPanel00001Frame00001_GetReleaseType,
	GPanel00001Frame00001_GetChildAt,

	GPanel00001Frame00001_ShowPanel,
	GPanel00001Frame00001_SetViewPosition,
	GPanel00001Frame00001_GetViewPosition
//}}FUNCTION_TABLE_FUNCTION
};
//}}FUNCTION_TABLE_TABLE

const GPanel00001Frame00001_VMT *GWGetGPanel00001Frame00001VMT( void )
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
 *	<description>	:	GPanel00001Frame00001オブジェクトのメモリを確保し、初期化を実施する。
 */
GPanel00001Frame00001* GWNewGPanel00001Frame00001( void )
{
	unsigned char ucType,ucPlane;
	GPanel00001Frame00001 *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GPanel00001Frame00001*)GMMemoryAlloc( ucType, ucPlane, sizeof(GPanel00001Frame00001));
	if( pNewObject == NULL ){
		return NULL;
	}

	memset( pNewObject, 0, sizeof(GPanel00001Frame00001) );
	GWInitGPanel00001Frame00001( pNewObject );
	
	return pNewObject;
}

/*
 *	<summary>		:	初期化処理。
 *
 *	<parameter>		:	(i)GPanel00001Frame00001* pSelf;	初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GPanel00001Frame00001オブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 */
short GWInitGPanel00001Frame00001( GPanel00001Frame00001* pSelf )
{
	if(pSelf == NULL){
		return FALSE;
	}

	GWInitGSVFrame( (GSVFrame*)pSelf );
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
GClassMP( GPanel00001Frame00001 )
//{{MESSAGEPROCEDURE
//}}MESSAGEPROCEDURE
GInheritMP( GSVFrame )

/*
 *	<summary>		:	コールバックイベントメッセージプロシージャ。
 *
 *	<parameter>		:	(i)GBaseWindow* pSelf;	オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	コールバックイベントメッセージに対応する関数の呼び出しを行う。
 *						
 */
GClassCBMP(  GPanel00001Frame00001 )
GEndClassCBMP()

short GPanel00001Frame00001_CreateChildren( void *pSelf )
{
	GBaseWindow *pChild;
	unsigned int i;

	for( i = 1; i < (sizeof(pProperty)/sizeof(GBaseWindowProperty*)); i++ ){
		pChild = GWGetVmt(GScreen_VMT,GWGetScreen())->CreateInstance( GWGetScreen(), pProperty[i]->usType, pProperty[i], (GBaseWindow*)pSelf );
		GWGetVmt( GPanel00001Frame00001_VMT,pSelf )->AddChild( pSelf, pChild );
		GWGetVmt( GBaseWindow_VMT,pChild )->Create( pChild, (GBaseWindow*)pSelf );
	}
	return TRUE;
}
