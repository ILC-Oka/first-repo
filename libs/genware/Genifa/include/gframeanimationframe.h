#ifndef _GFrameAnimationFrame_H_
#define _GFrameAnimationFrame_H_
#include <genifa.h>
#include <gwin.h>
#include <gframeanimationpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GFrameAnimationFrame GFrameAnimationFrame;

typedef struct GFrameAnimationFrame_VMT{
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

	/*  GFrameAnimationPanel */
	void (*AddFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
	void (*RemoveFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
/* 	void (*StartAutoPlayFrameAnimation)( void *pSelf ); */
/* 	short (*StartFrameAnimation)( void *pSelf, unsigned short usID ); */
/* 	short (*ResetFrameAnimation)( void *pSelf, unsigned short usID ); */
/* 	short (*RestartFrameAnimation)( void *pSelf, unsigned short usID, unsigned long ulKeyFrame ); */
	GFrameAnimation* (*FindFrameAnimation)( void *pSelf, unsigned short usID );
}GFrameAnimationFrame_VMT;

GDefClass( GFrameAnimationFrame, GFrameAnimationPanel )
	GFrameAnimation *pFrameAnimation;
GDefEnd

GFrameAnimationFrame *GWNewGFrameAnimationFrame( void );	/*  ILC 引数がない場合の宣言修正; */
const GFrameAnimationFrame_VMT *GWGetGFrameAnimationFrameVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGFrameAnimationFrame( GFrameAnimationFrame* pSelf );
long GFrameAnimationFrame_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GFrameAnimationFrame_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
long GFrameAnimationFrame_OnLButtonPress( void * pSelf, unsigned long ulStatus, GPoint gptPoint );

void GFrameAnimationFrame_AddDirtyRect( void *pSelf, GRect *pRefreshRect, short fErase );

void GFrameAnimationFrame_AddFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation );
void GFrameAnimationFrame_RemoveFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation );
/* void GFrameAnimationFrame_StartAutoPlayFrameAnimation( void *pSelf ); */
/* short GFrameAnimationFrame_StartFrameAnimation( void *pSelf, unsigned short usID ); */
/* short GFrameAnimationFrame_ResetFrameAnimation( void *pSelf, unsigned short usID ); */
/* short GFrameAnimationFrame_RestartFrameAnimation( void *pSelf, unsigned short usID, unsigned long ulKeyFrame ); */
GFrameAnimation* GFrameAnimationFrame_FindFrameAnimation( void *pSelf, unsigned short usID );

short GFrameAnimationFrame_Create( void *pSelf, GBaseWindow *pParent );
void GFrameAnimationFrame_DeleteAllChildren( void *pSelf );
void GFrameAnimationFrame_DeleteChild( void * pSelf, GBaseWindow *pChild );
void GFrameAnimationFrame_DrawChildren( void* pSelf, GWDC *pDC );
void GFrameAnimationFrame_Timer(  void * pSelf, unsigned short usTimerID );

long GFrameAnimationFrame_OnMouseMove( void * pSelf, unsigned long ulStatus, GPoint gptPoint );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GFrameAnimationFrame_GetType						GFrameAnimationPanel_GetType
#define GFrameAnimationFrame_GetID						GFrameAnimationPanel_GetID
#define GFrameAnimationFrame_GetXPosition					GFrameAnimationPanel_GetXPosition
#define GFrameAnimationFrame_GetYPosition					GFrameAnimationPanel_GetYPosition
#define GFrameAnimationFrame_GetPosition					GFrameAnimationPanel_GetPosition
#define GFrameAnimationFrame_GetWidth						GFrameAnimationPanel_GetWidth
#define GFrameAnimationFrame_GetHeight					GFrameAnimationPanel_GetHeight
#define GFrameAnimationFrame_GetSize						GFrameAnimationPanel_GetSize
#define GFrameAnimationFrame_SetBounds					GFrameAnimationPanel_SetBounds
#define GFrameAnimationFrame_GetBounds					GFrameAnimationPanel_GetBounds
#define GFrameAnimationFrame_CalcClientRect				GFrameAnimationPanel_CalcClientRect
#define GFrameAnimationFrame_GetClientRect				GFrameAnimationPanel_GetClientRect
#define GFrameAnimationFrame_ClientToScreen				GFrameAnimationPanel_ClientToScreen
#define GFrameAnimationFrame_GetStyle						GFrameAnimationPanel_GetStyle
#define GFrameAnimationFrame_SetVisibleStatus				GFrameAnimationPanel_SetVisibleStatus
#define GFrameAnimationFrame_GetVisibleStatus				GFrameAnimationPanel_GetVisibleStatus
#define GFrameAnimationFrame_SetEnableStatus				GFrameAnimationPanel_SetEnableStatus
#define GFrameAnimationFrame_GetEnableStatus				GFrameAnimationPanel_GetEnableStatus
#define GFrameAnimationFrame_SetConsumableStatus			GFrameAnimationPanel_SetConsumableStatus
#define GFrameAnimationFrame_GetConsumableStatus			GFrameAnimationPanel_GetConsumableStatus
#define GFrameAnimationFrame_SetCaptionStatus				GFrameAnimationPanel_SetCaptionStatus
#define GFrameAnimationFrame_GetCaptionStatus				GFrameAnimationPanel_GetCaptionStatus
#define GFrameAnimationFrame_SetFocusStatus				GFrameAnimationPanel_SetFocusStatus
#define GFrameAnimationFrame_GetFocusStatus				GFrameAnimationPanel_GetFocusStatus
#define GFrameAnimationFrame_SetStyleStatus				GFrameAnimationPanel_SetStyleStatus
#define GFrameAnimationFrame_GetStyleStatus				GFrameAnimationPanel_GetStyleStatus
#define GFrameAnimationFrame_SetParent					GFrameAnimationPanel_SetParent
#define GFrameAnimationFrame_GetParent					GFrameAnimationPanel_GetParent
#define GFrameAnimationFrame_SetFocusInformation			GFrameAnimationPanel_SetFocusInformation
#define GFrameAnimationFrame_GetFocusInformation			GFrameAnimationPanel_GetFocusInformation
#define GFrameAnimationFrame_ImportProperty				GFrameAnimationPanel_ImportProperty
#define GFrameAnimationFrame_ExportProperty				GFrameAnimationPanel_ExportProperty
/* #define GFrameAnimationFrame_Create						GFrameAnimationPanel_Create */
#define GFrameAnimationFrame_Delete						GFrameAnimationPanel_Delete
#define GFrameAnimationFrame_Paint						GFrameAnimationPanel_Paint
#define GFrameAnimationFrame_OnDraw						GFrameAnimationPanel_OnDraw
#define GFrameAnimationFrame_OnNcDraw						GFrameAnimationPanel_OnNcDraw
#define GFrameAnimationFrame_AddRefreshRect				GFrameAnimationPanel_AddRefreshRect
#define GFrameAnimationFrame_MouseMove					GFrameAnimationPanel_MouseMove
/*#define GFrameAnimationFrame_OnMouseMove					GFrameAnimationPanel_OnMouseMove*/
#define GFrameAnimationFrame_OnNcMouseMove				GFrameAnimationPanel_OnNcMouseMove
#define GFrameAnimationFrame_LButtonPress					GFrameAnimationPanel_LButtonPress
/* #define GFrameAnimationFrame_OnLButtonPress				GFrameAnimationPanel_OnLButtonPress */
#define GFrameAnimationFrame_OnNcLButtonPress				GFrameAnimationPanel_OnNcLButtonPress
#define GFrameAnimationFrame_LButtonRelease				GFrameAnimationPanel_LButtonRelease
#define GFrameAnimationFrame_OnLButtonRelease				GFrameAnimationPanel_OnLButtonRelease
#define GFrameAnimationFrame_OnNcLButtonRelease			GFrameAnimationPanel_OnNcLButtonRelease
#define GFrameAnimationFrame_KeyPress						GFrameAnimationPanel_KeyPress
#define GFrameAnimationFrame_KeyRelease					GFrameAnimationPanel_KeyRelease
#define GFrameAnimationFrame_SetFocus						GFrameAnimationPanel_SetFocus
#define GFrameAnimationFrame_KillFocus					GFrameAnimationPanel_KillFocus
/* #define GFrameAnimationFrame_Timer						GFrameAnimationPanel_Timer */
#define GFrameAnimationFrame_User							GFrameAnimationPanel_User
#define GFrameAnimationFrame_Char							GFrameAnimationPanel_Char
#define GFrameAnimationFrame_Close						GFrameAnimationPanel_Close
/* #define GFrameAnimationFrame_DeleteChild					GFrameAnimationPanel_DeleteChild */
#define GFrameAnimationFrame_ClientToScreen				GFrameAnimationPanel_ClientToScreen
#define GFrameAnimationFrame_SetMemorySpace				GFrameAnimationPanel_SetMemorySpace
#define GFrameAnimationFrame_GetMemorySpace				GFrameAnimationPanel_GetMemorySpace
#define GFrameAnimationFrame_SetDrawForceStatus GFrameAnimationPanel_SetDrawForceStatus
#define GFrameAnimationFrame_GetDrawForceStatus GFrameAnimationPanel_GetDrawForceStatus
#define GFrameAnimationFrame_SetRedrawStatus GFrameAnimationPanel_SetRedrawStatus
#define GFrameAnimationFrame_GetRedrawStatus GFrameAnimationPanel_GetRedrawStatus
#define GFrameAnimationFrame_ClearDrawStatus GFrameAnimationPanel_ClearDrawStatus
/*  #define GFrameAnimationFrame_AddDirtyRect GFrameAnimationPanel_AddDirtyRect */
#define GFrameAnimationFrame_SetPrevTimerObject GFrameAnimationPanel_SetPrevTimerObject
#define GFrameAnimationFrame_GetPrevTimerObject GFrameAnimationPanel_GetPrevTimerObject
#define GFrameAnimationFrame_SetNextTimerObject GFrameAnimationPanel_SetNextTimerObject
#define GFrameAnimationFrame_GetNextTimerObject GFrameAnimationPanel_GetNextTimerObject
#define GFrameAnimationFrame_AddBlinkControl GFrameAnimationPanel_AddBlinkControl
#define GFrameAnimationFrame_RemoveBlinkControl GFrameAnimationPanel_RemoveBlinkControl
#define GFrameAnimationFrame_AddScrollControl GFrameAnimationPanel_AddScrollControl
#define GFrameAnimationFrame_RemoveScrollControl GFrameAnimationPanel_RemoveScrollControl

#define GFrameAnimationFrame_SetBackGroundDesign			GFrameAnimationPanel_SetBackGroundDesign
#define GFrameAnimationFrame_GetBackGroundDesign			GFrameAnimationPanel_GetBackGroundDesign
#define GFrameAnimationFrame_CreateChildren				GFrameAnimationPanel_CreateChildren
#define GFrameAnimationFrame_AddChild						GFrameAnimationPanel_AddChild
/* #define GFrameAnimationFrame_DeleteAllChildren			GFrameAnimationPanel_DeleteAllChildren */
#define GFrameAnimationFrame_GetChild						GFrameAnimationPanel_GetChild
#define GFrameAnimationFrame_GetChildList					GFrameAnimationPanel_GetChildList
/* #define GFrameAnimationFrame_DrawChildren					GFrameAnimationPanel_DrawChildren */
#define GFrameAnimationFrame_DrawBackGround				GFrameAnimationPanel_DrawBackGround
#define GFrameAnimationFrame_SetActiveChild				GFrameAnimationPanel_SetActiveChild
#define GFrameAnimationFrame_GetActiveChild				GFrameAnimationPanel_GetActiveChild
#define GFrameAnimationFrame_EndModal						GFrameAnimationPanel_EndModal
#define GFrameAnimationFrame_AddDirtyRectLayer				GFrameAnimationPanel_AddDirtyRectLayer			
#define GFrameAnimationFrame_SetDrawForceStatusLayer		GFrameAnimationPanel_SetDrawForceStatusLayer
#define GFrameAnimationFrame_GetDrawForceStatusLayer		GFrameAnimationPanel_GetDrawForceStatusLayer
#define GFrameAnimationFrame_SetRedrawStatusLayer			GFrameAnimationPanel_SetRedrawStatusLayer
#define GFrameAnimationFrame_GetRedrawStatusLayer			GFrameAnimationPanel_GetRedrawStatusLayer
#define GFrameAnimationFrame_SetLayerID						GFrameAnimationPanel_SetLayerID
#define GFrameAnimationFrame_GetLayerID						GFrameAnimationPanel_GetLayerID
#define GFrameAnimationFrame_HoldImageData					GFrameAnimationPanel_HoldImageData
#define GFrameAnimationFrame_GetImageData					GFrameAnimationPanel_GetImageData
#define GFrameAnimationFrame_CleanImageData					GFrameAnimationPanel_CleanImageData
#define GFrameAnimationFrame_Active							GFrameAnimationPanel_Active
#define GFrameAnimationFrame_OnActive						GFrameAnimationPanel_OnActive
#define GFrameAnimationFrame_SetActiveStatus				GFrameAnimationPanel_SetActiveStatus
#define GFrameAnimationFrame_GetActiveStatus				GFrameAnimationPanel_GetActiveStatus
#define GFrameAnimationFrame_SetPictureData					GFrameAnimationPanel_SetPictureData
#define GFrameAnimationFrame_GetPictureData					GFrameAnimationPanel_GetPictureData
#define GFrameAnimationFrame_GetPositionChild				GFrameAnimationPanel_GetPositionChild
#define GFrameAnimationFrame_SetNoResponseBaseArea			GFrameAnimationPanel_SetNoResponseBaseArea
#define GFrameAnimationFrame_GetNoResponseBaseArea			GFrameAnimationPanel_GetNoResponseBaseArea
#define GFrameAnimationFrame_SetReleaseType					GFrameAnimationPanel_SetReleaseType
#define GFrameAnimationFrame_GetReleaseType					GFrameAnimationPanel_GetReleaseType
#define GFrameAnimationFrame_GetChildAt						GFrameAnimationPanel_GetChildAt

#define GFrameAnimationFrame_OnCreate             GFrameAnimationPanel_OnCreate
#define GFrameAnimationFrame_PreDelete            GFrameAnimationPanel_PreDelete
#define GFrameAnimationFrame_PreKeyPress          GFrameAnimationPanel_PreKeyPress
#define GFrameAnimationFrame_PreKeyRelease        GFrameAnimationPanel_PreKeyRelease
#define GFrameAnimationFrame_OnUser               GFrameAnimationPanel_OnUser
#define GFrameAnimationFrame_PrePress             GFrameAnimationPanel_PrePress
#define GFrameAnimationFrame_PreRelease           GFrameAnimationPanel_PreRelease
#define GFrameAnimationFrame_PrePaint             GFrameAnimationPanel_PrePaint
#define GFrameAnimationFrame_OnTimer              GFrameAnimationPanel_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GFrameAnimationFrame_SetActiveCoordinate		GFrameAnimationPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GFrameAnimationFrame_OnUpdateDB					GFrameAnimationPanel_OnUpdateDB
/* GUIデータベース対応 << */
#define GFrameAnimationFrame_IsMousePointInBounds		GFrameAnimationPanel_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GFrameAnimationFrame_H_ */
