#ifndef _GPANEL_H_
#define _GPANEL_H_
#include <genifa.h>
#include <gwin.h>
#include <gbasewindow.h>
#include <gcontrol.h>
#include <gbasewindowlist.h>
#include <gdirtyrect.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GPanel GPanel;

typedef struct GPanel_VMT{
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void *pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void *pSelf );
	unsigned short (*GetID)( void *pSelf );
	short (*GetXPosition)( void *pSelf );
	short (*GetYPosition)( void *pSelf );
	void (*GetPosition)( void *pSelf, GPoint *pPosition );
	short (*GetWidth)( void *pSelf );
	short (*GetHeight)( void *pSelf );
	void (*GetSize)( void *pSelf, GPoint *pSize );
	void (*SetBounds)( void *pSelf, GRect *pBounds );
	void (*GetBounds)( void *pSelf, GRect *pBounds );
	void (*CalcClientRect)( void *pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)( void *pSelf );
	void (*SetVisibleStatus)( void *pSelf, short fStatus );
	short (*GetVisibleStatus)( void *pSelf );
	void (*SetEnableStatus)( void *pSelf, short fStatus );
	short (*GetEnableStatus)( void *pSelf );
	void (*SetConsumableStatus)( void *pSelf, short fStatus );
	short (*GetConsumableStatus)( void *pSelf );
	void (*SetCaptionStatus)( void *pSelf, short fStatus );
	short (*GetCaptionStatus)( void *pSelf );
	void (*SetFocusStatus)( void *pSelf, short fStatus );
	short (*GetFocusStatus)( void *pSelf );
	void (*SetStyleStatus)( void *pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void *pSelf, unsigned long ulStyle );
	void (*SetParent)( void *pSelf, GBaseWindow *pParent);
	GBaseWindow *(*GetParent)( void *pSelf );
	void (*SetFocusInformation)( void *pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void *pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void *pSelf, GWDC *pDC );
	void (*OnDraw)( void *pSelf, GWDC *pDC );
	void (*OnNcDraw)( void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
	void (*Char)( void *pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void *pSelf );
	void (*DeleteChild)( void *pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)( void *pSelf, GRect *pRefreshRect, short fErase );
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow *(*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow *(*GetNextTimerObject)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
#endif /* _DISABLE_GLAYER_ */
	void *(*HoldImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void *(*GetImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void (*CleanImageData)(void *pSelf);
	void (*Active)( void *pSelf );
	void (*OnActive)( void *pSelf );
	void (*SetActiveStatus)( void *pSelf, short nActive );
	short (*GetActiveStatus)( void *pSelf );
	
	void (*OnCreate)( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
	void (*PreDelete)( void *pSelf );
	short (*PreKeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	short (*PreKeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*OnUser)( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
	short (*PrePress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	short (*PreRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
	short (*PrePaint)( void *pSelf, GWDC *pDC );
	void (*OnTimer)( void *pSelf, unsigned short usTimerID );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*SetActiveCoordinate)( void *pSelf, short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
	void (*OnUpdateDB)( void *pSelf, void* pParam );
/* GUIデータベース対応 << */
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );
	/* GBaseWindow	<< */

	void (*SetBackGroundDesign)( void *pSelf, GDesign *pDesign );
	GDesign *(*GetBackGroundDesign)( void *pSelf );
	short (*CreateChildren)( void *pSelf );
	short (*AddChild)( void *pSelf, GBaseWindow *pChild );
	void (*DeleteAllChildren)( void *pSelf );
	GBaseWindow *(*GetChild)( void *pSelf, unsigned short usID );
	GBaseWindowList *(*GetChildList)( void *pSelf );
	void (*DrawChildren)( void *pSelf, GWDC *pDC );
	void (*DrawBackGround)( void *pSelf, GWDC *pDC );
	short (*SetActiveChild)( void *pSelf, short nSearch, GBaseWindow *pActiveChild );
	GBaseWindow* (*GetActiveChild)( void *pSelf );

	void (*EndModal)( void *pSelf, short nRetValue );
	void (*AddBlinkControl)( void *pSelf, GControl *pControl );
	void (*RemoveBlinkControl)( void *pSelf, GControl *pControl );
	void (*AddScrollControl)( void *pSelf, GControl *pControl );
	void (*RemoveScrollControl)( void *pSelf, GControl *pControl );
	GImage *(*SetPictureData)( void *pSelf, GImage *pPictureData );
	GImage *(*GetPictureData)( void *pSelf );
	GBaseWindow* (*GetPositionChild)( void *pSelf, GPoint gptPoint);
	void (*SetNoResponseBaseArea)( void *pSelf, unsigned short usArea, long lLength );
	void (*GetNoResponseBaseArea)(void *pSelf, unsigned short usArea, long *lLength );
	void (*SetReleaseType) (void *pSelf, unsigned char ucType);
	void (*GetReleaseType) (void *pSelf, unsigned char *ucType );
	GBaseWindow* (*GetChildAt)( void *pSelf, unsigned short usIdx );
}GPanel_VMT;

GDefClass( GPanel, GBaseWindow )
	GDesign	gdBackGroundDesign;		/* 背景									*/
	GBaseWindowList pChildList;		/* 子オブジェクトのリスト				*/
#ifndef _DISABLE_POINTING_DEVICE_
	GBaseWindow *pOnLBPChild;			/* 左マウスプレスを行ったオブジェクト	*/
#ifdef _ENABLE_RBUTTON_
	GBaseWindow* pOnRBPChild;			/* 左マウスプレスを行ったオブジェクト	*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	GBaseWindow *pActiveChild;			/* アクティブとなっているコントロール	*/
	long lBlinkOffInterval;
	long lBlinkOnInterval;
	GControl *pBlinkControl;
	GControl *pScrollControl;
	GSystemTime stPrevBlinkTime;		/* 前回ブリンク時間	*/
	GDirtyRect gdrRefresh;
#ifndef	_DISABLE_GLAYER_
	GDirtyRect gdrRefreshLayer[MAX_LAYER_NUM];
#endif/*_DISABLE_GLAYER_*/
	GImage *pPictureData;
	short	fChangeLocale;		/* ロケールが変更されたか否か		*/
								/*	TRUE:変更あり, FALSE:変更なし	*/
	unsigned char ucBlinkStatus;		/* ブリンク状態		*/
	unsigned char ucReleaseType;		/* リリース種別		*/

	unsigned short usNoResponseBaseUp;		/* 不感領域:上 */
	unsigned short usNoResponseBaseDown;	/* 不感領域:下 */
	unsigned short usNoResponseBaseLeft;	/* 不感領域:左 */
	unsigned short usNoResponseBaseRight;	/* 不感領域:右 */
GDefEnd

GPanel *GWNewGPanel( void );
const GPanel_VMT *GWGetGPanelVMT( void );
short GWInitGPanel( GPanel*pSelf );

long GPanel_MessageProcedure( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel_CallBackMessageProcedure( void *pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel_Create( void *pSelf, GBaseWindow *pParent );
void GPanel_Delete( void *pSelf );
short GPanel_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport );
void GPanel_ExportProperty( void *pSelf, GBaseWindowProperty *pExport );
void GPanel_Paint( void *pSelf, GWDC *pDC );
void GPanel_OnDraw( void *pSelf, GWDC *pDC );
void GPanel_OnNcDraw( void *pSelf, GWDC *pDC );
short GPanel_CreateChildren( void *pSelf );
short GPanel_AddChild( void *pSelf, GBaseWindow *pChild );
void GPanel_DeleteAllChildren( void *pSelf );
GBaseWindow *GPanel_GetChild( void *pSelf, unsigned short usID );
GBaseWindowList *GPanel_GetChildList( void *pSelf );
void GPanel_DrawChildren( void *pSelf, GWDC *pDC );
void GPanel_DrawBackGround( void *pSelf, GWDC *pDC );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GPanel_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GPanel_OnLButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GPanel_OnLButtonRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GPanel_OnRButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GPanel_OnRButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

long GPanel_KeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GPanel_SetBackGroundDesign( void *pSelf, GDesign *pDesign );
GDesign *GPanel_GetBackGroundDesign( void *pSelf );
void GPanel_SetFocus( void *pSelf );
void GPanel_DeleteChild( void *pSelf, GBaseWindow *pChild );
short GPanel_SetActiveChild( void *pSelf, short nSearch, GBaseWindow *pActiveChild );
GBaseWindow *GPanel_GetActiveChild( void *pSelf );
void GPanel_EndModal( void *pSelf, short nRetValue );
void GPanel_KillFocus( void *pSelf );
void GPanel_ClearDrawStatus( void *pSelf );
void GPanel_AddBlinkControl( void *pSelf, GControl *pControl );
void GPanel_RemoveBlinkControl( void *pSelf, GControl *pControl );
void GPanel_AddScrollControl( void *pSelf, GControl *pControl );
void GPanel_RemoveScrollControl( void *pSelf, GControl *pControl );
void GPanel_Timer( void *pSelf, unsigned short usTimerID );
void GPanel_SetFocusStatus( void *pSelf, short fStatus );
void GPanel_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase );
void GPanel_AddDirtyRectLayer( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
GImage *GPanel_SetPictureData( void *pSelf, GImage *pPictureData );
GImage *GPanel_GetPictureData( void *pSelf );
void GPanel_Active( void *pSelf );
#if		(_USE_MULTI_COORDINATE_ != 0)
short GPanel_SetActiveCoordinate(void *pSelf, short nActive);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
GBaseWindow* GPanel_GetPositionChild( void *pSelf, GPoint gptPoint);
void GPanel_SetNoResponseBaseArea( void *pSelf, unsigned short usArea, long lLength );
void GPanel_GetNoResponseBaseArea(void *pSelf, unsigned short usArea, long *lLength );
void GPanel_SetReleaseType (void *pSelf, unsigned char ucType);
void GPanel_GetReleaseType (void *pSelf, unsigned char *ucType );
GBaseWindow* GPanel_GetChildAt( void *pSelf, unsigned short usIdx );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel_GetType						GBaseWindow_GetType
#define GPanel_GetID						GBaseWindow_GetID
#define GPanel_GetXPosition					GBaseWindow_GetXPosition
#define GPanel_GetYPosition					GBaseWindow_GetYPosition
#define GPanel_GetPosition					GBaseWindow_GetPosition
#define GPanel_GetWidth						GBaseWindow_GetWidth
#define GPanel_GetHeight					GBaseWindow_GetHeight
#define GPanel_GetSize						GBaseWindow_GetSize
#define GPanel_SetBounds					GBaseWindow_SetBounds
#define GPanel_GetBounds					GBaseWindow_GetBounds
#define GPanel_CalcClientRect				GBaseWindow_CalcClientRect
#define GPanel_GetClientRect				GBaseWindow_GetClientRect
#define GPanel_ClientToScreen				GBaseWindow_ClientToScreen
#define GPanel_GetStyle						GBaseWindow_GetStyle
#define GPanel_SetVisibleStatus				GBaseWindow_SetVisibleStatus
#define GPanel_GetVisibleStatus				GBaseWindow_GetVisibleStatus
#define GPanel_SetEnableStatus				GBaseWindow_SetEnableStatus
#define GPanel_GetEnableStatus				GBaseWindow_GetEnableStatus
#define GPanel_SetConsumableStatus			GBaseWindow_SetConsumableStatus
#define GPanel_GetConsumableStatus			GBaseWindow_GetConsumableStatus
#define GPanel_SetCaptionStatus				GBaseWindow_SetCaptionStatus
#define GPanel_GetCaptionStatus				GBaseWindow_GetCaptionStatus
#define GPanel_GetFocusStatus				GBaseWindow_GetFocusStatus
#define GPanel_SetStyleStatus				GBaseWindow_SetStyleStatus
#define GPanel_GetStyleStatus				GBaseWindow_GetStyleStatus
#define GPanel_SetParent					GBaseWindow_SetParent
#define GPanel_GetParent					GBaseWindow_GetParent
#define GPanel_SetFocusInformation			GBaseWindow_SetFocusInformation
#define GPanel_GetFocusInformation			GBaseWindow_GetFocusInformation
#define GPanel_AddRefreshRect				GBaseWindow_AddRefreshRect
#define GPanel_OnMouseMove					GBaseWindow_OnMouseMove
#define GPanel_OnNcMouseMove				GBaseWindow_OnNcMouseMove
#define GPanel_LButtonPress					GBaseWindow_LButtonPress
#define GPanel_OnNcLButtonPress				GBaseWindow_OnNcLButtonPress
#define GPanel_LButtonRelease				GBaseWindow_LButtonRelease
#define GPanel_OnNcLButtonRelease			GBaseWindow_OnNcLButtonRelease
#define GPanel_RButtonPress				GBaseWindow_RButtonPress
#define GPanel_OnNcRButtonPress			GBaseWindow_OnNcRButtonPress
#define GPanel_RButtonRelease			GBaseWindow_RButtonRelease
#define GPanel_OnNcRButtonRelease		GBaseWindow_OnNcRButtonRelease
#define GPanel_KeyRelease					GBaseWindow_KeyRelease
#define GPanel_User							GBaseWindow_User
#define GPanel_Char							GBaseWindow_Char
#define GPanel_Close						GBaseWindow_Close
#define GPanel_ClientToScreen				GBaseWindow_ClientToScreen
#define GPanel_SetMemorySpace				GBaseWindow_SetMemorySpace
#define GPanel_GetMemorySpace				GBaseWindow_GetMemorySpace
#define GPanel_SetDrawForceStatus			GBaseWindow_SetDrawForceStatus
#define GPanel_GetDrawForceStatus			GBaseWindow_GetDrawForceStatus
#define GPanel_SetRedrawStatus				GBaseWindow_SetRedrawStatus
#define GPanel_GetRedrawStatus				GBaseWindow_GetRedrawStatus
#define GPanel_SetPrevTimerObject			GBaseWindow_SetPrevTimerObject
#define GPanel_GetPrevTimerObject			GBaseWindow_GetPrevTimerObject
#define GPanel_SetNextTimerObject			GBaseWindow_SetNextTimerObject
#define GPanel_GetNextTimerObject			GBaseWindow_GetNextTimerObject

#define GPanel_SetDrawForceStatusLayer		GBaseWindow_SetDrawForceStatusLayer
#define GPanel_GetDrawForceStatusLayer		GBaseWindow_GetDrawForceStatusLayer
#define GPanel_SetRedrawStatusLayer			GBaseWindow_SetRedrawStatusLayer
#define GPanel_GetRedrawStatusLayer			GBaseWindow_GetRedrawStatusLayer
#define GPanel_SetLayerID					GBaseWindow_SetLayerID
#define GPanel_GetLayerID					GBaseWindow_GetLayerID
#define GPanel_HoldImageData				GBaseWindow_HoldImageData
#define GPanel_GetImageData					GBaseWindow_GetImageData
#define GPanel_CleanImageData				GBaseWindow_CleanImageData
#define GPanel_OnActive						GBaseWindow_OnActive
#define GPanel_SetActiveStatus				GBaseWindow_SetActiveStatus
#define GPanel_GetActiveStatus				GBaseWindow_GetActiveStatus

#define GPanel_OnCreate						GBaseWindow_OnCreate
#define GPanel_PreDelete					GBaseWindow_PreDelete
#define GPanel_PreKeyPress					GBaseWindow_PreKeyPress
#define GPanel_PreKeyRelease				GBaseWindow_PreKeyRelease
#define GPanel_OnUser						GBaseWindow_OnUser
#define GPanel_PrePress						GBaseWindow_PrePress
#define GPanel_PreRelease					GBaseWindow_PreRelease
#define GPanel_PrePaint						GBaseWindow_PrePaint
#define GPanel_OnTimer						GBaseWindow_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
/* #define	GPanel_SetActiveCoordinate		GBaseWindow_SetActiveCoordinate */
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GPanel_OnUpdateDB					GBaseWindow_OnUpdateDB
/* GUIデータベース対応 << */
#define GPanel_IsMousePointInBounds			GBaseWindow_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GPANEL_H_ */
