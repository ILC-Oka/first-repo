#ifndef _GWINDOW00010_H_
#define _GWINDOW00010_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GWINDOW00010_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GWindow00010_VMT{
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
}GWindow00010_VMT;

GDefClass( GWindow00010, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[56];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GWindow00010 GWindow00010;

//{{PUBLIC_METHOD
GWindow00010 *GWNewGWindow00010( void );
const GWindow00010_VMT *GWGetGWindow00010VMT( void );
short GWInitGWindow00010( GWindow00010* pSelf );
long GWindow00010_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GWindow00010_CreateChildren( void *pSelf );
GBaseWindow* GWindow00010_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GWindow00010_GButton00000OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00001OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00002OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00003OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00004OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00005OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00006OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00007OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00008OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00009OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00010OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00011OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00012OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00013OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00014OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00015OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00016OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00017OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00018OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00019OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00020OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00021OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00022OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00023OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GButton00024OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00010_GTextBox00054OnRelease( GWindow00010 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GWindow00010_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GWindow00010_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GWindow00010_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GWindow00010_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GWindow00010_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GWindow00010_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GWindow00010_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GWindow00010_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GWindow00010_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GWindow00010_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GWindow00010_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GWindow00010_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GWindow00010_GetType					GPanel_GetType
#define GWindow00010_GetID						GPanel_GetID
#define GWindow00010_GetXPosition				GPanel_GetXPosition
#define GWindow00010_GetYPosition				GPanel_GetYPosition
#define GWindow00010_GetPosition				GPanel_GetPosition
#define GWindow00010_GetWidth					GPanel_GetWidth
#define GWindow00010_GetHeight					GPanel_GetHeight
#define GWindow00010_GetSize					GPanel_GetSize
#define GWindow00010_SetBounds					GPanel_SetBounds
#define GWindow00010_GetBounds					GPanel_GetBounds
#define GWindow00010_CalcClientRect			GPanel_CalcClientRect
#define GWindow00010_GetClientRect				GPanel_GetClientRect
#define GWindow00010_ClientToScreen			GPanel_ClientToScreen
#define GWindow00010_GetStyle					GPanel_GetStyle
#define GWindow00010_SetVisibleStatus			GPanel_SetVisibleStatus
#define GWindow00010_GetVisibleStatus			GPanel_GetVisibleStatus
#define GWindow00010_SetEnableStatus			GPanel_SetEnableStatus
#define GWindow00010_GetEnableStatus			GPanel_GetEnableStatus
#define GWindow00010_SetConsumableStatus		GPanel_SetConsumableStatus
#define GWindow00010_GetConsumableStatus		GPanel_GetConsumableStatus
#define GWindow00010_SetCaptionStatus			GPanel_SetCaptionStatus
#define GWindow00010_GetCaptionStatus			GPanel_GetCaptionStatus
#define GWindow00010_SetFocusStatus			GPanel_SetFocusStatus
#define GWindow00010_GetFocusStatus			GPanel_GetFocusStatus
#define GWindow00010_SetStyleStatus			GPanel_SetStyleStatus
#define GWindow00010_GetStyleStatus			GPanel_GetStyleStatus
#define GWindow00010_SetParent					GPanel_SetParent
#define GWindow00010_GetParent					GPanel_GetParent
#define GWindow00010_SetFocusInformation		GPanel_SetFocusInformation
#define GWindow00010_GetFocusInformation		GPanel_GetFocusInformation
#define GWindow00010_ImportProperty			GPanel_ImportProperty
#define GWindow00010_ExportProperty			GPanel_ExportProperty
#define GWindow00010_Create					GPanel_Create
#define GWindow00010_Delete					GPanel_Delete
#define GWindow00010_Paint						GPanel_Paint
#define GWindow00010_OnDraw					GPanel_OnDraw
#define GWindow00010_OnNcDraw					GPanel_OnNcDraw
#define GWindow00010_AddRefreshRect			GPanel_AddRefreshRect
#define GWindow00010_MouseMove					GPanel_MouseMove
#define GWindow00010_OnNcMouseMove				GPanel_OnNcMouseMove
#define GWindow00010_LButtonPress				GPanel_LButtonPress
#define GWindow00010_OnLButtonPress			GPanel_OnLButtonPress
#define GWindow00010_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GWindow00010_LButtonRelease			GPanel_LButtonRelease
#define GWindow00010_OnLButtonRelease			GPanel_OnLButtonRelease
#define GWindow00010_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GWindow00010_RButtonPress				GPanel_RButtonPress
#define GWindow00010_OnRButtonPress			GPanel_OnRButtonPress
#define GWindow00010_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GWindow00010_RButtonRelease			GPanel_RButtonRelease
#define GWindow00010_OnRButtonRelease			GPanel_OnRButtonRelease
#define GWindow00010_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GWindow00010_KeyPress					GPanel_KeyPress
#define GWindow00010_KeyRelease				GPanel_KeyRelease
#define GWindow00010_SetFocus					GPanel_SetFocus
#define GWindow00010_KillFocus					GPanel_KillFocus
#define GWindow00010_Timer						GPanel_Timer
#define GWindow00010_User						GPanel_User
#define GWindow00010_Char						GPanel_Char
#define GWindow00010_Close						GPanel_Close
#define GWindow00010_DeleteChild				GPanel_DeleteChild
#define GWindow00010_GetClientRect				GPanel_GetClientRect
#define GWindow00010_ClientToScreen			GPanel_ClientToScreen
#define GWindow00010_SetMemorySpace			GPanel_SetMemorySpace
#define GWindow00010_GetMemorySpace			GPanel_GetMemorySpace
#define GWindow00010_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GWindow00010_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GWindow00010_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GWindow00010_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GWindow00010_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GWindow00010_AddDirtyRect 				GPanel_AddDirtyRect
#define GWindow00010_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GWindow00010_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GWindow00010_SetNextTimerObject GPanel_SetNextTimerObject
#define GWindow00010_GetNextTimerObject GPanel_GetNextTimerObject

#define	GWindow00010_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GWindow00010_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GWindow00010_AddChild					GPanel_AddChild
#define	GWindow00010_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GWindow00010_GetChild					GPanel_GetChild
#define	GWindow00010_GetChildList				GPanel_GetChildList
#define	GWindow00010_DrawChildren				GPanel_DrawChildren
#define	GWindow00010_DrawBackGround			GPanel_DrawBackGround
#define	GWindow00010_SetActiveChild			GPanel_SetActiveChild
#define	GWindow00010_GetActiveChild			GPanel_GetActiveChild
#define	GWindow00010_EndModal					GPanel_EndModal
#define	GWindow00010_AddBlinkControl			GPanel_AddBlinkControl
#define	GWindow00010_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GWindow00010_AddScrollControl			GPanel_AddScrollControl
#define	GWindow00010_RemoveScrollControl		GPanel_RemoveScrollControl
#define GWindow00010_SetPictureData			GPanel_SetPictureData
#define GWindow00010_GetPictureData			GPanel_GetPictureData
#define GWindow00010_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GWindow00010_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GWindow00010_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GWindow00010_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GWindow00010_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GWindow00010_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GWindow00010_SetLayerID				GPanel_SetLayerID
#define GWindow00010_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GWindow00010_HoldImageData				GPanel_HoldImageData
#define GWindow00010_GetImageData				GPanel_GetImageData
#define GWindow00010_CleanImageData			GPanel_CleanImageData
#define GWindow00010_Active					GPanel_Active
#define GWindow00010_SetActiveStatus			GPanel_SetActiveStatus
#define GWindow00010_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GWindow00010_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GWindow00010_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GWindow00010_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GWindow00010_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GWindow00010_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GWindow00010_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GWindow00010_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GWindow00010_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GWindow00010_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GWindow00010_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GWindow00010_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GWindow00010_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GWindow00010_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GWindow00010_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GWindow00010_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GWindow00010_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GWindow00010_SetReleaseType			GPanel_SetReleaseType
#define GWindow00010_GetReleaseType			GPanel_GetReleaseType
//#define GWindow00010_GetChildAt				GPanel_GetChildAt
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


#define GDefCBMsg_GWindow00010( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GWindow00010*)pSelf, usMessage, lLParam, lUParam );\
	}\


#ifdef __cplusplus
};
#endif

#endif /* _GWINDOW00010_H_ */
