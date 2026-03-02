#ifndef _GFrame_H_
#define _GFrame_H_
#include <genifa.h>
#include <gwin.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GFrame GFrame;

typedef struct GFrame_VMT{
	/* GPanel	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void* pSelf );
	unsigned short (*GetID)( void* pSelf );
	short (*GetXPosition)( void* pSelf );
	short (*GetYPosition)( void* pSelf );
	void (*GetPosition)( void* pSelf, GPoint *pPosition );
	short (*GetWidth)( void* pSelf );
	short (*GetHeight)( void* pSelf );
	void (*GetSize)( void* pSelf, GPoint *pSize );
	void (*SetBounds)( void* pSelf, GRect *pBounds );
	void (*GetBounds)( void* pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void* pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void *pSelf );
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
	void (*SetStyleStatus)( void* pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void* pSelf, unsigned long ulStyle );
	void (*SetParent)( void* pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void* pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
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
	long (*MouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );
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
	GBaseWindowList* (*GetChildList)( void *pSelf );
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
	/* GPanel	<< */
}GFrame_VMT;

GDefClass( GFrame, GPanel )
GDefEnd

GFrame *GWNewGFrame( void );	/*  ILC 引数がない場合の宣言修正; */
const GFrame_VMT *GWGetGFrameVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGFrame( GFrame* pSelf );
long GFrame_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GFrame_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GFrame_OnMouseMove( void * pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GFrame_OnLButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GFrame_OnRButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

void GFrame_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GFrame_GetType						GPanel_GetType
#define GFrame_GetID						GPanel_GetID
#define GFrame_GetXPosition					GPanel_GetXPosition
#define GFrame_GetYPosition					GPanel_GetYPosition
#define GFrame_GetPosition					GPanel_GetPosition
#define GFrame_GetWidth						GPanel_GetWidth
#define GFrame_GetHeight					GPanel_GetHeight
#define GFrame_GetSize						GPanel_GetSize
#define GFrame_SetBounds					GPanel_SetBounds
#define GFrame_GetBounds					GPanel_GetBounds
#define GFrame_CalcClientRect				GPanel_CalcClientRect
#define GFrame_GetClientRect				GPanel_GetClientRect
#define GFrame_ClientToScreen				GPanel_ClientToScreen
#define GFrame_GetStyle						GPanel_GetStyle
#define GFrame_SetVisibleStatus				GPanel_SetVisibleStatus
#define GFrame_GetVisibleStatus				GPanel_GetVisibleStatus
#define GFrame_SetEnableStatus				GPanel_SetEnableStatus
#define GFrame_GetEnableStatus				GPanel_GetEnableStatus
#define GFrame_SetConsumableStatus			GPanel_SetConsumableStatus
#define GFrame_GetConsumableStatus			GPanel_GetConsumableStatus
#define GFrame_SetCaptionStatus				GPanel_SetCaptionStatus
#define GFrame_GetCaptionStatus				GPanel_GetCaptionStatus
#define GFrame_SetFocusStatus				GPanel_SetFocusStatus
#define GFrame_GetFocusStatus				GPanel_GetFocusStatus
#define GFrame_SetStyleStatus				GPanel_SetStyleStatus
#define GFrame_GetStyleStatus				GPanel_GetStyleStatus
#define GFrame_SetParent					GPanel_SetParent
#define GFrame_GetParent					GPanel_GetParent
#define GFrame_SetFocusInformation			GPanel_SetFocusInformation
#define GFrame_GetFocusInformation			GPanel_GetFocusInformation
#define GFrame_ImportProperty				GPanel_ImportProperty
#define GFrame_ExportProperty				GPanel_ExportProperty
#define GFrame_Create						GPanel_Create
#define GFrame_Delete						GPanel_Delete
#define GFrame_Paint						GPanel_Paint
#define GFrame_OnDraw						GPanel_OnDraw
#define GFrame_OnNcDraw						GPanel_OnNcDraw
#define GFrame_AddRefreshRect				GPanel_AddRefreshRect
#define GFrame_MouseMove					GPanel_MouseMove
/*#define GFrame_OnMouseMove					GPanel_OnMouseMove*/
#define GFrame_OnNcMouseMove				GPanel_OnNcMouseMove
#define GFrame_LButtonPress					GPanel_LButtonPress
#define GFrame_OnNcLButtonPress				GPanel_OnNcLButtonPress
#define GFrame_LButtonRelease				GPanel_LButtonRelease
#define GFrame_OnLButtonRelease				GPanel_OnLButtonRelease
#define GFrame_OnNcLButtonRelease			GPanel_OnNcLButtonRelease
#define GFrame_RButtonPress					GPanel_RButtonPress
#define GFrame_OnNcRButtonPress				GPanel_OnNcRButtonPress
#define GFrame_RButtonRelease				GPanel_RButtonRelease
#define GFrame_OnRButtonRelease				GPanel_OnRButtonRelease
#define GFrame_OnNcRButtonRelease			GPanel_OnNcRButtonRelease
#define GFrame_KeyPress						GPanel_KeyPress
#define GFrame_KeyRelease					GPanel_KeyRelease
#define GFrame_SetFocus						GPanel_SetFocus
#define GFrame_KillFocus					GPanel_KillFocus
#define GFrame_Timer						GPanel_Timer
#define GFrame_User							GPanel_User
#define GFrame_Char							GPanel_Char
#define GFrame_Close						GPanel_Close
#define GFrame_DeleteChild					GPanel_DeleteChild
#define GFrame_ClientToScreen				GPanel_ClientToScreen
#define GFrame_SetMemorySpace				GPanel_SetMemorySpace
#define GFrame_GetMemorySpace				GPanel_GetMemorySpace
#define GFrame_SetDrawForceStatus GPanel_SetDrawForceStatus
#define GFrame_GetDrawForceStatus GPanel_GetDrawForceStatus
#define GFrame_SetRedrawStatus GPanel_SetRedrawStatus
#define GFrame_GetRedrawStatus GPanel_GetRedrawStatus
#define GFrame_ClearDrawStatus GPanel_ClearDrawStatus
#define GFrame_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GFrame_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GFrame_SetNextTimerObject GPanel_SetNextTimerObject
#define GFrame_GetNextTimerObject GPanel_GetNextTimerObject
#define GFrame_AddBlinkControl GPanel_AddBlinkControl
#define GFrame_RemoveBlinkControl GPanel_RemoveBlinkControl
#define GFrame_AddScrollControl GPanel_AddScrollControl
#define GFrame_RemoveScrollControl GPanel_RemoveScrollControl
#define GFrame_SetPictureData			GPanel_SetPictureData
#define GFrame_GetPictureData			GPanel_GetPictureData
#define GFrame_GetPositionChild			GPanel_GetPositionChild
#define GFrame_SetNoResponseBaseArea	GPanel_SetNoResponseBaseArea
#define GFrame_GetNoResponseBaseArea	GPanel_GetNoResponseBaseArea
#define GFrame_SetReleaseType			GPanel_SetReleaseType
#define GFrame_GetReleaseType			GPanel_GetReleaseType
#define GFrame_GetChildAt				GPanel_GetChildAt

#define GFrame_SetBackGroundDesign			GPanel_SetBackGroundDesign
#define GFrame_GetBackGroundDesign			GPanel_GetBackGroundDesign
#define GFrame_CreateChildren				GPanel_CreateChildren
#define GFrame_AddChild						GPanel_AddChild
#define GFrame_DeleteAllChildren			GPanel_DeleteAllChildren
#define GFrame_GetChild						GPanel_GetChild
#define GFrame_GetChildList					GPanel_GetChildList
#define GFrame_DrawChildren					GPanel_DrawChildren
#define GFrame_DrawBackGround				GPanel_DrawBackGround
#define GFrame_SetActiveChild				GPanel_SetActiveChild
#define GFrame_GetActiveChild				GPanel_GetActiveChild
#define GFrame_EndModal						GPanel_EndModal
#define GFrame_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GFrame_SetDrawForceStatusLayer		GPanel_SetDrawForceStatusLayer
#define GFrame_GetDrawForceStatusLayer		GPanel_GetDrawForceStatusLayer
#define GFrame_SetRedrawStatusLayer			GPanel_SetRedrawStatusLayer
#define GFrame_GetRedrawStatusLayer			GPanel_GetRedrawStatusLayer
#define GFrame_SetLayerID					GPanel_SetLayerID
#define GFrame_GetLayerID					GPanel_GetLayerID
#define GFrame_HoldImageData				GPanel_HoldImageData
#define GFrame_GetImageData					GPanel_GetImageData
#define GFrame_CleanImageData				GPanel_CleanImageData
#define GFrame_Active						GPanel_Active
#define GFrame_OnActive						GPanel_OnActive
#define GFrame_SetActiveStatus				GPanel_SetActiveStatus
#define GFrame_GetActiveStatus				GPanel_GetActiveStatus

#define GFrame_OnCreate                           GPanel_OnCreate
#define GFrame_PreDelete                          GPanel_PreDelete
#define GFrame_PreKeyPress                        GPanel_PreKeyPress
#define GFrame_PreKeyRelease                      GPanel_PreKeyRelease
#define GFrame_OnUser                             GPanel_OnUser
#define GFrame_PrePress                           GPanel_PrePress
#define GFrame_PreRelease                         GPanel_PreRelease
#define GFrame_PrePaint                           GPanel_PrePaint
#define GFrame_OnTimer                            GPanel_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GFrame_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GFrame_OnUpdateDB					GPanel_OnUpdateDB
/* GUIデータベース対応 << */
#define GFrame_IsMousePointInBounds			GPanel_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GFrame_H_ */
