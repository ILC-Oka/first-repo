#ifndef _GPANEL00001FRAME00001_H_
#define _GPANEL00001FRAME00001_H_
#include <genifa.h>
#include <gwin.h>
#include <gsvframe.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{PANEL_ID
enum{
		GPANEL00001FRAME00001_PANEL000 = 1,
		GPANEL00001FRAME00001_PANEL001 = 2,
		GPANEL00001FRAME00001_PANEL002 = 3,
		GPANEL00001FRAME00001_PANEL003 = 4,
		GPANEL00001FRAME00001_GDUMMYTERMINATOR
};
//}}PANEL_ID

typedef struct GPanel00001Frame00001_VMT{
	//{{FUNCTION_TABLE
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
	void (*CalcClinetRect)(  void* pSelf, GRect *pClient );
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
	void (*SetParent)( void*  pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void*  pSelf );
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
	void (*Close)( void *pSelf );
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
#endif/* _DISABLE_GLAYER_*/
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
	short (*SetActiveCoordinate)(void *pSelf, short nActive);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	void (*OnUpdateDB)( void *pSelf, void* pParam );
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );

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

	short (*ShowPanel)( void *pSelf, long lPage );
	/* 表示原点移動 >> */
	void (*SetViewPosition)( void* pSelf, GPoint *pPosition);
	void (*GetViewPosition)( void* pSelf, GPoint *pPosition);
	/* 表示原点移動 << */
	//}}FUNCTION_TABLE
}GPanel00001Frame00001_VMT;

GDefClass( GPanel00001Frame00001, GSVFrame )
GDefEnd

typedef struct GPanel00001Frame00001 GPanel00001Frame00001;

//{{PUBLIC_METHOD
GPanel00001Frame00001 *GWNewGPanel00001Frame00001( void );
const GPanel00001Frame00001_VMT *GWGetGPanel00001Frame00001VMT( void );
short GWInitGPanel00001Frame00001( GPanel00001Frame00001* pSelf );
long GPanel00001Frame00001_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00001Frame00001_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel00001Frame00001_CreateChildren( void *pSelf );
//}}PUBLIC_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel00001Frame00001_GetType						GSVFrame_GetType
#define GPanel00001Frame00001_GetID						GSVFrame_GetID
#define GPanel00001Frame00001_GetXPosition					GSVFrame_GetXPosition
#define GPanel00001Frame00001_GetYPosition					GSVFrame_GetYPosition
#define GPanel00001Frame00001_GetPosition					GSVFrame_GetPosition
#define GPanel00001Frame00001_GetWidth						GSVFrame_GetWidth
#define GPanel00001Frame00001_GetHeight					GSVFrame_GetHeight
#define GPanel00001Frame00001_GetSize						GSVFrame_GetSize
#define GPanel00001Frame00001_SetBounds					GSVFrame_SetBounds
#define GPanel00001Frame00001_GetBounds					GSVFrame_GetBounds
#define GPanel00001Frame00001_CalcClientRect				GSVFrame_CalcClientRect
#define GPanel00001Frame00001_GetClientRect				GSVFrame_GetClientRect
#define GPanel00001Frame00001_ClientToScreen				GSVFrame_ClientToScreen
#define GPanel00001Frame00001_GetStyle						GSVFrame_GetStyle
#define GPanel00001Frame00001_SetVisibleStatus				GSVFrame_SetVisibleStatus
#define GPanel00001Frame00001_GetVisibleStatus				GSVFrame_GetVisibleStatus
#define GPanel00001Frame00001_SetEnableStatus				GSVFrame_SetEnableStatus
#define GPanel00001Frame00001_GetEnableStatus				GSVFrame_GetEnableStatus
#define GPanel00001Frame00001_SetConsumableStatus			GSVFrame_SetConsumableStatus
#define GPanel00001Frame00001_GetConsumableStatus			GSVFrame_GetConsumableStatus
#define GPanel00001Frame00001_SetCaptionStatus				GSVFrame_SetCaptionStatus
#define GPanel00001Frame00001_GetCaptionStatus				GSVFrame_GetCaptionStatus
#define GPanel00001Frame00001_SetFocusStatus				GSVFrame_SetFocusStatus
#define GPanel00001Frame00001_GetFocusStatus				GSVFrame_GetFocusStatus
#define GPanel00001Frame00001_SetStyleStatus				GSVFrame_SetStyleStatus
#define GPanel00001Frame00001_GetStyleStatus				GSVFrame_GetStyleStatus
#define GPanel00001Frame00001_ImportProperty				GSVFrame_ImportProperty
#define GPanel00001Frame00001_ExportProperty				GSVFrame_ExportProperty
#define GPanel00001Frame00001_SetParent						GSVFrame_SetParent
#define GPanel00001Frame00001_GetParent						GSVFrame_GetParent
#define GPanel00001Frame00001_SetFocusInformation			GSVFrame_SetFocusInformation
#define GPanel00001Frame00001_GetFocusInformation			GSVFrame_GetFocusInformation
#define GPanel00001Frame00001_Create						GSVFrame_Create
#define GPanel00001Frame00001_Delete						GSVFrame_Delete
#define GPanel00001Frame00001_Paint						GSVFrame_Paint
#define GPanel00001Frame00001_OnDraw						GSVFrame_OnDraw
#define GPanel00001Frame00001_OnNcDraw						GSVFrame_OnNcDraw
#define GPanel00001Frame00001_AddRefreshRect				GSVFrame_AddRefreshRect
#define GPanel00001Frame00001_MouseMove					GSVFrame_MouseMove
#define GPanel00001Frame00001_OnMouseMove					GSVFrame_OnMouseMove
#define GPanel00001Frame00001_OnNcMouseMove				GSVFrame_OnNcMouseMove
#define GPanel00001Frame00001_LButtonPress					GSVFrame_LButtonPress
#define GPanel00001Frame00001_OnLButtonPress				GSVFrame_OnLButtonPress
#define GPanel00001Frame00001_OnNcLButtonPress				GSVFrame_OnNcLButtonPress
#define GPanel00001Frame00001_LButtonRelease				GSVFrame_LButtonRelease
#define GPanel00001Frame00001_OnLButtonRelease				GSVFrame_OnLButtonRelease
#define GPanel00001Frame00001_OnNcLButtonRelease			GSVFrame_OnNcLButtonRelease
#define GPanel00001Frame00001_RButtonPress					GSVFrame_RButtonPress
#define GPanel00001Frame00001_OnRButtonPress				GSVFrame_OnRButtonPress
#define GPanel00001Frame00001_OnNcRButtonPress				GSVFrame_OnNcRButtonPress
#define GPanel00001Frame00001_RButtonRelease				GSVFrame_RButtonRelease
#define GPanel00001Frame00001_OnRButtonRelease				GSVFrame_OnRButtonRelease
#define GPanel00001Frame00001_OnNcRButtonRelease			GSVFrame_OnNcRButtonRelease
#define GPanel00001Frame00001_KeyPress						GSVFrame_KeyPress
#define GPanel00001Frame00001_KeyRelease					GSVFrame_KeyRelease
#define GPanel00001Frame00001_SetFocus						GSVFrame_SetFocus
#define GPanel00001Frame00001_KillFocus					GSVFrame_KillFocus
#define GPanel00001Frame00001_Timer						GSVFrame_Timer
#define GPanel00001Frame00001_User							GSVFrame_User
#define GPanel00001Frame00001_Char							GSVFrame_Char
#define GPanel00001Frame00001_Close							GSVFrame_Close
#define GPanel00001Frame00001_DeleteChild					GSVFrame_DeleteChild
#define GPanel00001Frame00001_GetClientRect				GSVFrame_GetClientRect
#define GPanel00001Frame00001_ClientToScreen				GSVFrame_ClientToScreen
#define GPanel00001Frame00001_SetMemorySpace			GSVFrame_SetMemorySpace
#define GPanel00001Frame00001_GetMemorySpace			GSVFrame_GetMemorySpace
#define GPanel00001Frame00001_SetDrawForceStatus 		GSVFrame_SetDrawForceStatus
#define GPanel00001Frame00001_GetDrawForceStatus 		GSVFrame_GetDrawForceStatus
#define GPanel00001Frame00001_SetRedrawStatus 			GSVFrame_SetRedrawStatus
#define GPanel00001Frame00001_GetRedrawStatus 			GSVFrame_GetRedrawStatus
#define GPanel00001Frame00001_ClearDrawStatus 			GSVFrame_ClearDrawStatus
#define GPanel00001Frame00001_AddDirtyRect 				GSVFrame_AddDirtyRect
#define GPanel00001Frame00001_SetPrevTimerObject GSVFrame_SetPrevTimerObject
#define GPanel00001Frame00001_GetPrevTimerObject GSVFrame_GetPrevTimerObject
#define GPanel00001Frame00001_SetNextTimerObject GSVFrame_SetNextTimerObject
#define GPanel00001Frame00001_GetNextTimerObject GSVFrame_GetNextTimerObject
#define	GPanel00001Frame00001_SetBackGroundDesign		GSVFrame_SetBackGroundDesign
#define	GPanel00001Frame00001_GetBackGroundDesign		GSVFrame_GetBackGroundDesign
#define	GPanel00001Frame00001_AddChild					GSVFrame_AddChild
#define	GPanel00001Frame00001_DeleteAllChildren			GSVFrame_DeleteAllChildren
#define	GPanel00001Frame00001_GetChild					GSVFrame_GetChild	
#define	GPanel00001Frame00001_GetChildList				GSVFrame_GetChildList
#define	GPanel00001Frame00001_DrawChildren				GSVFrame_DrawChildren
#define	GPanel00001Frame00001_DrawBackGround			GSVFrame_DrawBackGround		
#define	GPanel00001Frame00001_SetActiveChild			GSVFrame_SetActiveChild
#define	GPanel00001Frame00001_GetActiveChild			GSVFrame_GetActiveChild
#define	GPanel00001Frame00001_EndModal					GSVFrame_EndModal
#define	GPanel00001Frame00001_AddBlinkControl			GSVFrame_AddBlinkControl
#define	GPanel00001Frame00001_RemoveBlinkControl		GSVFrame_RemoveBlinkControl
#define	GPanel00001Frame00001_AddScrollControl			GSVFrame_AddScrollControl
#define	GPanel00001Frame00001_RemoveScrollControl		GSVFrame_RemoveScrollControl
#define GPanel00001Frame00001_SetPictureData			GSVFrame_SetPictureData
#define GPanel00001Frame00001_GetPictureData			GSVFrame_GetPictureData
#define GPanel00001Frame00001_GetPositionChild			GSVFrame_GetPositionChild
#define GPanel00001Frame00001_ShowPanel					GSVFrame_ShowPanel
#define GPanel00001Frame00001_SetViewPosition			GSVFrame_SetViewPosition
#define GPanel00001Frame00001_GetViewPosition			GSVFrame_GetViewPosition

#ifndef	_DISABLE_GLAYER_
#define GPanel00001Frame00001_AddDirtyRectLayer			GSVFrame_AddDirtyRectLayer			
#define GPanel00001Frame00001_SetDrawForceStatusLayer	GSVFrame_SetDrawForceStatusLayer
#define GPanel00001Frame00001_GetDrawForceStatusLayer	GSVFrame_GetDrawForceStatusLayer
#define GPanel00001Frame00001_SetRedrawStatusLayer		GSVFrame_SetRedrawStatusLayer
#define GPanel00001Frame00001_GetRedrawStatusLayer		GSVFrame_GetRedrawStatusLayer
#define GPanel00001Frame00001_SetLayerID				GSVFrame_SetLayerID
#define GPanel00001Frame00001_GetLayerID				GSVFrame_GetLayerID
#endif /* _DISABLE_GLAYER_ */

#define GPanel00001Frame00001_HoldImageData				GSVFrame_HoldImageData
#define GPanel00001Frame00001_GetImageData				GSVFrame_GetImageData
#define GPanel00001Frame00001_CleanImageData			GSVFrame_CleanImageData
#define GPanel00001Frame00001_Active					GSVFrame_Active
#define GPanel00001Frame00001_OnActive					GSVFrame_OnActive
#define GPanel00001Frame00001_SetActiveStatus			GSVFrame_SetActiveStatus
#define GPanel00001Frame00001_GetActiveStatus			GSVFrame_GetActiveStatus

#define GPanel00001Frame00001_OnCreate					GSVFrame_OnCreate
#define GPanel00001Frame00001_PreDelete					GSVFrame_PreDelete
#define GPanel00001Frame00001_PreKeyPress				GSVFrame_PreKeyPress
#define GPanel00001Frame00001_PreKeyRelease				GSVFrame_PreKeyRelease
#define GPanel00001Frame00001_OnUser					GSVFrame_OnUser
#define GPanel00001Frame00001_PrePress					GSVFrame_PrePress
#define GPanel00001Frame00001_PreRelease				GSVFrame_PreRelease
#define GPanel00001Frame00001_PrePaint					GSVFrame_PrePaint
#define GPanel00001Frame00001_OnTimer					GSVFrame_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPanel00001Frame00001_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GPanel00001Frame00001_OnUpdateDB				GSVFrame_OnUpdateDB
#define GPanel00001Frame00001_IsMousePointInBounds		GSVFrame_IsMousePointInBounds
#define GPanel00001Frame00001_SetNoResponseBaseArea		GSVFrame_SetNoResponseBaseArea
#define GPanel00001Frame00001_GetNoResponseBaseArea		GSVFrame_GetNoResponseBaseArea
#define GPanel00001Frame00001_SetReleaseType			GSVFrame_SetReleaseType
#define GPanel00001Frame00001_GetReleaseType			GSVFrame_GetReleaseType
#define GPanel00001Frame00001_GetChildAt				GSVFrame_GetChildAt


//}}PROTECTED_METHOD

#ifdef __cplusplus
};
#endif

#endif /* _GPANEL00001FRAME00001_H_ */
