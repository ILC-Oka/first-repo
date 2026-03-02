#ifndef _GWINDOW00011_H_
#define _GWINDOW00011_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GWINDOW00011_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GWindow00011_VMT{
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
}GWindow00011_VMT;

GDefClass( GWindow00011, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[54];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GWindow00011 GWindow00011;

//{{PUBLIC_METHOD
GWindow00011 *GWNewGWindow00011( void );
const GWindow00011_VMT *GWGetGWindow00011VMT( void );
short GWInitGWindow00011( GWindow00011* pSelf );
long GWindow00011_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GWindow00011_CreateChildren( void *pSelf );
GBaseWindow* GWindow00011_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GWindow00011_GButton00000OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00001OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00009OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00014OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00019OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00024OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00029OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00034OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00039OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00044OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00049OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00050OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00051OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow00011_GButton00052OnRelease( GWindow00011 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GWindow00011_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GWindow00011_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GWindow00011_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GWindow00011_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GWindow00011_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GWindow00011_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GWindow00011_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GWindow00011_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GWindow00011_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GWindow00011_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GWindow00011_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GWindow00011_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GWindow00011_GetType					GPanel_GetType
#define GWindow00011_GetID						GPanel_GetID
#define GWindow00011_GetXPosition				GPanel_GetXPosition
#define GWindow00011_GetYPosition				GPanel_GetYPosition
#define GWindow00011_GetPosition				GPanel_GetPosition
#define GWindow00011_GetWidth					GPanel_GetWidth
#define GWindow00011_GetHeight					GPanel_GetHeight
#define GWindow00011_GetSize					GPanel_GetSize
#define GWindow00011_SetBounds					GPanel_SetBounds
#define GWindow00011_GetBounds					GPanel_GetBounds
#define GWindow00011_CalcClientRect			GPanel_CalcClientRect
#define GWindow00011_GetClientRect				GPanel_GetClientRect
#define GWindow00011_ClientToScreen			GPanel_ClientToScreen
#define GWindow00011_GetStyle					GPanel_GetStyle
#define GWindow00011_SetVisibleStatus			GPanel_SetVisibleStatus
#define GWindow00011_GetVisibleStatus			GPanel_GetVisibleStatus
#define GWindow00011_SetEnableStatus			GPanel_SetEnableStatus
#define GWindow00011_GetEnableStatus			GPanel_GetEnableStatus
#define GWindow00011_SetConsumableStatus		GPanel_SetConsumableStatus
#define GWindow00011_GetConsumableStatus		GPanel_GetConsumableStatus
#define GWindow00011_SetCaptionStatus			GPanel_SetCaptionStatus
#define GWindow00011_GetCaptionStatus			GPanel_GetCaptionStatus
#define GWindow00011_SetFocusStatus			GPanel_SetFocusStatus
#define GWindow00011_GetFocusStatus			GPanel_GetFocusStatus
#define GWindow00011_SetStyleStatus			GPanel_SetStyleStatus
#define GWindow00011_GetStyleStatus			GPanel_GetStyleStatus
#define GWindow00011_SetParent					GPanel_SetParent
#define GWindow00011_GetParent					GPanel_GetParent
#define GWindow00011_SetFocusInformation		GPanel_SetFocusInformation
#define GWindow00011_GetFocusInformation		GPanel_GetFocusInformation
#define GWindow00011_ImportProperty			GPanel_ImportProperty
#define GWindow00011_ExportProperty			GPanel_ExportProperty
#define GWindow00011_Create					GPanel_Create
#define GWindow00011_Delete					GPanel_Delete
#define GWindow00011_Paint						GPanel_Paint
#define GWindow00011_OnDraw					GPanel_OnDraw
#define GWindow00011_OnNcDraw					GPanel_OnNcDraw
#define GWindow00011_AddRefreshRect			GPanel_AddRefreshRect
#define GWindow00011_MouseMove					GPanel_MouseMove
#define GWindow00011_OnNcMouseMove				GPanel_OnNcMouseMove
#define GWindow00011_LButtonPress				GPanel_LButtonPress
#define GWindow00011_OnLButtonPress			GPanel_OnLButtonPress
#define GWindow00011_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GWindow00011_LButtonRelease			GPanel_LButtonRelease
#define GWindow00011_OnLButtonRelease			GPanel_OnLButtonRelease
#define GWindow00011_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GWindow00011_RButtonPress				GPanel_RButtonPress
#define GWindow00011_OnRButtonPress			GPanel_OnRButtonPress
#define GWindow00011_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GWindow00011_RButtonRelease			GPanel_RButtonRelease
#define GWindow00011_OnRButtonRelease			GPanel_OnRButtonRelease
#define GWindow00011_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GWindow00011_KeyPress					GPanel_KeyPress
#define GWindow00011_KeyRelease				GPanel_KeyRelease
#define GWindow00011_SetFocus					GPanel_SetFocus
#define GWindow00011_KillFocus					GPanel_KillFocus
#define GWindow00011_Timer						GPanel_Timer
#define GWindow00011_User						GPanel_User
#define GWindow00011_Char						GPanel_Char
#define GWindow00011_Close						GPanel_Close
#define GWindow00011_DeleteChild				GPanel_DeleteChild
#define GWindow00011_GetClientRect				GPanel_GetClientRect
#define GWindow00011_ClientToScreen			GPanel_ClientToScreen
#define GWindow00011_SetMemorySpace			GPanel_SetMemorySpace
#define GWindow00011_GetMemorySpace			GPanel_GetMemorySpace
#define GWindow00011_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GWindow00011_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GWindow00011_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GWindow00011_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GWindow00011_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GWindow00011_AddDirtyRect 				GPanel_AddDirtyRect
#define GWindow00011_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GWindow00011_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GWindow00011_SetNextTimerObject GPanel_SetNextTimerObject
#define GWindow00011_GetNextTimerObject GPanel_GetNextTimerObject

#define	GWindow00011_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GWindow00011_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GWindow00011_AddChild					GPanel_AddChild
#define	GWindow00011_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GWindow00011_GetChild					GPanel_GetChild
#define	GWindow00011_GetChildList				GPanel_GetChildList
#define	GWindow00011_DrawChildren				GPanel_DrawChildren
#define	GWindow00011_DrawBackGround			GPanel_DrawBackGround
#define	GWindow00011_SetActiveChild			GPanel_SetActiveChild
#define	GWindow00011_GetActiveChild			GPanel_GetActiveChild
#define	GWindow00011_EndModal					GPanel_EndModal
#define	GWindow00011_AddBlinkControl			GPanel_AddBlinkControl
#define	GWindow00011_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GWindow00011_AddScrollControl			GPanel_AddScrollControl
#define	GWindow00011_RemoveScrollControl		GPanel_RemoveScrollControl
#define GWindow00011_SetPictureData			GPanel_SetPictureData
#define GWindow00011_GetPictureData			GPanel_GetPictureData
#define GWindow00011_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GWindow00011_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GWindow00011_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GWindow00011_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GWindow00011_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GWindow00011_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GWindow00011_SetLayerID				GPanel_SetLayerID
#define GWindow00011_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GWindow00011_HoldImageData				GPanel_HoldImageData
#define GWindow00011_GetImageData				GPanel_GetImageData
#define GWindow00011_CleanImageData			GPanel_CleanImageData
#define GWindow00011_Active					GPanel_Active
#define GWindow00011_SetActiveStatus			GPanel_SetActiveStatus
#define GWindow00011_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GWindow00011_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GWindow00011_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GWindow00011_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GWindow00011_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GWindow00011_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GWindow00011_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GWindow00011_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GWindow00011_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GWindow00011_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GWindow00011_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GWindow00011_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GWindow00011_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GWindow00011_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GWindow00011_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GWindow00011_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GWindow00011_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GWindow00011_SetReleaseType			GPanel_SetReleaseType
#define GWindow00011_GetReleaseType			GPanel_GetReleaseType
//#define GWindow00011_GetChildAt				GPanel_GetChildAt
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


#define GDefCBMsg_GWindow00011( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GWindow00011*)pSelf, usMessage, lLParam, lUParam );\
	}\


#ifdef __cplusplus
};
#endif

#endif /* _GWINDOW00011_H_ */
