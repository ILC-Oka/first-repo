#ifndef _GPANEL00005_H_
#define _GPANEL00005_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GPANEL00005_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GPanel00005_VMT{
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
}GPanel00005_VMT;

GDefClass( GPanel00005, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[127];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GPanel00005 GPanel00005;

//{{PUBLIC_METHOD
GPanel00005 *GWNewGPanel00005( void );
const GPanel00005_VMT *GWGetGPanel00005VMT( void );
short GWInitGPanel00005( GPanel00005* pSelf );
long GPanel00005_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel00005_CreateChildren( void *pSelf );
GBaseWindow* GPanel00005_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GPanel00005_GBasicControl00210OnDraw( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GBasicControl00215OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00058OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00059OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00060OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00061OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00062OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00063OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00065OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00066OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00073OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00074OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00075OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00076OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00078OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00079OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00080OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00081OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00095OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00096OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00108OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00109OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00110OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00111OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00116OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00117OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00118OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00119OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00140OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00211OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00212OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GButton00213OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GList00141OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00077OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00082OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00083OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00084OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00085OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00086OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00087OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00088OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00089OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00090OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00091OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00092OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00005_GTextBox00093OnRelease( GPanel00005 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
#define OnTimer_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GPanel00005_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GPanel00005_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GPanel00005_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GPanel00005_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GPanel00005_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GPanel00005_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GPanel00005_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GPanel00005_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GPanel00005_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GPanel00005_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GPanel00005_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GPanel00005_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel00005_GetType					GPanel_GetType
#define GPanel00005_GetID						GPanel_GetID
#define GPanel00005_GetXPosition				GPanel_GetXPosition
#define GPanel00005_GetYPosition				GPanel_GetYPosition
#define GPanel00005_GetPosition				GPanel_GetPosition
#define GPanel00005_GetWidth					GPanel_GetWidth
#define GPanel00005_GetHeight					GPanel_GetHeight
#define GPanel00005_GetSize					GPanel_GetSize
#define GPanel00005_SetBounds					GPanel_SetBounds
#define GPanel00005_GetBounds					GPanel_GetBounds
#define GPanel00005_CalcClientRect			GPanel_CalcClientRect
#define GPanel00005_GetClientRect				GPanel_GetClientRect
#define GPanel00005_ClientToScreen			GPanel_ClientToScreen
#define GPanel00005_GetStyle					GPanel_GetStyle
#define GPanel00005_SetVisibleStatus			GPanel_SetVisibleStatus
#define GPanel00005_GetVisibleStatus			GPanel_GetVisibleStatus
#define GPanel00005_SetEnableStatus			GPanel_SetEnableStatus
#define GPanel00005_GetEnableStatus			GPanel_GetEnableStatus
#define GPanel00005_SetConsumableStatus		GPanel_SetConsumableStatus
#define GPanel00005_GetConsumableStatus		GPanel_GetConsumableStatus
#define GPanel00005_SetCaptionStatus			GPanel_SetCaptionStatus
#define GPanel00005_GetCaptionStatus			GPanel_GetCaptionStatus
#define GPanel00005_SetFocusStatus			GPanel_SetFocusStatus
#define GPanel00005_GetFocusStatus			GPanel_GetFocusStatus
#define GPanel00005_SetStyleStatus			GPanel_SetStyleStatus
#define GPanel00005_GetStyleStatus			GPanel_GetStyleStatus
#define GPanel00005_SetParent					GPanel_SetParent
#define GPanel00005_GetParent					GPanel_GetParent
#define GPanel00005_SetFocusInformation		GPanel_SetFocusInformation
#define GPanel00005_GetFocusInformation		GPanel_GetFocusInformation
#define GPanel00005_ImportProperty			GPanel_ImportProperty
#define GPanel00005_ExportProperty			GPanel_ExportProperty
#define GPanel00005_Create					GPanel_Create
#define GPanel00005_Delete					GPanel_Delete
#define GPanel00005_Paint						GPanel_Paint
#define GPanel00005_OnDraw					GPanel_OnDraw
#define GPanel00005_OnNcDraw					GPanel_OnNcDraw
#define GPanel00005_AddRefreshRect			GPanel_AddRefreshRect
#define GPanel00005_MouseMove					GPanel_MouseMove
#define GPanel00005_OnNcMouseMove				GPanel_OnNcMouseMove
#define GPanel00005_LButtonPress				GPanel_LButtonPress
#define GPanel00005_OnLButtonPress			GPanel_OnLButtonPress
#define GPanel00005_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GPanel00005_LButtonRelease			GPanel_LButtonRelease
#define GPanel00005_OnLButtonRelease			GPanel_OnLButtonRelease
#define GPanel00005_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GPanel00005_RButtonPress				GPanel_RButtonPress
#define GPanel00005_OnRButtonPress			GPanel_OnRButtonPress
#define GPanel00005_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GPanel00005_RButtonRelease			GPanel_RButtonRelease
#define GPanel00005_OnRButtonRelease			GPanel_OnRButtonRelease
#define GPanel00005_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GPanel00005_KeyPress					GPanel_KeyPress
#define GPanel00005_KeyRelease				GPanel_KeyRelease
#define GPanel00005_SetFocus					GPanel_SetFocus
#define GPanel00005_KillFocus					GPanel_KillFocus
#define GPanel00005_Timer						GPanel_Timer
#define GPanel00005_User						GPanel_User
#define GPanel00005_Char						GPanel_Char
#define GPanel00005_Close						GPanel_Close
#define GPanel00005_DeleteChild				GPanel_DeleteChild
#define GPanel00005_GetClientRect				GPanel_GetClientRect
#define GPanel00005_ClientToScreen			GPanel_ClientToScreen
#define GPanel00005_SetMemorySpace			GPanel_SetMemorySpace
#define GPanel00005_GetMemorySpace			GPanel_GetMemorySpace
#define GPanel00005_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GPanel00005_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GPanel00005_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GPanel00005_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GPanel00005_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GPanel00005_AddDirtyRect 				GPanel_AddDirtyRect
#define GPanel00005_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GPanel00005_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GPanel00005_SetNextTimerObject GPanel_SetNextTimerObject
#define GPanel00005_GetNextTimerObject GPanel_GetNextTimerObject

#define	GPanel00005_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GPanel00005_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GPanel00005_AddChild					GPanel_AddChild
#define	GPanel00005_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GPanel00005_GetChild					GPanel_GetChild
#define	GPanel00005_GetChildList				GPanel_GetChildList
#define	GPanel00005_DrawChildren				GPanel_DrawChildren
#define	GPanel00005_DrawBackGround			GPanel_DrawBackGround
#define	GPanel00005_SetActiveChild			GPanel_SetActiveChild
#define	GPanel00005_GetActiveChild			GPanel_GetActiveChild
#define	GPanel00005_EndModal					GPanel_EndModal
#define	GPanel00005_AddBlinkControl			GPanel_AddBlinkControl
#define	GPanel00005_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GPanel00005_AddScrollControl			GPanel_AddScrollControl
#define	GPanel00005_RemoveScrollControl		GPanel_RemoveScrollControl
#define GPanel00005_SetPictureData			GPanel_SetPictureData
#define GPanel00005_GetPictureData			GPanel_GetPictureData
#define GPanel00005_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GPanel00005_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GPanel00005_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GPanel00005_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GPanel00005_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GPanel00005_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GPanel00005_SetLayerID				GPanel_SetLayerID
#define GPanel00005_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GPanel00005_HoldImageData				GPanel_HoldImageData
#define GPanel00005_GetImageData				GPanel_GetImageData
#define GPanel00005_CleanImageData			GPanel_CleanImageData
#define GPanel00005_Active					GPanel_Active
#define GPanel00005_SetActiveStatus			GPanel_SetActiveStatus
#define GPanel00005_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GPanel00005_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GPanel00005_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GPanel00005_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GPanel00005_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GPanel00005_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GPanel00005_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GPanel00005_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GPanel00005_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GPanel00005_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GPanel00005_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GPanel00005_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GPanel00005_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPanel00005_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GPanel00005_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GPanel00005_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GPanel00005_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GPanel00005_SetReleaseType			GPanel_SetReleaseType
#define GPanel00005_GetReleaseType			GPanel_GetReleaseType
//#define GPanel00005_GetChildAt				GPanel_GetChildAt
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

#define GDefCBMsg_GPanel00005( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GPanel00005*)pSelf, usMessage, lLParam, lUParam );\
	}\

#ifdef __cplusplus
};
#endif

#endif /* _GPANEL00005_H_ */
