#ifndef _GWINDOW00002_H_
#define _GWINDOW00002_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GWINDOW00002_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GWindow00002_VMT{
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
	// レイヤ対応 >>
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
	// レイヤ対応 <<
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
	void (*OnUpdateDB)( void *pSelf, void* pParam );
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );

	// GPanel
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
	//}}FUNCTION_TABLE
}GWindow00002_VMT;

GDefClass( GWindow00002, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[30];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GWindow00002 GWindow00002;

//{{PUBLIC_METHOD
GWindow00002 *GWNewGWindow00002( void );
const GWindow00002_VMT *GWGetGWindow00002VMT( void );
short GWInitGWindow00002( GWindow00002* pSelf );
long GWindow00002_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GWindow00002_CreateChildren( void *pSelf );
GBaseWindow* GWindow00002_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GWindow00002_GButton00007OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00008OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00009OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00010OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00011OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00012OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00013OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00014OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00015OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00016OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00017OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00018OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00019OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00020OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00021OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00022OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00023OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00024OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00025OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00002_GButton00026OnRelease( GWindow00002 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GWindow00002_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GWindow00002_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GWindow00002_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GWindow00002_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GWindow00002_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GWindow00002_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GWindow00002_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GWindow00002_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GWindow00002_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GWindow00002_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GWindow00002_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GWindow00002_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GWindow00002_GetType					GPanel_GetType
#define GWindow00002_GetID						GPanel_GetID
#define GWindow00002_GetXPosition				GPanel_GetXPosition
#define GWindow00002_GetYPosition				GPanel_GetYPosition
#define GWindow00002_GetPosition				GPanel_GetPosition
#define GWindow00002_GetWidth					GPanel_GetWidth
#define GWindow00002_GetHeight					GPanel_GetHeight
#define GWindow00002_GetSize					GPanel_GetSize
#define GWindow00002_SetBounds					GPanel_SetBounds
#define GWindow00002_GetBounds					GPanel_GetBounds
#define GWindow00002_CalcClientRect			GPanel_CalcClientRect
#define GWindow00002_GetClientRect				GPanel_GetClientRect
#define GWindow00002_ClientToScreen			GPanel_ClientToScreen
#define GWindow00002_GetStyle					GPanel_GetStyle
#define GWindow00002_SetVisibleStatus			GPanel_SetVisibleStatus
#define GWindow00002_GetVisibleStatus			GPanel_GetVisibleStatus
#define GWindow00002_SetEnableStatus			GPanel_SetEnableStatus
#define GWindow00002_GetEnableStatus			GPanel_GetEnableStatus
#define GWindow00002_SetConsumableStatus		GPanel_SetConsumableStatus
#define GWindow00002_GetConsumableStatus		GPanel_GetConsumableStatus
#define GWindow00002_SetCaptionStatus			GPanel_SetCaptionStatus
#define GWindow00002_GetCaptionStatus			GPanel_GetCaptionStatus
#define GWindow00002_SetFocusStatus			GPanel_SetFocusStatus
#define GWindow00002_GetFocusStatus			GPanel_GetFocusStatus
#define GWindow00002_SetStyleStatus			GPanel_SetStyleStatus
#define GWindow00002_GetStyleStatus			GPanel_GetStyleStatus
#define GWindow00002_SetParent					GPanel_SetParent
#define GWindow00002_GetParent					GPanel_GetParent
#define GWindow00002_SetFocusInformation		GPanel_SetFocusInformation
#define GWindow00002_GetFocusInformation		GPanel_GetFocusInformation
#define GWindow00002_ImportProperty			GPanel_ImportProperty
#define GWindow00002_ExportProperty			GPanel_ExportProperty
#define GWindow00002_Create					GPanel_Create
#define GWindow00002_Delete					GPanel_Delete
#define GWindow00002_Paint						GPanel_Paint
#define GWindow00002_OnDraw					GPanel_OnDraw
#define GWindow00002_OnNcDraw					GPanel_OnNcDraw
#define GWindow00002_AddRefreshRect			GPanel_AddRefreshRect
#define GWindow00002_MouseMove					GPanel_MouseMove
#define GWindow00002_OnNcMouseMove				GPanel_OnNcMouseMove
#define GWindow00002_LButtonPress				GPanel_LButtonPress
#define GWindow00002_OnLButtonPress			GPanel_OnLButtonPress
#define GWindow00002_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GWindow00002_LButtonRelease			GPanel_LButtonRelease
#define GWindow00002_OnLButtonRelease			GPanel_OnLButtonRelease
#define GWindow00002_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GWindow00002_RButtonPress				GPanel_RButtonPress
#define GWindow00002_OnRButtonPress			GPanel_OnRButtonPress
#define GWindow00002_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GWindow00002_RButtonRelease			GPanel_RButtonRelease
#define GWindow00002_OnRButtonRelease			GPanel_OnRButtonRelease
#define GWindow00002_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GWindow00002_KeyPress					GPanel_KeyPress
#define GWindow00002_KeyRelease				GPanel_KeyRelease
#define GWindow00002_SetFocus					GPanel_SetFocus
#define GWindow00002_KillFocus					GPanel_KillFocus
#define GWindow00002_Timer						GPanel_Timer
#define GWindow00002_User						GPanel_User
#define GWindow00002_Char						GPanel_Char
#define GWindow00002_Close						GPanel_Close
#define GWindow00002_DeleteChild				GPanel_DeleteChild
#define GWindow00002_GetClientRect				GPanel_GetClientRect
#define GWindow00002_ClientToScreen			GPanel_ClientToScreen
#define GWindow00002_SetMemorySpace			GPanel_SetMemorySpace
#define GWindow00002_GetMemorySpace			GPanel_GetMemorySpace
#define GWindow00002_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GWindow00002_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GWindow00002_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GWindow00002_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GWindow00002_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GWindow00002_AddDirtyRect 				GPanel_AddDirtyRect
#define GWindow00002_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GWindow00002_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GWindow00002_SetNextTimerObject GPanel_SetNextTimerObject
#define GWindow00002_GetNextTimerObject GPanel_GetNextTimerObject

#define	GWindow00002_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GWindow00002_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GWindow00002_AddChild					GPanel_AddChild
#define	GWindow00002_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GWindow00002_GetChild					GPanel_GetChild
#define	GWindow00002_GetChildList				GPanel_GetChildList
#define	GWindow00002_DrawChildren				GPanel_DrawChildren
#define	GWindow00002_DrawBackGround			GPanel_DrawBackGround
#define	GWindow00002_SetActiveChild			GPanel_SetActiveChild
#define	GWindow00002_GetActiveChild			GPanel_GetActiveChild
#define	GWindow00002_EndModal					GPanel_EndModal
#define	GWindow00002_AddBlinkControl			GPanel_AddBlinkControl
#define	GWindow00002_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GWindow00002_AddScrollControl			GPanel_AddScrollControl
#define	GWindow00002_RemoveScrollControl		GPanel_RemoveScrollControl
#define GWindow00002_SetPictureData			GPanel_SetPictureData
#define GWindow00002_GetPictureData			GPanel_GetPictureData
#define GWindow00002_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GWindow00002_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GWindow00002_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GWindow00002_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GWindow00002_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GWindow00002_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GWindow00002_SetLayerID				GPanel_SetLayerID
#define GWindow00002_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GWindow00002_HoldImageData				GPanel_HoldImageData
#define GWindow00002_GetImageData				GPanel_GetImageData
#define GWindow00002_CleanImageData			GPanel_CleanImageData
#define GWindow00002_Active					GPanel_Active
#define GWindow00002_SetActiveStatus			GPanel_SetActiveStatus
#define GWindow00002_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GWindow00002_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GWindow00002_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GWindow00002_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GWindow00002_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GWindow00002_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GWindow00002_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GWindow00002_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GWindow00002_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GWindow00002_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GWindow00002_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GWindow00002_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GWindow00002_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GWindow00002_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GWindow00002_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GWindow00002_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GWindow00002_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GWindow00002_SetReleaseType			GPanel_SetReleaseType
#define GWindow00002_GetReleaseType			GPanel_GetReleaseType
//#define GWindow00002_GetChildAt				GPanel_GetChildAt
//}}PROTECTED_METHOD

//{{UNDEF_OVERRIDE_CONDITION
#undef OnCreate_USE
#undef PreDelete_USE
#undef PreKeyPress_USE
#undef PreKeyRelease_USE
#undef OnUser_USE
#undef PrePress_USE
#undef PreRelease_USE
#undef PrePaint_USE
#undef OnTimer_USE
#undef OnActive_USE
#undef OnUpdateDB_USE
#undef OnMouseMove_USE
//}}UNDEF_OVERRIDE_CONDITION


#define GDefCBMsg_GWindow00002( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GWindow00002*)pSelf, usMessage, lLParam, lUParam );\
	}\


#ifdef __cplusplus
};
#endif

#endif /* _GWINDOW00002_H_ */
