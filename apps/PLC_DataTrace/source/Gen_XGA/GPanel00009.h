#ifndef _GPANEL00009_H_
#define _GPANEL00009_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GPANEL00009_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GPanel00009_VMT{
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
}GPanel00009_VMT;

GDefClass( GPanel00009, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[105];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GPanel00009 GPanel00009;

//{{PUBLIC_METHOD
GPanel00009 *GWNewGPanel00009( void );
const GPanel00009_VMT *GWGetGPanel00009VMT( void );
short GWInitGPanel00009( GPanel00009* pSelf );
long GPanel00009_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel00009_CreateChildren( void *pSelf );
GBaseWindow* GPanel00009_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GPanel00009_GButton00000OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00001OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00002OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00004OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00005OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00006OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00007OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00008OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00009OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00090OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00091OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00092OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00093OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GButton00094OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00010OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00011OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00012OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00013OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00026OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00027OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00028OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00029OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00034OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00035OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00036OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00037OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00042OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00043OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00044OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00045OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00050OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00051OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00052OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00053OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00058OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00059OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00060OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00061OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00066OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00067OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00068OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00069OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00074OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00075OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00076OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00077OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00082OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00083OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00084OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00009_GTextBox00085OnRelease( GPanel00009 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
#define OnTimer_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GPanel00009_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GPanel00009_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GPanel00009_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GPanel00009_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GPanel00009_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GPanel00009_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GPanel00009_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GPanel00009_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GPanel00009_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GPanel00009_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GPanel00009_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GPanel00009_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel00009_GetType					GPanel_GetType
#define GPanel00009_GetID						GPanel_GetID
#define GPanel00009_GetXPosition				GPanel_GetXPosition
#define GPanel00009_GetYPosition				GPanel_GetYPosition
#define GPanel00009_GetPosition				GPanel_GetPosition
#define GPanel00009_GetWidth					GPanel_GetWidth
#define GPanel00009_GetHeight					GPanel_GetHeight
#define GPanel00009_GetSize					GPanel_GetSize
#define GPanel00009_SetBounds					GPanel_SetBounds
#define GPanel00009_GetBounds					GPanel_GetBounds
#define GPanel00009_CalcClientRect			GPanel_CalcClientRect
#define GPanel00009_GetClientRect				GPanel_GetClientRect
#define GPanel00009_ClientToScreen			GPanel_ClientToScreen
#define GPanel00009_GetStyle					GPanel_GetStyle
#define GPanel00009_SetVisibleStatus			GPanel_SetVisibleStatus
#define GPanel00009_GetVisibleStatus			GPanel_GetVisibleStatus
#define GPanel00009_SetEnableStatus			GPanel_SetEnableStatus
#define GPanel00009_GetEnableStatus			GPanel_GetEnableStatus
#define GPanel00009_SetConsumableStatus		GPanel_SetConsumableStatus
#define GPanel00009_GetConsumableStatus		GPanel_GetConsumableStatus
#define GPanel00009_SetCaptionStatus			GPanel_SetCaptionStatus
#define GPanel00009_GetCaptionStatus			GPanel_GetCaptionStatus
#define GPanel00009_SetFocusStatus			GPanel_SetFocusStatus
#define GPanel00009_GetFocusStatus			GPanel_GetFocusStatus
#define GPanel00009_SetStyleStatus			GPanel_SetStyleStatus
#define GPanel00009_GetStyleStatus			GPanel_GetStyleStatus
#define GPanel00009_SetParent					GPanel_SetParent
#define GPanel00009_GetParent					GPanel_GetParent
#define GPanel00009_SetFocusInformation		GPanel_SetFocusInformation
#define GPanel00009_GetFocusInformation		GPanel_GetFocusInformation
#define GPanel00009_ImportProperty			GPanel_ImportProperty
#define GPanel00009_ExportProperty			GPanel_ExportProperty
#define GPanel00009_Create					GPanel_Create
#define GPanel00009_Delete					GPanel_Delete
#define GPanel00009_Paint						GPanel_Paint
#define GPanel00009_OnDraw					GPanel_OnDraw
#define GPanel00009_OnNcDraw					GPanel_OnNcDraw
#define GPanel00009_AddRefreshRect			GPanel_AddRefreshRect
#define GPanel00009_MouseMove					GPanel_MouseMove
#define GPanel00009_OnNcMouseMove				GPanel_OnNcMouseMove
#define GPanel00009_LButtonPress				GPanel_LButtonPress
#define GPanel00009_OnLButtonPress			GPanel_OnLButtonPress
#define GPanel00009_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GPanel00009_LButtonRelease			GPanel_LButtonRelease
#define GPanel00009_OnLButtonRelease			GPanel_OnLButtonRelease
#define GPanel00009_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GPanel00009_RButtonPress				GPanel_RButtonPress
#define GPanel00009_OnRButtonPress			GPanel_OnRButtonPress
#define GPanel00009_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GPanel00009_RButtonRelease			GPanel_RButtonRelease
#define GPanel00009_OnRButtonRelease			GPanel_OnRButtonRelease
#define GPanel00009_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GPanel00009_KeyPress					GPanel_KeyPress
#define GPanel00009_KeyRelease				GPanel_KeyRelease
#define GPanel00009_SetFocus					GPanel_SetFocus
#define GPanel00009_KillFocus					GPanel_KillFocus
#define GPanel00009_Timer						GPanel_Timer
#define GPanel00009_User						GPanel_User
#define GPanel00009_Char						GPanel_Char
#define GPanel00009_Close						GPanel_Close
#define GPanel00009_DeleteChild				GPanel_DeleteChild
#define GPanel00009_GetClientRect				GPanel_GetClientRect
#define GPanel00009_ClientToScreen			GPanel_ClientToScreen
#define GPanel00009_SetMemorySpace			GPanel_SetMemorySpace
#define GPanel00009_GetMemorySpace			GPanel_GetMemorySpace
#define GPanel00009_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GPanel00009_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GPanel00009_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GPanel00009_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GPanel00009_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GPanel00009_AddDirtyRect 				GPanel_AddDirtyRect
#define GPanel00009_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GPanel00009_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GPanel00009_SetNextTimerObject GPanel_SetNextTimerObject
#define GPanel00009_GetNextTimerObject GPanel_GetNextTimerObject

#define	GPanel00009_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GPanel00009_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GPanel00009_AddChild					GPanel_AddChild
#define	GPanel00009_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GPanel00009_GetChild					GPanel_GetChild
#define	GPanel00009_GetChildList				GPanel_GetChildList
#define	GPanel00009_DrawChildren				GPanel_DrawChildren
#define	GPanel00009_DrawBackGround			GPanel_DrawBackGround
#define	GPanel00009_SetActiveChild			GPanel_SetActiveChild
#define	GPanel00009_GetActiveChild			GPanel_GetActiveChild
#define	GPanel00009_EndModal					GPanel_EndModal
#define	GPanel00009_AddBlinkControl			GPanel_AddBlinkControl
#define	GPanel00009_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GPanel00009_AddScrollControl			GPanel_AddScrollControl
#define	GPanel00009_RemoveScrollControl		GPanel_RemoveScrollControl
#define GPanel00009_SetPictureData			GPanel_SetPictureData
#define GPanel00009_GetPictureData			GPanel_GetPictureData
#define GPanel00009_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GPanel00009_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GPanel00009_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GPanel00009_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GPanel00009_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GPanel00009_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GPanel00009_SetLayerID				GPanel_SetLayerID
#define GPanel00009_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GPanel00009_HoldImageData				GPanel_HoldImageData
#define GPanel00009_GetImageData				GPanel_GetImageData
#define GPanel00009_CleanImageData			GPanel_CleanImageData
#define GPanel00009_Active					GPanel_Active
#define GPanel00009_SetActiveStatus			GPanel_SetActiveStatus
#define GPanel00009_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GPanel00009_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GPanel00009_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GPanel00009_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GPanel00009_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GPanel00009_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GPanel00009_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GPanel00009_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GPanel00009_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GPanel00009_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GPanel00009_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GPanel00009_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GPanel00009_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPanel00009_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GPanel00009_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GPanel00009_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GPanel00009_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GPanel00009_SetReleaseType			GPanel_SetReleaseType
#define GPanel00009_GetReleaseType			GPanel_GetReleaseType
//#define GPanel00009_GetChildAt				GPanel_GetChildAt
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

#define GDefCBMsg_GPanel00009( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GPanel00009*)pSelf, usMessage, lLParam, lUParam );\
	}\

#ifdef __cplusplus
};
#endif

#endif /* _GPANEL00009_H_ */
