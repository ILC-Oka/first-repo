#ifndef _GFRAMEANIMATIONPANEL_H_
#define _GFRAMEANIMATIONPANEL_H_
#include <genifa.h>
#include <gwin.h>
#include <gpanel.h>
#include <gframeanimation.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GFrameAnimationPanel GFrameAnimationPanel;

typedef struct GFrameAnimationPanel_VMT{
	/* GPanel	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void*  pSelf );
	unsigned short (*GetID)( void*  pSelf );
	short (*GetXPosition)( void*  pSelf );
	short (*GetYPosition)( void*  pSelf );
	void (*GetPosition)( void*  pSelf, GPoint *pPosition );
	short (*GetWidth)( void*  pSelf );
	short (*GetHeight)( void*  pSelf );
	void (*GetSize)( void*  pSelf, GPoint *pSize );
	void (*SetBounds)( void*  pSelf, GRect *pBounds );
	void (*GetBounds)( void*  pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void*  pSelf, GRect *pClient );
	void (*GetClientRect)( void* pSelf, GRect *pClient );
	void (*ClientToScreen)( void* pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void* pSelf );
	void (*SetVisibleStatus)( void* pSelf, short fStatus );
	short (*GetVisibleStatus)( void* pSelf );
	void (*SetEnableStatus)( void* pSelf, short fStatus );
	short (*GetEnableStatus)( void* pSelf );
	void (*SetConsumableStatus)( void* pSelf, short fStatus );
	short (*GetConsumableStatus)( void* pSelf );
	void (*SetCaptionStatus)( void* pSelf, short fStatus );
	short (*GetCaptionStatus)( void* pSelf );
	void (*SetFocusStatus)( void* pSelf, short fStatus );
	short (*GetFocusStatus)( void* pSelf );
	void (*SetStyleStatus)( void*  pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void*  pSelf, unsigned long ulStyle );
	void (*SetParent)( void*  pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void*  pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void* pSelf, GBaseWindow *pParent );
	void (*Delete)( void* pSelf );
	short (*ImportProperty)( void* pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void* pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void* pSelf, GWDC *pDC );
	void (*OnDraw)( void* pSelf, GWDC *pDC );
	void (*OnNcDraw)( void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void* pSelf );
	void (*KillFocus)( void* pSelf );
	void (*Timer)( void* pSelf, unsigned short usTimerID );
	long (*User)( void* pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
/*  高速描画版処理追加 2003/07/15 >> */
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
/*  高速描画版処理追加 2003/07/15 << */
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	/*  レイヤ対応 >> */
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
	/*  レイヤ対応 << */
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

	void (*SetBackGroundDesign)( void* pSelf, GDesign *pDesign );
	GDesign *(*GetBackGroundDesign)( void* pSelf );
	short (*CreateChildren)( void* pSelf );
	short (*AddChild)( void* pSelf, GBaseWindow *pChild );
	void (*DeleteAllChildren)( void* pSelf );
	GBaseWindow *(*GetChild)( void* pSelf, unsigned short usID );
	GBaseWindowList* (*GetChildList)( void* pSelf );
	void (*DrawChildren)( void* pSelf, GWDC *pDC );
	void (*DrawBackGround)( void* pSelf, GWDC *pDC );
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

	/*  GFrameAnimationPanel */
	void (*AddFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
	void (*RemoveFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
	void (*StartAutoPlayFrameAnimation)( void *pSelf );
	short (*StartFrameAnimation)( void *pSelf );
	short (*ResetFrameAnimation)( void *pSelf );
	short (*StopFrameAnimation)( void *pSelf );
	short (*ResumeFrameAnimation)( void *pSelf );
	GFrameAnimation* (*FindFrameAnimation)( void *pSelf, unsigned short usID );
	void (*SetFrameAnimationSet)( void *pSelf, const GFrameAnimationSetProperty *pAnimeSet );
	short (*SelectFrameAnimation)( void *pSelf, unsigned short usID );
	void (*SetAsyncAnimationStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetAsyncAnimationStatus)( void *pSelf );
	short (*StartAsyncFrameAnimation)( void *pSelf, unsigned short usID );
	short (*ResetAsyncFrameAnimation)( void *pSelf, unsigned short usID  );
	short (*StopAsyncFrameAnimation)( void *pSelf, unsigned short usID  );
	short (*ResumeAsyncFrameAnimation)( void *pSelf, unsigned short usID  );
	short (*RestartAsyncFrameAnimation)( void *pSelf, unsigned short usID, unsigned long ulKeyFrame );
}GFrameAnimationPanel_VMT;

GDefClass( GFrameAnimationPanel, GPanel )
	GFrameAnimation *pFrameAnimation;
	GFrameAnimationSetProperty *pFrameAnimationSet;
	unsigned short usAnimationID;
	unsigned char ucAnimationStatus;
	unsigned char ucIsEnd;
	unsigned char ucIsRepeat;
	unsigned char ucIsAsync;
	unsigned long ulFrameNo;
	unsigned long ulRepeatNum;
GDefEnd

GFrameAnimationPanel *GWNewGFrameAnimationPanel( void );	/*  ILC 引数がない場合の宣言修正; */
const GFrameAnimationPanel_VMT *GWGetGFrameAnimationPanelVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGFrameAnimationPanel( GFrameAnimationPanel* pSelf );
short GFrameAnimationPanel_Create( void *pSelf, GBaseWindow *pParent );
void GFrameAnimationPanel_DeleteAllChildren( void *pSelf );
void GFrameAnimationPanel_Timer(  void * pSelf, unsigned short usTimerID );

void GFrameAnimationPanel_AddFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation );
void GFrameAnimationPanel_RemoveFrameAnimation( void *pSelf, GFrameAnimation* pAddFrameAnimation );
void GFrameAnimationPanel_StartAutoPlayFrameAnimation( void *pSelf );
short GFrameAnimationPanel_StartFrameAnimation( void *pSelf );
short GFrameAnimationPanel_ResetFrameAnimation( void *pSelf );
short GFrameAnimationPanel_StopFrameAnimation( void *pSelf );
short GFrameAnimationPanel_ResumeFrameAnimation( void *pSelf );
GFrameAnimation* GFrameAnimationPanel_FindFrameAnimation( void *pSelf, unsigned short usID );
void GFrameAnimationPanel_SetFrameAnimationSet( void *pSelf, const GFrameAnimationSetProperty *pAnimeSet );
short GFrameAnimationPanel_SelectFrameAnimation( void *pSelf, unsigned short usID );

void GFrameAnimationPanel_DrawChildren( void* pSelf, GWDC *pDC );
void GFrameAnimationPanel_DeleteChild( void * pSelf, GBaseWindow *pChild );
long GFrameAnimationPanel_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GFrameAnimationPanel_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GFrameAnimationPanel_SetAsyncAnimationStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimationPanel_GetAsyncAnimationStatus( void *pSelf );
short GFrameAnimationPanel_StartAsyncFrameAnimation( void *pSelf, unsigned short usID );
short GFrameAnimationPanel_ResetAsyncFrameAnimation( void *pSelf, unsigned short usID  );
short GFrameAnimationPanel_StopAsyncFrameAnimation( void *pSelf, unsigned short usID  );
short GFrameAnimationPanel_ResumeAsyncFrameAnimation( void *pSelf, unsigned short usID  );
short GFrameAnimationPanel_RestartAsyncFrameAnimation( void *pSelf, unsigned short usID, unsigned long ulKeyFrame );
void GFrameAnimationPanel_Delete( void *pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GFrameAnimationPanel_MessageProcedure				GPanel_MessageProcedure
#define GFrameAnimationPanel_CallBackMessageProcedure		GPanel_CallBackMessageProcedure
#define GFrameAnimationPanel_GetType						GPanel_GetType
#define GFrameAnimationPanel_GetID							GPanel_GetID
#define GFrameAnimationPanel_GetXPosition					GPanel_GetXPosition
#define GFrameAnimationPanel_GetYPosition					GPanel_GetYPosition
#define GFrameAnimationPanel_GetPosition					GPanel_GetPosition
#define GFrameAnimationPanel_GetWidth						GPanel_GetWidth
#define GFrameAnimationPanel_GetHeight						GPanel_GetHeight
#define GFrameAnimationPanel_GetSize						GPanel_GetSize
#define GFrameAnimationPanel_SetBounds						GPanel_SetBounds
#define GFrameAnimationPanel_GetBounds						GPanel_GetBounds
#define GFrameAnimationPanel_CalcClientRect					GPanel_CalcClientRect
#define GFrameAnimationPanel_GetClientRect					GPanel_GetClientRect
#define GFrameAnimationPanel_ClientToScreen					GPanel_ClientToScreen
#define GFrameAnimationPanel_GetStyle						GPanel_GetStyle
#define GFrameAnimationPanel_SetVisibleStatus				GPanel_SetVisibleStatus
#define GFrameAnimationPanel_GetVisibleStatus				GPanel_GetVisibleStatus
#define GFrameAnimationPanel_SetEnableStatus				GPanel_SetEnableStatus
#define GFrameAnimationPanel_GetEnableStatus				GPanel_GetEnableStatus
#define GFrameAnimationPanel_SetConsumableStatus			GPanel_SetConsumableStatus
#define GFrameAnimationPanel_GetConsumableStatus			GPanel_GetConsumableStatus
#define GFrameAnimationPanel_SetCaptionStatus				GPanel_SetCaptionStatus
#define GFrameAnimationPanel_GetCaptionStatus				GPanel_GetCaptionStatus
#define GFrameAnimationPanel_SetFocusStatus					GPanel_SetFocusStatus
#define GFrameAnimationPanel_GetFocusStatus					GPanel_GetFocusStatus
#define GFrameAnimationPanel_SetStyleStatus					GPanel_SetStyleStatus
#define GFrameAnimationPanel_GetStyleStatus					GPanel_GetStyleStatus
#define GFrameAnimationPanel_SetParent						GPanel_SetParent
#define GFrameAnimationPanel_GetParent						GPanel_GetParent
#define GFrameAnimationPanel_SetFocusInformation			GPanel_SetFocusInformation
#define GFrameAnimationPanel_GetFocusInformation			GPanel_GetFocusInformation
#define GFrameAnimationPanel_ImportProperty					GPanel_ImportProperty
#define GFrameAnimationPanel_ExportProperty					GPanel_ExportProperty
/* #define GFrameAnimationPanel_Create						GPanel_Create */
/* #define GFrameAnimationPanel_Delete						GPanel_Delete */
#define GFrameAnimationPanel_Paint							GPanel_Paint
#define GFrameAnimationPanel_OnDraw							GPanel_OnDraw
#define GFrameAnimationPanel_OnNcDraw						GPanel_OnNcDraw
#define GFrameAnimationPanel_AddRefreshRect					GPanel_AddRefreshRect
#define GFrameAnimationPanel_MouseMove						GPanel_MouseMove
#define GFrameAnimationPanel_OnMouseMove					GPanel_OnMouseMove
#define GFrameAnimationPanel_OnNcMouseMove					GPanel_OnNcMouseMove
#define GFrameAnimationPanel_LButtonPress					GPanel_LButtonPress
/* #define GFrameAnimationPanel_OnLButtonPress				GPanel_OnLButtonPress */
#define GFrameAnimationPanel_OnNcLButtonPress				GPanel_OnNcLButtonPress
#define GFrameAnimationPanel_LButtonRelease					GPanel_LButtonRelease
/* #define GFrameAnimationPanel_OnLButtonRelease				GPanel_OnLButtonRelease */
#define GFrameAnimationPanel_OnNcLButtonRelease				GPanel_OnNcLButtonRelease
#define GFrameAnimationPanel_RButtonPress					GPanel_RButtonPress
#define GFrameAnimationPanel_OnNcRButtonPress				GPanel_OnNcRButtonPress
#define GFrameAnimationPanel_RButtonRelease					GPanel_RButtonRelease
#define GFrameAnimationPanel_OnNcRButtonRelease				GPanel_OnNcRButtonRelease
#define GFrameAnimationPanel_KeyPress						GPanel_KeyPress
#define GFrameAnimationPanel_KeyRelease						GPanel_KeyRelease
#define GFrameAnimationPanel_SetFocus						GPanel_SetFocus
#define GFrameAnimationPanel_KillFocus						GPanel_KillFocus
/* #define GFrameAnimationPanel_Timer							GPanel_Timer */
#define GFrameAnimationPanel_User							GPanel_User
#define GFrameAnimationPanel_Char							GPanel_Char
#define GFrameAnimationPanel_Close							GPanel_Close
/* #define GFrameAnimationPanel_DeleteChild					GPanel_DeleteChild */
#define GFrameAnimationPanel_ClientToScreen					GPanel_ClientToScreen
#define GFrameAnimationPanel_SetMemorySpace					GPanel_SetMemorySpace
#define GFrameAnimationPanel_GetMemorySpace					GPanel_GetMemorySpace
#define GFrameAnimationPanel_SetDrawForceStatus				GPanel_SetDrawForceStatus
#define GFrameAnimationPanel_GetDrawForceStatus				GPanel_GetDrawForceStatus
#define GFrameAnimationPanel_SetRedrawStatus				GPanel_SetRedrawStatus
#define GFrameAnimationPanel_GetRedrawStatus 				GPanel_GetRedrawStatus
#define GFrameAnimationPanel_ClearDrawStatus 				GPanel_ClearDrawStatus
#define GFrameAnimationPanel_AddDirtyRect 					GPanel_AddDirtyRect
#define GFrameAnimationPanel_SetPrevTimerObject 			GPanel_SetPrevTimerObject
#define GFrameAnimationPanel_GetPrevTimerObject				GPanel_GetPrevTimerObject
#define GFrameAnimationPanel_SetNextTimerObject				GPanel_SetNextTimerObject
#define GFrameAnimationPanel_GetNextTimerObject				GPanel_GetNextTimerObject
#define GFrameAnimationPanel_AddBlinkControl				GPanel_AddBlinkControl
#define GFrameAnimationPanel_RemoveBlinkControl				GPanel_RemoveBlinkControl
#define GFrameAnimationPanel_AddScrollControl				GPanel_AddScrollControl
#define GFrameAnimationPanel_RemoveScrollControl			GPanel_RemoveScrollControl

#define GFrameAnimationPanel_SetBackGroundDesign			GPanel_SetBackGroundDesign
#define GFrameAnimationPanel_GetBackGroundDesign			GPanel_GetBackGroundDesign
#define GFrameAnimationPanel_CreateChildren					GPanel_CreateChildren
#define GFrameAnimationPanel_AddChild						GPanel_AddChild
/* #define GFrameAnimationPanel_DeleteAllChildren				GPanel_DeleteAllChildren */
#define GFrameAnimationPanel_GetChild						GPanel_GetChild
#define GFrameAnimationPanel_GetChildList					GPanel_GetChildList
/* #define GFrameAnimationPanel_DrawChildren					GPanel_DrawChildren */
#define GFrameAnimationPanel_DrawBackGround					GPanel_DrawBackGround
#define GFrameAnimationPanel_SetActiveChild					GPanel_SetActiveChild
#define GFrameAnimationPanel_GetActiveChild					GPanel_GetActiveChild
#define GFrameAnimationPanel_EndModal						GPanel_EndModal
#define GFrameAnimationPanel_AddDirtyRectLayer				GPanel_AddDirtyRectLayer			
#define GFrameAnimationPanel_SetDrawForceStatusLayer		GPanel_SetDrawForceStatusLayer
#define GFrameAnimationPanel_GetDrawForceStatusLayer		GPanel_GetDrawForceStatusLayer
#define GFrameAnimationPanel_SetRedrawStatusLayer			GPanel_SetRedrawStatusLayer
#define GFrameAnimationPanel_GetRedrawStatusLayer			GPanel_GetRedrawStatusLayer
#define GFrameAnimationPanel_SetLayerID						GPanel_SetLayerID
#define GFrameAnimationPanel_GetLayerID						GPanel_GetLayerID
#define GFrameAnimationPanel_HoldImageData					GPanel_HoldImageData
#define GFrameAnimationPanel_GetImageData					GPanel_GetImageData
#define GFrameAnimationPanel_CleanImageData					GPanel_CleanImageData
#define GFrameAnimationPanel_Active							GPanel_Active
#define GFrameAnimationPanel_OnActive						GPanel_OnActive
#define GFrameAnimationPanel_SetActiveStatus				GPanel_SetActiveStatus
#define GFrameAnimationPanel_GetActiveStatus				GPanel_GetActiveStatus
#define GFrameAnimationPanel_SetPictureData					GPanel_SetPictureData
#define GFrameAnimationPanel_GetPictureData					GPanel_GetPictureData
#define GFrameAnimationPanel_GetPositionChild				GPanel_GetPositionChild
#define GFrameAnimationPanel_SetNoResponseBaseArea			GPanel_SetNoResponseBaseArea
#define GFrameAnimationPanel_GetNoResponseBaseArea			GPanel_GetNoResponseBaseArea
#define GFrameAnimationPanel_SetReleaseType					GPanel_SetReleaseType
#define GFrameAnimationPanel_GetReleaseType					GPanel_GetReleaseType
#define GFrameAnimationPanel_GetChildAt						GPanel_GetChildAt

#define GFrameAnimationPanel_OnCreate             GPanel_OnCreate
#define GFrameAnimationPanel_PreDelete            GPanel_PreDelete
#define GFrameAnimationPanel_PreKeyPress          GPanel_PreKeyPress
#define GFrameAnimationPanel_PreKeyRelease        GPanel_PreKeyRelease
#define GFrameAnimationPanel_OnUser               GPanel_OnUser
#define GFrameAnimationPanel_PrePress             GPanel_PrePress
#define GFrameAnimationPanel_PreRelease           GPanel_PreRelease
#define GFrameAnimationPanel_PrePaint             GPanel_PrePaint
#define GFrameAnimationPanel_OnTimer              GPanel_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GFrameAnimationPanel_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GFrameAnimationPanel_OnUpdateDB					GPanel_OnUpdateDB
/* GUIデータベース対応 << */
#define GFrameAnimationPanel_IsMousePointInBounds		GPanel_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GFRAMEANIMATIONPANEL_H_ */
